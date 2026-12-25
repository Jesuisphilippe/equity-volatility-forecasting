#include "Garch.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

void testParameters()
{
    assert(Garch::isValid({0.00001, 0.1, 0.85}));

    assert(!Garch::isValid({-0.00001, 0.1, 0.85}));

    assert(!Garch::isValid({0.00001, -0.1, 0.85}));

    assert(!Garch::isValid({0.00001, 0.2, 0.9}));
}

void testUnconditionalVariance()
{
    const GarchParameters params{0.00001, 0.1, 0.8};

    const double variance =
        Garch::unconditionalVariance(params);

    assert(std::abs(variance - 0.0001) < 1e-10);
}

void testForecast()
{
    const std::vector<double> returns{
        0.01, -0.01, 0.03, -0.02
    };

    const GarchParameters params{0.00002, 0.1, 0.8};

    const auto variances =
        Garch::forecast(returns, params, 2);

    assert(variances.size() == returns.size());

    assert(std::isnan(variances[0]));
    assert(std::isnan(variances[1]));

    assert(std::abs(variances[2] - 0.0001) < 1e-10);
    assert(std::abs(variances[3] - 0.00019) < 1e-10);
}

void testNoLookAhead()
{
    std::vector<double> returns{
        0.01, -0.01, 0.03, 0.02
    };

    const GarchParameters params{0.00002, 0.1, 0.8};

    const auto original =
        Garch::forecast(returns, params, 2);

    returns[2] = 0.2;

    const auto modified =
        Garch::forecast(returns, params, 2);

    assert(original[2] == modified[2]);

    assert(modified[3] > original[3]);
}

void testLikelihood()
{
    const std::vector<double> returns{
        0.01, -0.01, 0.03, -0.02
    };

    const GarchParameters params{0.00002, 0.1, 0.8};

    const double nll =
        Garch::negativeLogLikelihood(returns, params, 2);

    const double pi = std::acos(-1.0);

    const double expected = 0.5 * (
        std::log(2.0 * pi * 0.0001)
        + 0.0009 / 0.0001
        + std::log(2.0 * pi * 0.00019)
        + 0.0004 / 0.00019
    );

    assert(std::isfinite(nll));
    assert(std::abs(nll - expected) < 1e-10);
}

int main()
{
    testParameters();
    testUnconditionalVariance();
    testForecast();
    testNoLookAhead();
    testLikelihood();

    std::cout << "All GARCH tests passed.\n";

    return 0;
}
