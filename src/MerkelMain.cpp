// MIXED FILE: the base is course-provided code (the "Merklerex" exchange simulator).
// My additions are marked "This is my code" / "End of my code" (and listed in README.md).
#include <iostream>
#include <vector>
#include <iomanip> // This is my code. Added for std::setw and std::setprecision
#include <cmath> // This is my code. Added for floor and log10
#include <map> // This is my code. Added for std::map
#include "MerkelMain.h"
#include "OrderBookEntry.h"
#include "CSVReader.h"
#include "TextBasedPlotter.h"
/** your main function should call this */
void MerkelMain::init()
{
   int input;
   currentTime = orderBook.getEarliestTime();
       std::cout << "Current time is: " << currentTime << std::endl;
   wallet.insertCurrency("BTC", 10);
   while(true)
   {
       printMenu();
       input = getUserOption();
       processUserOption(input);
   }
}
void MerkelMain::printMenu()
{
   // 1 print help
   std::cout << "1: Print help " << std::endl;
   // 2 print exchange stats
   std::cout << "2: Print exchange stats " << std::endl;
   // 3 make an offer
   std::cout << "3: Place an ask " << std::endl;
   // 4 make a bid
   std::cout << "4: Place a bid " << std::endl;
   // 5 print wallet
   std::cout << "5: Print wallet " << std::endl;
   // 6 continue
   std::cout << "6: Continue" << std::endl;
   std::cout << "7: Draw candlestick chart" << std::endl;

  std::cout << "================ " << std::endl;
  std::cout << "Current time: " << currentTime << std::endl;
}
void MerkelMain::printHelp()
{
  std::cout << "Help - your aim is to make money." << std::endl;
  std::cout << "Analyse the market and make bids" << std::endl;
    std::cout << "and offers. " << std::endl;
}

