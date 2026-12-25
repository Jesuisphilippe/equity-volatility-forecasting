#pragma once

#include <vector>
#include <cstddef>

struct GarchParameters
{
    double omega;
    double alpha;
    double beta;
};

namespace Garch
{
    bool isValid(const GarchParameters& params);

    double unconditionalVariance(
        const GarchParameters& params
    );

    std::vector<double> forecast(
        const std::vector<double>& returns,
        const GarchParameters& params,
        std::size_t warmup = 21
    );

    double negativeLogLikelihood(
        const std::vector<double>& returns,
        const GarchParameters& params,
        std::size_t warmup = 21
    );
}
