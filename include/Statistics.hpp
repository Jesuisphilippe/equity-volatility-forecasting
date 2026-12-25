#pragma once

#include <vector>

namespace Statistics {
    double mean(const std::vector<double>& values);
    double variance(const std::vector<double>& values);
    double annualizedVolatility(const std::vector<double>& values);
    double skewness(const std::vector<double>& values);
    double excessKurtosis(const std::vector<double>& values);
}
