#include "MarketData.hpp"

#include <iostream>
#include <exception>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: volatility_engine <csv_file>\n";
        return 1;
    }

    try {
        MarketData marketData;

        marketData.loadCSV(argv[1]);
        marketData.printHead();

        auto returns = marketData.computeLogReturns();

        std::cout << "\nNumber of prices: "
                  << marketData.getPrices().size() << '\n';

        std::cout << "Number of returns: "
                  << returns.size() << '\n';

        std::cout << "\nFirst log return: "
                  << returns.at(0) << '\n';

    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}
