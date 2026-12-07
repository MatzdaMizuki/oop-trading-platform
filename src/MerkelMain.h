// MIXED FILE: the base is course-provided code (the "Merklerex" exchange simulator).
// My additions are marked "This is my code" / "End of my code" (and listed in README.md).
#pragma once
#include <vector>
#include "OrderBookEntry.h"
#include "OrderBook.h"
#include "Wallet.h"
class MerkelMain
{
  public:
      MerkelMain() = default;
     /** Call this to start the sim */
     void init();

  private:
    void printMenu();
    void printHelp();
    void printMarketStats();
    void drawCandlestick();
    void enterAsk();
    void enterBid();
    void printWallet();
    void showSalesData();
    void gotoNextTimeframe();
    int getUserOption();
    void processUserOption(int userOption);
    std::string currentTime;



  // Location of the CSV data file:
  //   The path below is relative to the folder you run the program from.
  //   Put the dataset (see README.md) at data/20200601.csv, or point it
  //   to the small sample file data/sample.csv.
     OrderBook orderBook{"data/sample.csv"};
     Wallet wallet;
};
