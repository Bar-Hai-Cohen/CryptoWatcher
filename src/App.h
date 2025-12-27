#pragma once

#include "ApiClient.h"
#include "Models.h"   // אם אצלך Models.hpp - תחליף כאן
#include <atomic>
#include <mutex>
#include <thread>
#include <vector>
#include <string>
#include <unordered_map>

class App {
public:
    App();
    ~App();

    void start();
    void stop();
    void uiDraw();

private:
    void workerLoop();

    // persistence
    void loadPortfolio();
    void savePortfolio();

    // history
    void pushHistory(const std::string& id, float price);

    // helpers
    double getPriceUsdLocked(const std::string& id) const;

    ApiClient api;

    std::atomic<bool> running{false};
    std::thread worker;

    mutable std::mutex dataMx;
    std::vector<CoinRow> rows;

    // watchlist + holdings
    std::vector<std::string> watchlist = {"bitcoin","ethereum","solana"};
    std::unordered_map<std::string, double> holdings;

    // history
    std::unordered_map<std::string, std::vector<float>> history;
    static constexpr int HISTORY_MAX = 120;

    // UI state
    int refreshSeconds = 5;
    char addCoinBuf[64] = "";
    char searchBuf[64] = "";
    char statusBuf[128] = "";

    bool autoSaveHoldings = true;
};