// This is my code. Updated printMarketStas() to add error handling in case there is no data.
void MerkelMain::printMarketStats()
{
   for (const std::string& p : orderBook.getKnownProducts()) {
      std::cout << "Product: " << p << std::endl;

    std::vector<OrderBookEntry> askEntries =
orderBook.getOrders(OrderBookType::ask, p, currentTime);
    if (!askEntries.empty()) {
       double maxAsk = OrderBook::getHighPrice(askEntries);
       double minAsk = OrderBook::getLowPrice(askEntries);
       std::cout << "Asks seen: " << askEntries.size() << std::endl;
       std::cout << "Max ask: " << maxAsk << std::endl;
       std::cout << "Min ask: " << minAsk << std::endl;
    } else {
       std::cout << "No asks to display for this product and time." << std::endl;
    }

      std::vector<OrderBookEntry> bidEntries =
orderBook.getOrders(OrderBookType::bid, p, currentTime);
      if (!bidEntries.empty()) {
         double maxBid = OrderBook::getHighPrice(bidEntries);
         double minBid = OrderBook::getLowPrice(bidEntries);
         std::cout << "Bids seen: " << bidEntries.size() << std::endl;
         std::cout << "Max bid: " << maxBid << std::endl;
         std::cout << "Min bid: " << minBid << std::endl;
      } else {
         std::cout << "No bids to display for this product and time." << std::endl;
      }
   }
}
// This is my code.
void MerkelMain::drawCandlestick() {
// Purpose:
   // Display Options to User
   // Referred to the method of Print Menu method.
   std::cout << "You chose 7. Please choose the product and order type you are interested in." << std::endl;
   std::cout << "1: BTC/USDT.bid" << std::endl;
   std::cout << "2: BTC/USDT.ask" << std::endl;
   std::cout << "3: ETH/USDT.bid" << std::endl;
   std::cout << "4: ETH/USDT.ask" << std::endl;
   std::cout << "5: DOGE/USDT.bid" << std::endl;
  std::cout << "6: DOGE/USDT.ask" << std::endl;
  std::cout << "7: ETH/BTC.bid" << std::endl;
  std::cout << "8: ETH/BTC.bid" << std::endl;
  std::cout << "9: DOGE/BTC.bid" << std::endl;
  std::cout << "10: DOGE/BTC.ask" << std::endl;

// Purpose:
   // Define a Map for Product and Order Type.
   // Map creates pairs (productMap) for key (integer 1-10) and value (pair containing product and order type)
   std::map<int, std::pair<std::string, OrderBookType>> productMap = {
      {1, {"BTC/USDT", OrderBookType::bid}},
      {2, {"BTC/USDT", OrderBookType::ask}},
      {3, {"ETH/USDT", OrderBookType::bid}},
      {4, {"ETH/USDT", OrderBookType::ask}},
      {5, {"DOGE/USDT", OrderBookType::bid}},
      {6, {"DOGE/USDT", OrderBookType::ask}},
      {7, {"ETH/BTC", OrderBookType::bid}},
      {8, {"ETH/BTC", OrderBookType::ask}},
      {9, {"DOGE/BTC", OrderBookType::bid}},
      {10, {"DOGE/BTC", OrderBookType::ask}}
   };

// Purpose:
   // Declare Variables for User Input:
   int input; // to store the user's input
   std::string chosenProduct; // the chosen product
   OrderBookType chosenOrderType; // the chosen order type

// Purpose:
   // Prompt and Read User Input:
   std::cout << "Please enter your choice: "; // Prompt the user
   std::cin >> input; // The input is read into the input variable.
   // Clears the input buffer to avoid any leftover input affecting subsequent reads.
   std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

// Purpose:
   // Find and Set the Chosen Product and Order Type using map.
   // Find method of the map locate the user's input and assignts to iterator it.
   auto it = productMap.find(input);
   if (it != productMap.end()) {
      // second refers to value (product & type) that was paird with key (integer 1-10)

     chosenProduct = it->second.first; // second.first refers to the first value of the value (product)
     chosenOrderType = it->second.second; // second.second refers to the second value of the value (order type)
  } else {
     std::cout << "Invalid choice. Please try again." << std::endl;
     return; // Early return if the choice is invalid
  }

// Purpose:
   // Get Orders for Candlestick Chart:
   // Assigns the parameters for orderBook.getOrdersForCandleStick method.
   std::vector<OrderBookEntry> candlestickEntries =
orderBook.getOrdersForCandleStick(chosenOrderType, chosenProduct);



// Purpose:
   // if OrderBookEntry's entries is empty, display message.
   if (candlestickEntries.empty()) {
       std::cout << "No entries found for the selected product and order type." << std::endl;
       return;
   }

// Purpose:
   // Prepares maps (like individual notebooks) containing timestamps, highest, lowest, open, and close prices and amount for each hour.
   std::map<std::string, double> hourlyHighestPrices; // map (notebook) to store all hourly highest price information.
   std::map<std::string, double> hourlyLowestPrices; // map (notebook) to store all hourly lowest price information.
   std::map<std::string, double> hourlyOpenPrices; // map (notebook) to store all hourly open price information.
   std::map<std::string, double> hourlyClosePrices; // map (notebook) to store all hourly close price information.
   std::map<std::string, double> hourlyAmounts; // map (notebook) to store all hourly amount (volume) information.

// Purpose:
   // Initialize the hourly lowest price with the maximum possible double value for each timestamp.
   // This is necessary because the default starting value is 0, and to ensure the lowest price is updated downwards correctly, the starting point needs to be set high.

  for (const auto& candlestickEntry : candlestickEntries) {
  // candlestickEntry is created from OrderBookEntry by filtering getOrdersForCandlestick method.
  // getHourLevelTimestamp method is called as a tool to aggregate candlestickEntries at hourly level.
     hourlyLowestPrices[candlestickEntry.getHourLevelTimestamp()] =
std::numeric_limits<double>::max();
  }

// Purpose
   // Data Processing
   // For loop iterates over each candlestickEntry which is vector consists of timestamp, price, order type, and amount.
   for (const auto& candlestickEntry : candlestickEntries) {

      // String hourTimestamp is created by getHourLevelTimestamp
      // As the hourTimestamp will be repeatedly used to calculate OHLC, avoid calling getHourLevelTimestamp method each time.
      std::string hourTimestamp = candlestickEntry.getHourLevelTimestamp();

     // Purpose:
     // Determine and store the highest price for each hour in a map (hourlyHighestPrices).
     // hourlyHighestPrices: map (associative array) with its key being timestamp.
     // Compares hourlyHighestPrices, current highest price given hour vs current candlestickEntrie's price.
     hourlyHighestPrices[hourTimestamp] =
std::max(hourlyHighestPrices[hourTimestamp], candlestickEntry.price);

     // Update the low for each hour. Same procedure as hourly Highest Prices.
     hourlyLowestPrices[hourTimestamp] =
std::min(hourlyLowestPrices[hourTimestamp], candlestickEntry.price);

     // The total amount for each hour is aggregated.
     hourlyAmounts[hourTimestamp] += candlestickEntry.amount;

     // Purpose: Set open price if it's the first entry for the hour
     // Checks whethere the is already an opening price set for the current hour.
     // .find() method looks for the key (hour timestamp) in the hourlyOpenPrices map.
     // If the key is not found, meaning this is the first entry for that hour, price is recorded in hourlyOpenPrices map.
     // This assumes that order entries are sorted by timestamp (OrderBook::getCandlestickOrders method use compareByTime)
     if (hourlyOpenPrices.find(hourTimestamp) == hourlyOpenPrices.end()) {
         hourlyOpenPrices[hourTimestamp] = candlestickEntry.price;
     }

     // Update the close price
     // As the latest input comes at last, the close price is updated when the last candlestickEntry for each hour is processed.
      hourlyClosePrices[hourTimestamp] = candlestickEntry.price;
   }

  // Purpose:
  // After creating map that contains highest price for each hour, decraring vectors out of it. Vector is for plotting.
  std::vector<std::string> timestamps;
  std::vector<double> highestPrices;
  std::vector<double> lowestPrices;
  std::vector<double> openPrices;
  std::vector<double> closePrices;

   // Purpose:
   // Assign 4 map values into respective 4 vectors.
   // The loop iterates through the hourlyHighestPrices map.
   // All these maps (OHLC) have the same keys (hourly timestamp), hence iterating over one map (hourlyHighestPrices) is enough to go through each hour.
   for (const auto& [hourTimestamp, _] : hourlyHighestPrices) {
      timestamps.push_back(hourTimestamp);
      highestPrices.push_back(hourlyHighestPrices[hourTimestamp]);
      lowestPrices.push_back(hourlyLowestPrices[hourTimestamp]);
      openPrices.push_back(hourlyOpenPrices[hourTimestamp]);
      closePrices.push_back(hourlyClosePrices[hourTimestamp]);
   }

   // Purpose: Display OHLC data
   // Considering key-value pairing of map which enables accessing and displaying data more efficient.
   // Vectors are sequential lists without key-value pairing.
      std::cout << "OHLC for Each Hour:" << std::endl;


     for (const auto& [hourTimestamp, _] : hourlyHighestPrices) {
       std::cout << "Hour: " << hourTimestamp
       // Some products (ex. DOGE/USDT) has very low decimal values (0.00241920 - 0.0025588) setting precision to 8 decimal point.
             << ", Open: " << std::fixed << std::setprecision(8) << hourlyOpenPrices[hourTimestamp] // Change precision to 4
             << ", High: " << std::setprecision(8) << hourlyHighestPrices[hourTimestamp]
             << ", Low: " << std::setprecision(8) << hourlyLowestPrices[hourTimestamp]
             << ", Close: " << std::setprecision(8) << hourlyClosePrices[hourTimestamp]
             << ", Amount: " << std::setprecision(1) << hourlyAmounts[hourTimestamp]
       << std::endl;
    }

  // Create an instance of TextBasedPlotter
  TextBasedPlotter plotter;



   // Draw the complete chart
   plotter.drawCompleteChart(highestPrices, lowestPrices, openPrices, closePrices, timestamps);

  // Prepare a vector with the amounts for each hour
  std::vector<double> amounts;
  for (const auto& [hourTimestamp, _] : hourlyHighestPrices) {
     amounts.push_back(hourlyAmounts[hourTimestamp]);
  }
  // Draw the volume chart
  plotter.drawVolumeChart(amounts, timestamps);
}
// End of my code.

