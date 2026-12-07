// MIXED FILE: the base is course-provided code (the "Merklerex" exchange simulator).
// My additions are marked "This is my code" / "End of my code" (and listed in README.md).
#pragma once
#include "OrderBookEntry.h"
#include "CSVReader.h"
#include <string>
#include <vector>
class OrderBook
{
public:
  /** Construct, reading a csv data file */
  OrderBook(std::string filename);
  /** return vector of all know products in the dataset*/
  std::vector<std::string> getKnownProducts();
  /** return vector of Orders according to the sent filters*/
  std::vector<OrderBookEntry> getOrders(OrderBookType type,
                           std::string product,
                           std::string timestamp);

  std::vector<OrderBookEntry> getOrdersForCandleStick(OrderBookType type, std::string product);


  /** returns the earliest time in the orderbook */
  std::string getEarliestTime();
  /** returns the next time after the sent time in the orderbook
   If there is no newer time, use the first time */
  std::string getNextTime(const std::string& timestamp);
  void insertOrder(OrderBookEntry& order);
  std::vector<OrderBookEntry> matchAsksToBids(std::string product, std::string timestamp);

  /**return the price of the highest bid in the sent set**/
  static double getHighPrice(std::vector<OrderBookEntry>& orders);
  /** return the price of the lowest bid in the sent set */
  static double getLowPrice(std::vector<OrderBookEntry>& orders);
  //This is my code. Added for candle stick to get historical high and low for all hours while original high low is only for currenttime which is used for bid & show stats
  double getHighPriceForCandlestick(const std::string& product, const std::string& timestamp);
  double getLowPriceForCandlestick(const std::string& product, const std::string& timestamp);
  // This is my code. Taking similar approach to getHighPriceForCandlestick, it get the price for the first and the last price from each timestamp.
  double getOpenPriceForCandlestick(const std::string& product, const std::string& timestamp);
  double getClosePriceForCandlestick(const std::string& product, const std::string& timestamp);
private:
   std::vector<OrderBookEntry> orders;
};
