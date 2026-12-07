# Merklerex: crypto-exchange simulator with a text-based candlestick chart (C++)

A command-line trading platform written in C++ for the *Object Oriented Programming* module
(University of London / Goldsmiths BSc Computer Science, midterm project).
It replays a day of cryptocurrency order-book data, lets you place bids and asks against a
wallet, and, my addition, **draws candlestick (OHLC) and volume charts as text in the terminal**.

```
0.02189301          |                    ^
0.02182470          |                    C      ^ high   v low
0.02171691          |                    O      O open   C close
0.02160332          |                    v
                    --------------------17h------------------
```

## What is mine and what is provided

| Part | Origin |
|---|---|
| `CSVReader`, `Wallet`, `main.cpp` | Provided by the course, unchanged |
| `OrderBook`, `OrderBookEntry`, `MerkelMain` | Course base (the exchange simulator and menu); **my additions are marked** with `This is my code` / `End of my code` comments |
| `TextBasedPlotter` (.h/.cpp) | **Mine**: the whole candlestick and volume plotter |

My additions to the course classes:
- `OrderBookEntry::getHourLevelTimestamp()`: truncates a timestamp to the hour (`YYYY/MM/DD HH`) so orders can be grouped per hour.
- `OrderBook::getOrdersForCandleStick()`: filters one product and order type over the whole day, sorted by time.
- `OrderBook::get{High,Low,Open,Close}PriceForCandlestick()`: hourly price helpers.
- `MerkelMain::drawCandlestick()` (menu option 7): asks for a product and order type, builds per-hour high, low, open, close and volume with `std::map`, then calls the plotter. Also error handling when there is no data.

## What I learned
- Splitting responsibilities across classes (data in `OrderBookEntry`, queries in `OrderBook`, user flow in `MerkelMain`, drawing in its own class) and deciding where a new method belongs.
- Using `std::map`, `std::set` and iterators to aggregate time-series data and to scale prices onto a character grid.
- Reusing provided code (`compareByTimestamp`, sorting with `std::sort`) rather than rewriting it.
- Careful handling of edge cases: empty data, very small prices (8-decimal precision for DOGE), initialising a "minimum" with the largest double.

## Build and run
```
make
./merklerex
```
Choose `7` to draw a candlestick chart, then pick a product and order type.

Data: `data/sample.csv` (a small excerpt from the course, containing one hour of ETH/BTC, so the chart shows a single bar; a few rows are deliberately malformed, which the reader reports and skips).
The full day of data used for the midterm (`20200601.csv`, about 62 MB) is course material and is not included. To use it, place it in `data/` and change the path in `src/MerkelMain.h`.

## Note on provenance
The course-provided files are included only so the project compiles and runs. They are not my original work. This repository was reconstructed from my submitted code listings.