void MerkelMain::enterAsk()
{
  std::cout << "Make an ask - enter the amount: product, price, amount, eg ETH/BTC, 200, 0.5" << std::endl;
  std::string input;
  std::getline(std::cin, input);
  std::vector<std::string> tokens = CSVReader::tokenise(input, ',');
  if (tokens.size() != 3)
  {
     std::cout << "MerkelMain::enterAsk Bad input! " << input << std::endl;
  }
  else{
     try{
        OrderBookEntry obe = CSVReader::stringsToOBE(
           tokens[1],
           tokens[2],
           currentTime,
           tokens[0],
           OrderBookType::ask
           );
        obe.username = "simuser";
        if (wallet.canFulfillOrder(obe)) //added wallet::canFulfillOrder
        {
           std::cout << "Wallet looks good. " << std::endl;
           orderBook.insertOrder(obe);
      }
      else {
        std::cout << "Wallet has insufficient funds. " << std::endl;
      }
    }catch (const std::exception& e)
    {
      std::cout << "MerkelMain::enterAsk Bad input " << std::endl;
    }
  }
  std::cout<< "You typed: " << input << std::endl;
}
void MerkelMain::enterBid()
{
  std::cout << "Make a bid - enter the amount: product, price, amount, eg ETH/ BTC, 200, 0.5" << std::endl;
  std::string input;
  std::getline(std::cin, input);
  std::vector<std::string> tokens = CSVReader::tokenise(input, ',');
  if (tokens.size() != 3)
  {
     std::cout << "MerkelMain::enterBid Bad input! " << input << std::endl;
  }
  else{
     try{
        OrderBookEntry obe = CSVReader::stringsToOBE(
           tokens[1],
           tokens[2],
           currentTime,
           tokens[0],
           OrderBookType::bid
           );
        obe.username = "simuser";
        if (wallet.canFulfillOrder(obe)) //added wallet::canFulfillOrder
        {
           std::cout << "Wallet looks good. " << std::endl;
           orderBook.insertOrder(obe);
        }
        else {
           std::cout << "Wallet has insufficient funds. " << std::endl;
        }
     }catch (const std::exception& e)
     {
        std::cout << "MerkelMain::enterBid Bad input " << std::endl;
     }
  }
  std::cout<< "You typed: " << input << std::endl;
}
void MerkelMain::printWallet()
{
  std::cout << wallet.toString() << std::endl;
}
void MerkelMain::showSalesData()
{
  std::cout << wallet.toString() << std::endl;
}

