// MIXED FILE: the base is course-provided code (the "Merklerex" exchange simulator).
// My additions are marked "This is my code" / "End of my code" (and listed in README.md).
# pragma once
#include <string>
enum class OrderBookType{bid, ask, unknown, asksale, bidsale};
class OrderBookEntry
{
  public:
     /** Create a new OrderBookEntry with the price
     * set to the sent value
     */
     OrderBookEntry( double _price,
                double _amount,
                std::string _timestamp,
                std::string _product,
                OrderBookType _orderType,
                std::string username = "dataset");

      static OrderBookType stringToOrderBookType(std::string s);

      static bool compareByTimestamp(OrderBookEntry& e1, OrderBookEntry& e2)
      {
          return e1.timestamp < e2.timestamp;
      }
      static bool compareByPriceAsc(OrderBookEntry& e1, OrderBookEntry& e2)
      {
          return e1.price < e2.price;
      }
      static bool compareByPriceDesc(OrderBookEntry& e1, OrderBookEntry& e2)
      {
          return e1.price > e2.price;
      }
      double price;
      double amount;
      std::string timestamp;
      std::string product;
      OrderBookType orderType;
      std::string username;
      // This is my code
      std::string getHourLevelTimestamp() const;
      // End of my code
};

