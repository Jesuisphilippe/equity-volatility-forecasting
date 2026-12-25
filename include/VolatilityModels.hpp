#pragma once

#include <vector>
#include <cstddef>

namespace VolatilityModels {

    std::vector<double> historicalVariance(
        const std::vector<double>& returns,
        std::size_t window = 21
    );

    std::vector<double> ewmaVariance(
        const std::vector<double>& returns,
        double lambda = 0.94,
        std::size_t initializationWindow = 21
    );

}
