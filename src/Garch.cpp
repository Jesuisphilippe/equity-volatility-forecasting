#include "Garch.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace Garch
{
    bool isValid(const GarchParameters& params)
    {
        return std::isfinite(params.omega)
            && std::isfinite(params.alpha)
            && std::isfinite(params.beta)
            && params.omega > 0.0
            && params.alpha >= 0.0
            && params.beta >= 0.0
            && params.alpha + params.beta < 1.0;
    }

    double unconditionalVariance(
        const GarchParameters& params)
    {
        if (!isValid(params))
        {
            throw std::invalid_argument(
                "Invalid GARCH parameters"
            );
        }

        return params.omega /
            (1.0 - params.alpha - params.beta);
    }

    std::vector<double> forecast(
        const std::vector<double>& returns,
        const GarchParameters& params,
        std::size_t warmup)
    {
        if (!isValid(params))
        {
            throw std::invalid_argument(
                "Invalid GARCH parameters"
            );
        }

        if (warmup == 0 || returns.size() <= warmup)
        {
            throw std::invalid_argument(
                "Insufficient return observations"
            );
        }

        for (double r : returns)
        {
            if (!std::isfinite(r))
            {
                throw std::invalid_argument(
                    "Non-finite return"
                );
            }
        }

        std::vector<double> variances(
            returns.size(),
            std::numeric_limits<double>::quiet_NaN()
        );

        double initialVariance = 0.0;

        for (std::size_t i = 0; i < warmup; ++i)
        {
            initialVariance += returns[i] * returns[i];
        }

        initialVariance /= static_cast<double>(warmup);

        variances[warmup] = std::max(
            initialVariance, 1e-12
        );

        for (std::size_t t = warmup + 1;
             t < returns.size(); ++t)
        {
            variances[t] =
                params.omega
                + params.alpha
                    * returns[t - 1] * returns[t - 1]
                + params.beta * variances[t - 1];
        }

        return variances;
    }

    double negativeLogLikelihood(
        const std::vector<double>& returns,
        const GarchParameters& params,
        std::size_t warmup)
    {
        const auto variances =
            forecast(returns, params, warmup);

        const double pi = std::acos(-1.0);

        double nll = 0.0;

        for (std::size_t t = warmup;
             t < returns.size(); ++t)
        {
            const double h = variances[t];
            const double r = returns[t];

            if (!std::isfinite(h) || h <= 0.0)
            {
                throw std::runtime_error(
                    "Invalid conditional variance"
                );
            }

            nll += 0.5 * (
                std::log(2.0 * pi)
                + std::log(h)
                + r * r / h
            );
        }

        return nll;
    }
}
