#include "MarketData.hpp"
#include "Statistics.hpp"
#include "VolatilityModels.hpp"

#include <iostream>
#include <exception>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: volatility_engine <csv_file>\n";
        return 1;
    }

    try {
        // Market data
        MarketData marketData;

        marketData.loadCSV(argv[1]);
        marketData.printHead();

        auto returns = marketData.computeLogReturns();
        const auto& dates = marketData.getDates();

        std::cout << "\nNumber of prices: "
                  << marketData.getPrices().size() << '\n';

        std::cout << "Number of returns: "
                  << returns.size() << '\n';

        std::cout << "First log return: "
                  << returns.at(0) << '\n';

        // Training and analysis samples
        std::vector<double> trainingReturns;
        std::vector<double> analysisReturns;
        std::vector<std::string> analysisDates;

        for (std::size_t i = 0; i < returns.size(); ++i) {
            const auto& date = dates[i + 1];

            if (date >= "2015-01-01" && date < "2020-01-01") {
                trainingReturns.push_back(returns[i]);
            }

            if (date >= "2015-01-01") {
                analysisReturns.push_back(returns[i]);
                analysisDates.push_back(date);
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

        // Volatility forecasting models
        auto historical =
            VolatilityModels::historicalVariance(analysisReturns);

        auto ewma =
            VolatilityModels::ewmaVariance(analysisReturns);

        // First out-of-sample forecast
        for (std::size_t t = 21; t < analysisReturns.size(); ++t) {
            if (analysisDates[t] >= "2020-01-01") {
                std::cout << "\nFirst out-of-sample forecast\n";

                std::cout << "Target date: "
                          << analysisDates[t] << '\n';

                std::cout << "Historical variance: "
                          << historical[t] << '\n';

                std::cout << "EWMA variance: "
                          << ewma[t] << '\n';

                break;
            }
        }

    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}
