#include "VolatilityModels.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

void checkClose(double actual, double expected) {
    if (!std::isfinite(actual) ||
        std::abs(actual - expected) > 1e-10) {
        throw std::runtime_error("Unexpected forecast");
    }
}

int main() {
    try {
        std::vector<double> returns = {
            0.01, -0.01, -0.02, 0.03, 0.01
        };

        auto historical =
            VolatilityModels::historicalVariance(returns, 2);

        auto ewma =
            VolatilityModels::ewmaVariance(returns, 0.94, 2);

        checkClose(historical[2], 0.0002);
        checkClose(ewma[2], 0.0001);
        checkClose(ewma[3], 0.000118);

        // Verify absence of look-ahead bias
        auto modifiedReturns = returns;
        modifiedReturns[3] = 0.50;

        auto modifiedHistorical =
            VolatilityModels::historicalVariance(modifiedReturns, 2);

        auto modifiedEwma =
            VolatilityModels::ewmaVariance(modifiedReturns, 0.94, 2);

        checkClose(historical[3], modifiedHistorical[3]);
        checkClose(ewma[3], modifiedEwma[3]);

        if (std::abs(ewma[4] - modifiedEwma[4]) < 1e-10) {
            throw std::runtime_error("EWMA did not react to shock");
        }

        std::cout << "All volatility model tests passed.\n";
        return 0;

    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
