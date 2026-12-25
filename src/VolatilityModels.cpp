#include "VolatilityModels.hpp"
#include "Statistics.hpp"

#include <cmath>
#include <limits>
#include <stdexcept>

namespace VolatilityModels {

std::vector<double> historicalVariance(
    const std::vector<double>& returns,
    std::size_t window
) {
    if (window < 2 || returns.size() <= window) {
        throw std::invalid_argument("Invalid historical window");
    }

    std::vector<double> forecasts(
        returns.size(),
        std::numeric_limits<double>::quiet_NaN()
    );

    for (std::size_t t = window; t < returns.size(); ++t) {
        std::vector<double> sample(
            returns.begin() + t - window,
            returns.begin() + t
        );

        forecasts[t] = Statistics::variance(sample);
    }

    return forecasts;
}

std::vector<double> ewmaVariance(
    const std::vector<double>& returns,
    double lambda,
    std::size_t initializationWindow
) {
    if (!std::isfinite(lambda) || lambda <= 0.0 ||
        lambda >= 1.0 || initializationWindow == 0 ||
        returns.size() <= initializationWindow) {
        throw std::invalid_argument("Invalid EWMA parameters");
    }

    std::vector<double> forecasts(
        returns.size(),
        std::numeric_limits<double>::quiet_NaN()
    );

    double h = 0.0;

    for (std::size_t i = 0; i < initializationWindow; ++i) {
        h += returns[i] * returns[i];
    }

    h /= initializationWindow;

    forecasts[initializationWindow] = h;

    for (std::size_t t = initializationWindow + 1;
         t < returns.size(); ++t) {

        double previousReturn = returns[t - 1];

        h = lambda * h
            + (1.0 - lambda) * previousReturn * previousReturn;

        forecasts[t] = h;
    }

    return forecasts;
}

}
