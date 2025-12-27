#pragma once
#include "Models.h"
#include <string>
#include <vector>

class ApiClient {
public:
    std::vector<CoinRow> fetchPrices(const std::vector<std::string>& ids);
};
