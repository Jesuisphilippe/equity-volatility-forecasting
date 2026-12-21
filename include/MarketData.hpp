#pragma once

#include <string>
#include <vector>

class MarketData {
private:
    std::vector<std::string> dates;
    std::vector<double> prices;

public:
    void loadCSV(const std::string& filename);

    void printHead(int n = 5) const;

    std::vector<double> computeLogReturns() const;

    const std::vector<double>& getPrices() const;

    const std::vector<std::string>& getDates() const;
};
