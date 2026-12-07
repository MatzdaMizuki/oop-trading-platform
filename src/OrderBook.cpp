// MIXED FILE: the base is course-provided code (the "Merklerex" exchange simulator).
// My additions are marked "This is my code" / "End of my code" (and listed in README.md).
#include "OrderBook.h"
#include "CSVReader.h"
#include <map>
#include <algorithm>
#include <iostream>
/** Construct, reading a csv data file */
OrderBook::OrderBook(std::string filename)
{
   orders = CSVReader::readCSV(filename);
};
/** return vector of all know products in the dataset*/
std::vector<std::string> OrderBook::getKnownProducts()
{
   std::vector<std::string> products;
   std::map<std::string, bool>prodMap;
   for (const OrderBookEntry& e : orders)
   {
      prodMap[e.product] = true;
   }
   for (auto const&e : prodMap)
   {
      products.push_back(e.first);
   }
   return products;
};
/** return vector of Orders according to the sent filters*/
std::vector<OrderBookEntry> OrderBook::getOrders(OrderBookType type,
                               std::string product,
                               std::string timestamp)
{
   std::vector<OrderBookEntry> orders_sub;
   for (OrderBookEntry& e: orders)
   {
      if (e.orderType == type &&
         e.product == product &&
         e.timestamp == timestamp)
      {
         orders_sub.push_back(e);
      }
   }
   return orders_sub;
};
double OrderBook::getLowPrice(std::vector<OrderBookEntry>& orders)
{
   //double min{0};
   double min = orders[0].price;
   for (OrderBookEntry& e : orders)
     {
         if (e.price < min)min = e.price;

     }
     return min;
};
double OrderBook::getHighPrice(std::vector<OrderBookEntry>& orders)
{

     double max = orders[0].price;
     for (OrderBookEntry& e : orders)
     {
       if (e.price > max)max = e.price;

     }
     return max;
};

// This is my code.
// Purpose:
   // To gater data for user selected product & order type.
   // Inspired from getOrders method. The key difference compared to getOrders:
   // GetOrders method filter by timestamp whereas getOrdersForCandleStick method gathers all time range from data source.

std::vector<OrderBookEntry>
OrderBook::getOrdersForCandleStick(OrderBookType type,
                                          std::string product)
// Parameters:
   // 1) type: Specifies the type of the order (like bid or ask)
   // 2) product: The product or asset for which you want the orders.
{
   std::vector<OrderBookEntry> candlestick_orders; // A temporary vector to store the filtered orders.
   for (OrderBookEntry& e : orders) // The for loop iterates over each OrderBookEntry (e) matches the specified order type and product.
   {
       if (e.orderType == type && e.product == product)
       {
          candlestick_orders.push_back(e); // if condition is true, e is added to the orders_sub vector.
       }
   }
       // Sort the filtered orders by timestamp
       // Reusing compareByTimestamp method provided by lecture in OrderBookEntry header file.
     // In MerkelMain draw candlestick method, Open & Close prices are calcualted based on assumption that original data is sorted.
     std::sort(candlestick_orders.begin(), candlestick_orders.end(), OrderBookEntry::compareByTimestamp);

     return candlestick_orders;// returns candlestick_orders, which is a vector of OrderBookEntry objects that meet the specified criteria.
}
// End of my code

std::string OrderBook::getEarliestTime()
{
  return orders[0].timestamp;
}
std::string OrderBook::getNextTime(const std::string& timestamp)
{
  std::string next_timestamp = "";
  for (OrderBookEntry& e : orders)
  {
     if (e.timestamp > timestamp)
     {
        next_timestamp = e.timestamp;
        break;
     }
     if (next_timestamp == "")
     {
        next_timestamp = getEarliestTime();
     }
  }
  return next_timestamp;
}
void OrderBook::insertOrder(OrderBookEntry& order)
{
  orders.push_back(order);

std::sort(orders.begin(),orders.end(),OrderBookEntry::compareByTimestamp);
}
std::vector<OrderBookEntry> OrderBook::matchAsksToBids(std::string product, std::string timestamp)
{
  // asks = orderbook.asks
  std::vector<OrderBookEntry> asks = getOrders(OrderBookType::ask,
                             product,
                             timestamp);
  // bids = orderbook.bids
  std::vector<OrderBookEntry> bids = getOrders(OrderBookType::bid,
                             product,
                             timestamp);
  // sales = []
  std::vector<OrderBookEntry> sales;
  // sort asks lowest first
  std::sort(asks.begin(),asks.end(),OrderBookEntry::compareByPriceAsc);
  // sort bids highest first
  std::sort(bids.begin(),bids.end(),OrderBookEntry::compareByPriceDesc);
  // for ask in asks:
  std::cout << "max ask " << asks[asks.size()-1].price << std::endl;
  std::cout << "min ask " << asks[0].price << std::endl;
  std::cout << "max bid " << bids[0].price << std::endl;
  std::cout << "min bid " << bids[bids.size()-1].price << std::endl;

  for (OrderBookEntry& ask : asks)
  {
    //std::cout << "Ask p: " << ask.price << " a: " << ask.amount << std::endl;
  // for bid in bids:
    for (OrderBookEntry& bid : bids)
    {
       //std::cout << "bid p: " << bid.price << " a: " << bid.amount << std::endl;

         //      if bid.price >= ask.price # we have a match
         if(bid.price >= ask.price)
         {
            //std::cout << "bid price is right " << std::endl;
   //          sale = new order()
   //          sale.price = ask.price
            OrderBookEntry sale{ask.price, 0, timestamp, product, OrderBookType::asksale};
            //OrderBookType type = OrderBookType::asksale;
            if (bid.username == "simuser")
            {
               sale.username = "simuser";
               sale.orderType = OrderBookType::bidsale;
            }
            if (ask.username == "simuser")
            {
               sale.username = "simuser";
               sale.orderType = OrderBookType::asksale;
            }
      //         # now work out how much was sold and
      //         # create new bids and asks covering
      //         # anything that was not sold
      //         if bid.amount == ask.amount: # bid completely clears ask
            if(bid.amount == ask.amount)
            {
//             sale.amount = ask.amount
                    sale.amount = ask.amount;
//                  sales.append(sale)
                    sales.push_back(sale);
//                  bid.amount = 0 # make sure the bid is not processed again
                    bid.amount = 0;
//                  # can do no more with this ask
//                  # go onto the next ask
//                  break
                    break;
               }
               //        if bid.amount > ask.amount: # ask is completely gone slice the bid
               if(bid.amount > ask.amount)
               {
                  sale.amount = ask.amount;
                  sales.push_back(sale);
                  bid.amount = bid.amount-ask.amount;
                  //           # ask is completely gone, so go to next ask
                  //           break
                  break;
               }
               //        if bid.amount < ask.amount # bid is completely gone, slice the ask
               if(bid.amount < ask.amount && bid.amount >0)
               {
                  sale.amount = bid.amount;
                  sales.push_back(sale);
                  ask.amount = ask.amount-bid.amount;
                  bid.amount = 0;
                  continue;
               }
           }
       }
     }
     return sales;
}

