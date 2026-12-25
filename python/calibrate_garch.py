import argparse

import numpy as np
import pandas as pd
from scipy.optimize import minimize

WARMUP = 21


def load_returns(ticker):
    df = pd.read_csv(f"data/{ticker}.csv")

    df.columns = df.columns.str.strip().str.lower()

    df["date"] = pd.to_datetime(df["date"])
    df = df.set_index("date").sort_index()

    prices = df["close"].astype(float)

    if prices.isna().any() or (prices <= 0).any():
        raise ValueError("Invalid closing prices")

    returns = np.log(prices / prices.shift(1)).dropna()

    return returns.loc["2015-01-01":"2019-12-31"]


def forecast_variance(returns, params):
    omega, alpha, beta = params

    variances = np.full(len(returns), np.nan)

    variances[WARMUP] = max(
        np.mean(returns[:WARMUP] ** 2),
        1e-12
    )

    for t in range(WARMUP + 1, len(returns)):
        variances[t] = (
            omega
            + alpha * returns[t - 1] ** 2
            + beta * variances[t - 1]
        )

    return variances


def negative_log_likelihood(params, returns):
    h = forecast_variance(returns, params)[WARMUP:]
    r = returns[WARMUP:]

    if np.any(h <= 0) or not np.all(np.isfinite(h)):
        return 1e20

    return 0.5 * np.sum(
        np.log(2 * np.pi)
        + np.log(h)
        + r ** 2 / h
    )


def calibrate(returns):
    # Percentage returns improve numerical conditioning.
    scaled_returns = returns * 100

    variance = np.var(scaled_returns)

    constraints = {
        "type": "ineq",
        "fun": lambda p: 0.999999 - p[1] - p[2]
    }

    bounds = [
        (1e-10, None),
        (0.0, 1.0),
        (0.0, 1.0)
    ]

    results = []

    for alpha, beta in [
        (0.05, 0.90),
        (0.10, 0.80),
        (0.15, 0.70)
    ]:
        initial_params = [
            variance * (1 - alpha - beta),
            alpha,
            beta
        ]

        result = minimize(
            negative_log_likelihood,
            initial_params,
            args=(scaled_returns,),
            method="SLSQP",
            bounds=bounds,
            constraints=constraints,
            options={
                "maxiter": 1000,
                "ftol": 1e-9
            }
        )

        if result.success and np.isfinite(result.fun):
            results.append(result)

    if not results:
        raise RuntimeError("GARCH calibration failed")

    best = min(results, key=lambda r: r.fun)

    omega, alpha, beta = best.x

    # Convert omega back to decimal-return units.
    return np.array([omega / 10000, alpha, beta])


def compare_with_arch(returns):
    try:
        from arch import arch_model
    except ImportError:
        print("\narch comparison unavailable")
        return

    model = arch_model(
        returns * 100,
        mean="Zero",
        vol="GARCH",
        p=1,
        q=1,
        dist="normal"
    )

    result = model.fit(disp="off")

    print("\nARCH library reference")
    print("Converged:", result.convergence_flag == 0)
    print("Omega:", result.params["omega"] / 10000)
    print("Alpha:", result.params["alpha[1]"])
    print("Beta:", result.params["beta[1]"])


def main():
    parser = argparse.ArgumentParser()

    parser.add_argument("ticker")

    args = parser.parse_args()

    returns = load_returns(args.ticker).to_numpy()

    if len(returns) <= WARMUP:
        raise ValueError("Insufficient training data")

    params = calibrate(returns)

    omega, alpha, beta = params

    persistence = alpha + beta

    if omega <= 0 or alpha < 0 or beta < 0 or persistence >= 1:
        raise RuntimeError("Invalid calibrated parameters")

    long_run_variance = omega / (1 - persistence)

    print("GARCH(1,1) calibration")
    print("Observations:", len(returns))
    print("Omega:", omega)
    print("Alpha:", alpha)
    print("Beta:", beta)
    print("Persistence:", persistence)

    print(
        "Long-run annualized volatility:",
        np.sqrt(252 * long_run_variance) * 100,
        "%"
    )

    print(
        "Training NLL:",
        negative_log_likelihood(params, returns)
    )

    compare_with_arch(returns)

    print("\nRun the C++ engine:")
    print(
        f"./build/volatility_engine data/{args.ticker}.csv "
        f"{omega:.17g} {alpha:.17g} {beta:.17g}"
    )


if __name__ == "__main__":
    main()
