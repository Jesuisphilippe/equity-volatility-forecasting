#include "MarketData.hpp"

#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

void MarketData::loadCSV(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Cannot open file: " + filename
        );
    }

    dates.clear();
    prices.clear();

    std::string line;

    // Skip CSV header
    std::getline(file, line);

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string date;
        std::string price;

        if (!std::getline(ss, date, ',') ||
            !std::getline(ss, price)) {
            throw std::runtime_error("Invalid CSV row");
        }

        double value = std::stod(price);

        if (!std::isfinite(value) || value <= 0.0) {
            throw std::runtime_error("Invalid price");
        }

        if (!dates.empty() && date <= dates.back()) {
            throw std::runtime_error(
                "Dates must be strictly increasing"
            );
        }

        dates.push_back(date);
        prices.push_back(value);
    }

    if (prices.size() < 2) {
        throw std::runtime_error("Insufficient data");
    }
}

void MarketData::printHead(int n) const {
    for (int i = 0;
         i < n && i < static_cast<int>(prices.size());
         ++i) {
        std::cout << dates[i] << " : "
                  << prices[i] << '\n';
    }
}

std::vector<double> MarketData::computeLogReturns() const {
    std::vector<double> returns;

    for (std::size_t i = 1; i < prices.size(); ++i) {
        returns.push_back(
            std::log(prices[i] / prices[i - 1])
        );
    }

    return returns;
}

const std::vector<double>& MarketData::getPrices() const {
    return prices;
}

const std::vector<std::string>& MarketData::getDates() const {
    return dates;
}
