#include "ApiClient.h"
#include <httplib.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

std::vector<CoinRow> ApiClient::fetchPrices(const std::vector<std::string>& ids) {
    if (ids.empty()) return {};

    // SSLClient = HTTPS (CoinGecko)
    httplib::SSLClient cli("api.coingecko.com", 443);
    cli.set_follow_location(true);

    std::string idsParam;
    for (size_t i = 0; i < ids.size(); i++) {
        idsParam += ids[i];
        if (i + 1 < ids.size()) idsParam += ",";
    }

    std::string path =
        "/api/v3/simple/price?ids=" + idsParam +
        "&vs_currencies=usd&include_24hr_change=true";

    auto res = cli.Get(path.c_str());
    if (!res || res->status != 200) return {};

    json j = json::parse(res->body);

    std::vector<CoinRow> out;
    out.reserve(ids.size());

    for (const auto& id : ids) {
        if (!j.contains(id)) continue;
        CoinRow row;
        row.id = id;
        row.usd = j[id].value("usd", 0.0);
        if (j[id].contains("usd_24h_change")) {
            row.usd_24h_change = j[id]["usd_24h_change"].get<double>();
        }
        out.push_back(row);
    }
    return out;
}
