#include "Statistics.hpp"

#include <cmath>
#include <numeric>
#include <stdexcept>

namespace Statistics {

double mean(const std::vector<double>& values) {
    if (values.empty()) {
        throw std::invalid_argument("Empty sample");
    }

    return std::accumulate(
        values.begin(), values.end(), 0.0
    ) / values.size();
}

double variance(const std::vector<double>& values) {
    if (values.size() < 2) {
        throw std::invalid_argument("Insufficient observations");
    }

    double mu = mean(values);
    double sum = 0.0;

    for (double x : values) {
        double d = x - mu;
        sum += d * d;
    }

    return sum / (values.size() - 1);
}

double annualizedVolatility(const std::vector<double>& values) {
    return std::sqrt(252.0 * variance(values));
}

double skewness(const std::vector<double>& values) {
    double mu = mean(values);
    double m2 = 0.0;
    double m3 = 0.0;

    for (double x : values) {
        double d = x - mu;
        m2 += d * d;
        m3 += d * d * d;
    }

    m2 /= values.size();
    m3 /= values.size();

    if (m2 == 0.0) {
        throw std::invalid_argument("Zero variance");
    }

    return m3 / std::pow(m2, 1.5);
}

double excessKurtosis(const std::vector<double>& values) {
    double mu = mean(values);
    double m2 = 0.0;
    double m4 = 0.0;

    for (double x : values) {
        double d = x - mu;
        m2 += d * d;
        m4 += std::pow(d, 4);
    }

    m2 /= values.size();
    m4 /= values.size();

    if (m2 == 0.0) {
        throw std::invalid_argument("Zero variance");
    }

    return m4 / (m2 * m2) - 3.0;
}

}
