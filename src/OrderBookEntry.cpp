// MIXED FILE: the base is course-provided code (the "Merklerex" exchange simulator).
// My additions are marked "This is my code" / "End of my code" (and listed in README.md).
#include "OrderBookEntry.h"
OrderBookEntry::OrderBookEntry( double _price,
                      double _amount,
                      std::string _timestamp,
                      std::string _product,
                      OrderBookType _orderType,
                      std::string _username)
//Initialization list
: price(_price),
  amount(_amount),
  timestamp(_timestamp),
  product(_product),
  orderType(_orderType),
  username( _username)
{

}
OrderBookType OrderBookEntry::stringToOrderBookType(std::string s)
{
   if (s == "ask")
   {
      return OrderBookType::ask;
   }
   if (s == "bid")
   {
      return OrderBookType::bid;
   }
   return OrderBookType::unknown;
}
// This is my code.
// Purpose:
   // Create hourly time stamp.

// Declares that the output is string and does not change the original value of OrderBookEntry.
std::string OrderBookEntry::getHourLevelTimestamp() const {

    // Substring of timestamp, from index 0 to 13, created.
    // This effectively extracts the "YYYY-MM-DD HH" part of the timestamp.
    return timestamp.substr(0, 13);
}

// End of my code

