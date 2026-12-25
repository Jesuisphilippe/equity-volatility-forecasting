import argparse
from pathlib import Path

import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

from statsmodels.graphics.tsaplots import plot_acf
from statsmodels.stats.diagnostic import het_arch
from scipy.stats import jarque_bera


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("ticker")
    args = parser.parse_args()

    ticker = args.ticker

    data = pd.read_csv(
        f"data/{ticker}.csv",
        index_col="Date",
        parse_dates=True
    )

    returns = np.log(data["Close"]).diff().dropna()
    returns = returns.loc["2015":"2019"]

    rolling_vol = returns.rolling(21).std() * np.sqrt(252)

    output = Path("results/figures")
    output.mkdir(parents=True, exist_ok=True)

    fig, axes = plt.subplots(2, 2, figsize=(14, 8))

    axes[0, 0].plot(returns)
    axes[0, 0].set_title("Daily log returns")

    axes[0, 1].plot(rolling_vol * 100)
    axes[0, 1].set_title("21-day annualized volatility (%)")

    plot_acf(returns, lags=30, ax=axes[1, 0])
    axes[1, 0].set_title("Autocorrelation of returns")

    plot_acf(returns ** 2, lags=30, ax=axes[1, 1])
    axes[1, 1].set_title("Autocorrelation of squared returns")

    fig.suptitle(f"{ticker} — Volatility Analysis")
    fig.tight_layout()

    fig.savefig(
        output / f"{ticker}_analysis.png",
        dpi=150
    )

    jb = jarque_bera(returns)
    arch = het_arch(returns - returns.mean(), nlags=10)

    print(f"Jarque-Bera p-value: {jb.pvalue:.6g}")
    print(f"ARCH-LM p-value: {arch[1]:.6g}")

    plt.show()


if __name__ == "__main__":
    main()
