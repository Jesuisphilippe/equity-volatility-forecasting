import argparse
from pathlib import Path

import yfinance as yf


def download_prices(ticker: str, start: str, end: str):
    data = yf.download(
        ticker,
        start=start,
        end=end,
        auto_adjust=True
    )

    if data.empty:
        raise ValueError(f"No data found for {ticker}")

    prices = data["Close"].copy()
    prices.columns = ["Close"]

    return prices


def main():
    parser = argparse.ArgumentParser(
        description="Download historical equity prices"
    )

    parser.add_argument("ticker", type=str)
    parser.add_argument("start", type=str)
    parser.add_argument("end", type=str)

    args = parser.parse_args()

    prices = download_prices(args.ticker, args.start, args.end)

    output = Path("data") / f"{args.ticker}.csv"
    output.parent.mkdir(parents=True, exist_ok=True)

    prices.to_csv(output)

    print(prices.head())
    print(f"Saved {len(prices)} observations to {output}")


if __name__ == "__main__":
    main()
