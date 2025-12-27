#pragma once
#include <string>
#include <optional>

struct CoinRow {
    std::string id;        // "bitcoin"
    double usd = 0.0;
    std::optional<double> usd_24h_change;
};
