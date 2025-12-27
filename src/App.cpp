#include "App.h"
#include "Storage.h"

#include <imgui.h>
#include <nlohmann/json.hpp>
#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdio>

using json = nlohmann::json;

static std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c){ return (char)std::tolower(c); });
    return s;
}

App::App() {
    loadPortfolio();
}

App::~App() {
    stop();
}

void App::start() {
    if (running) return;
    running = true;
    worker = std::thread(&App::workerLoop, this);
}

void App::stop() {
    running = false;
    if (worker.joinable()) worker.join();
}

void App::workerLoop() {
    while (running) {
        auto data = api.fetchPrices(watchlist);

        {
            std::lock_guard<std::mutex> lock(dataMx);
            rows = data;
            for (const auto& r : rows) pushHistory(r.id, (float)r.usd);
        }

        for (int i = 0; i < refreshSeconds && running; i++)
            std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

void App::pushHistory(const std::string& id, float price) {
    auto& v = history[id];
    v.push_back(price);
    if ((int)v.size() > HISTORY_MAX) {
        v.erase(v.begin(), v.begin() + (int)v.size() - HISTORY_MAX);
    }
}

double App::getPriceUsdLocked(const std::string& id) const {
    for (const auto& r : rows) {
        if (r.id == id) return r.usd;
    }
    return 0.0;
}

void App::loadPortfolio() {
    try {
        auto txt = Storage::readTextFile("portfolio.json", "");
        if (txt.empty()) {
            std::snprintf(statusBuf, sizeof(statusBuf), "No portfolio.json yet");
            return;
        }

        json j = json::parse(txt);
        if (j.contains("watchlist")) watchlist = j["watchlist"].get<std::vector<std::string>>();
        if (j.contains("holdings")) holdings = j["holdings"].get<std::unordered_map<std::string,double>>();
        if (j.contains("refreshSeconds")) refreshSeconds = j["refreshSeconds"].get<int>();
        if (j.contains("autoSaveHoldings")) autoSaveHoldings = j["autoSaveHoldings"].get<bool>();

        std::snprintf(statusBuf, sizeof(statusBuf), "Loaded portfolio.json");
    } catch (...) {
        std::snprintf(statusBuf, sizeof(statusBuf), "Failed loading portfolio.json");
    }
}

void App::savePortfolio() {
    try {
        json j;
        j["watchlist"] = watchlist;
        j["holdings"] = holdings;
        j["refreshSeconds"] = refreshSeconds;
        j["autoSaveHoldings"] = autoSaveHoldings;

        Storage::writeTextFile("portfolio.json", j.dump(2));
        std::snprintf(statusBuf, sizeof(statusBuf), "Saved portfolio.json");
    } catch (...) {
        std::snprintf(statusBuf, sizeof(statusBuf), "Failed saving portfolio.json");
    }
}

void App::uiDraw() {
    ImGui::SetNextWindowSize(ImVec2(1120, 660), ImGuiCond_FirstUseEver);
    ImGui::Begin("CryptoWatcher");

    // Top bar / quick actions
    if (ImGui::Button("Refresh now")) {
        auto data = api.fetchPrices(watchlist);
        std::lock_guard<std::mutex> lock(dataMx);
        rows = data;
        for (const auto& r : rows) pushHistory(r.id, (float)r.usd);
        std::snprintf(statusBuf, sizeof(statusBuf), "Refreshed");
    }
    ImGui::SameLine();
    if (ImGui::Button("Save")) savePortfolio();
    ImGui::SameLine();
    if (ImGui::Button("Load")) loadPortfolio();
    ImGui::SameLine();
    ImGui::Checkbox("Auto-save holdings", &autoSaveHoldings);

    ImGui::SameLine();
    ImGui::TextDisabled("| %s", statusBuf);

    ImGui::Separator();

    if (ImGui::BeginTabBar("tabs")) {

        // -------------------- Dashboard --------------------
        if (ImGui::BeginTabItem("Dashboard")) {

            // Controls row
            ImGui::Text("Refresh (sec)");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(200);
            ImGui::SliderInt("##refresh", &refreshSeconds, 1, 30);

            ImGui::SameLine();
            ImGui::SetNextItemWidth(220);
            ImGui::InputTextWithHint("##add", "Add coin id (e.g. dogecoin)", addCoinBuf, sizeof(addCoinBuf));
            ImGui::SameLine();
            if (ImGui::Button("Add")) {
                std::string id = toLower(addCoinBuf);
                if (!id.empty() && std::find(watchlist.begin(), watchlist.end(), id) == watchlist.end()) {
                    watchlist.push_back(id);
                    addCoinBuf[0] = '\0';
                    savePortfolio();
                }
            }

            ImGui::SameLine();
            ImGui::SetNextItemWidth(220);
            ImGui::InputTextWithHint("##search", "Search...", searchBuf, sizeof(searchBuf));
            std::string filter = toLower(searchBuf);

            ImGui::Spacing();

            // Summary cards (simple)
            double totalValue = 0.0;
            {
                std::lock_guard<std::mutex> lock(dataMx);
                for (const auto& kv : holdings) {
                    totalValue += kv.second * getPriceUsdLocked(kv.first);
                }
            }
            ImGui::Text("Total Portfolio Value (USD): %.2f", totalValue);

            ImGui::Spacing();
            ImGui::Separator();

            // Table
            if (ImGui::BeginTable("prices", 5,
                                  ImGuiTableFlags_RowBg |
                                  ImGuiTableFlags_Borders |
                                  ImGuiTableFlags_Resizable |
                                  ImGuiTableFlags_Sortable)) {

                ImGui::TableSetupColumn("Coin");
                ImGui::TableSetupColumn("USD");
                ImGui::TableSetupColumn("24h %");
                ImGui::TableSetupColumn("Holding");
                ImGui::TableSetupColumn("Value USD");
                ImGui::TableHeadersRow();

                std::lock_guard<std::mutex> lock(dataMx);
                for (const auto& r : rows) {
                    if (!filter.empty() && toLower(r.id).find(filter) == std::string::npos) continue;

                    double amount = holdings.count(r.id) ? holdings[r.id] : 0.0;
                    double value = amount * r.usd;

                    ImGui::TableNextRow();

                    // Coin
                    ImGui::TableSetColumnIndex(0);
                    ImGui::Text("%s", r.id.c_str());

                    // USD
                    ImGui::TableSetColumnIndex(1);
                    ImGui::Text("%.2f", r.usd);

                    // 24h %
                    ImGui::TableSetColumnIndex(2);
                    if (r.usd_24h_change.has_value()) {
                        double ch = *r.usd_24h_change;
                        if (ch >= 0)
                            ImGui::TextColored(ImVec4(0.22f, 0.85f, 0.35f, 1.0f), "+%.2f", ch);
                        else
                            ImGui::TextColored(ImVec4(0.92f, 0.25f, 0.25f, 1.0f), "%.2f", ch);
                    } else {
                        ImGui::Text("-");
                    }

                    // Holding (editable)
                    ImGui::TableSetColumnIndex(3);
                    float amtF = (float)amount;
                    std::string key = "##hold_" + r.id;
                    if (ImGui::InputFloat(key.c_str(), &amtF, 0.0f, 0.0f, "%.4f")) {
                        holdings[r.id] = (double)amtF;
                        if (autoSaveHoldings) savePortfolio();
                    }

                    // Value
                    ImGui::TableSetColumnIndex(4);
                    ImGui::Text("%.2f", value);
                }

                ImGui::EndTable();
            }

            ImGui::EndTabItem();
        }

        // -------------------- Charts --------------------
        if (ImGui::BeginTabItem("Charts")) {
            ImGui::Text("Graphs (last %d points)", HISTORY_MAX);
            ImGui::Separator();

            std::lock_guard<std::mutex> lock(dataMx);
            for (const auto& id : watchlist) {
                auto it = history.find(id);
                if (it == history.end() || it->second.size() < 2) continue;

                ImGui::Text("%s", id.c_str());
                ImGui::PlotLines(("##plot_" + id).c_str(),
                                 it->second.data(),
                                 (int)it->second.size(),
                                 0, nullptr, FLT_MAX, FLT_MAX,
                                 ImVec2(-1, 100));
                ImGui::Spacing();
            }

            ImGui::EndTabItem();
        }

        // -------------------- Settings --------------------
        if (ImGui::BeginTabItem("Settings")) {
            ImGui::Text("Watchlist");
            ImGui::Separator();

            for (size_t i = 0; i < watchlist.size(); i++) {
                ImGui::BulletText("%s", watchlist[i].c_str());
                ImGui::SameLine();
                std::string btn = "Remove##" + std::to_string(i);
                if (ImGui::SmallButton(btn.c_str())) {
                    holdings.erase(watchlist[i]);
                    history.erase(watchlist[i]);
                    watchlist.erase(watchlist.begin() + (long)i);
                    savePortfolio();
                    break;
                }
            }

            ImGui::Separator();
            ImGui::TextDisabled("Tip: Add coins from Dashboard tab using coin id (CoinGecko ids).");

            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }

    ImGui::End();
}