void MerkelMain::gotoNextTimeframe()
{
   std::cout << "Going to next time frame. " << std::endl;
   std::vector<OrderBookEntry> sales = orderBook.matchAsksToBids("ETH/ BTC", currentTime);
   std::cout << "Sales: " << sales.size() << std::endl;
   for (OrderBookEntry& sale : sales)
      {
         std::cout << "Sale price: " << sale.price << " amount " << sale.amount << std::endl;
         if (sale.username == "simuser")
         {
            // update the wallet
            wallet.processSale(sale);
         }
      }
   currentTime = orderBook.getNextTime(currentTime);
}
int MerkelMain::getUserOption()
{
   int userOption = 0;
   std::string line;
   std::cout << "Type in 1-7" << std::endl;
   std::getline(std::cin, line);
   try{
      userOption = std::stoi(line);
   }catch(const std::exception& e)
   {
      //
   }
   std::cout<< "You chose: " <<userOption << std::endl;
   return userOption;
}
void MerkelMain::processUserOption(int userOption)
{
   if (userOption == 0) // bad input
   {
      std::cout << "Invalid choice. Choose 1-7" << std::endl;
    }
    else if (userOption == 1)
    {
      printHelp();
    }
    else if (userOption == 2)
    {
      printMarketStats();
    }
    else if (userOption == 3)
    {
      enterAsk();
    }
    else if (userOption == 4)
    {
      enterBid();
    }
    else if (userOption == 5)
    {
      printWallet();
    }
    else if (userOption == 6)
    {
      gotoNextTimeframe();
    }
    else if (userOption == 7) // Updated to drawCandlestick
    {
      drawCandlestick();
    }
}

