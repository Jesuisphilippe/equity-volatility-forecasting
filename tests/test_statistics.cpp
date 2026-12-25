#include "Statistics.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

void checkClose(double actual, double expected) {
    if (!std::isfinite(actual) ||
        std::abs(actual - expected) > 1e-10) {
        throw std::runtime_error("Unexpected statistical result");
    }
}

int main() {
    try {
        std::vector<double> sample = {1, 2, 3, 4, 5};

        checkClose(Statistics::mean(sample), 3.0);
        checkClose(Statistics::variance(sample), 2.5);

        checkClose(
            Statistics::annualizedVolatility(sample),
            std::sqrt(252.0 * 2.5)
        );

        checkClose(Statistics::skewness(sample), 0.0);
        checkClose(Statistics::excessKurtosis(sample), -1.3);

        checkClose(Statistics::variance({2, 2, 2}), 0.0);

        std::cout << "All statistics tests passed.\n";
        return 0;

    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
