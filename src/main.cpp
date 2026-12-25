#include "MarketData.hpp"
#include "Statistics.hpp"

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

        std::cout << "First log return: "
                  << returns.at(0) << '\n';

        // Training sample
        std::vector<double> trainingReturns;
        const auto& dates = marketData.getDates();

        for (std::size_t i = 0; i < returns.size(); ++i) {
            const auto& date = dates[i + 1];

            if (date >= "2015-01-01" && date < "2020-01-01") {
                trainingReturns.push_back(returns[i]);
            }
        }

        // Descriptive statistics
        std::cout << "\nTraining statistics (2015-2019)\n";

        std::cout << "Observations: "
                  << trainingReturns.size() << '\n';

        std::cout << "Mean: "
                  << Statistics::mean(trainingReturns) << '\n';

        std::cout << "Variance: "
                  << Statistics::variance(trainingReturns) << '\n';

        std::cout << "Annualized volatility: "
                  << 100.0 * Statistics::annualizedVolatility(trainingReturns)
                  << "%\n";

        std::cout << "Skewness: "
                  << Statistics::skewness(trainingReturns) << '\n';

        std::cout << "Excess kurtosis: "
                  << Statistics::excessKurtosis(trainingReturns) << '\n';

    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}
