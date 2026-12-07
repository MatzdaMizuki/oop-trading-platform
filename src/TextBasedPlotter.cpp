// MY CODE (CM2005 midterm, Task 2): text-based candlestick and volume plotter.
// Written from scratch by me; not part of the course material.

#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <algorithm>
#include <map>
#include <iomanip> // for std::setprecision and std::setw
#include <sstream>
#include "TextBasedPlotter.h"

void TextBasedPlotter::initializeUniquePrices(const std::vector<double>& highestPrices,
                                              const std::vector<double>& lowestPrices,
                                              const std::vector<double>& openPrices,
                                              const std::vector<double>& closePrices) {
    // Purpose:
    //All the prices from highest, lowest, open, and close are inserted into the set 'uniquePrices.'
    // This is to plot all price information from different vectors (OHLC) in one vertical axis in relative manner.
    // insert is a method in set to add elements, begin/end are pointers for iteration.
    uniquePrices.clear();
    uniquePrices.insert(highestPrices.begin(), highestPrices.end());
    uniquePrices.insert(lowestPrices.begin(), lowestPrices.end());
    uniquePrices.insert(openPrices.begin(), openPrices.end());
    uniquePrices.insert(closePrices.begin(), closePrices.end());
}


// Inputs:
// Vectors of double representing highest, lowest, open and close prices over a series of time points.
// A vector of strings (grid) representing the textual representation of the plot (grid)
// The width of the plot and width of the vertical axis
void TextBasedPlotter::plotCandlesticks(
    const std::vector<double>& highestPrices,
    const std::vector<double>& lowestPrices,
    const std::vector<double>& openPrices,
    const std::vector<double>& closePrices,
    std::vector<std::string>& grid) {
    
    
    // Vector created from the set uniquePrices keeps ascending order.
    std::vector<double> priceList(uniquePrices.begin(), uniquePrices.end());
    // Purpose: Reverse the vector for plotting.
    // Set automatically sort data in asending manner (lowest to highest) while plotting starts from top (highest to lowest
    std::reverse(priceList.begin(), priceList.end());

            // Iterates over the size of the highestPrices, which represents the number of time points.
            for (size_t i = 0; i < highestPrices.size(); ++i) {
                
                //Purpose: calculates x-axis position
                    // Scaling the index of time point to the plot width and adding the width of the vertical axis.
                    // static_cast<double>(i) converts the loop index i from integer to double to preform floating-piont division.
                    // highestPrices.size gives number of interval
                    // width-1 is necessary so that last (right most element) because indexing starts from 0.
                int xPos = static_cast<int>((static_cast<double>(i) / highestPrices.size()) * (width - 1)) + verticalAxisWidth;

                // Purpose: find the y-axis position for each OHLC in the priceList.
                // auto: complilter to automatically decue the type of the variable
                // find: standard library function to find. In this case it searches for highestPrices[i]
                // highIt: iterator that find will return.
                auto highIt = std::find(priceList.begin(), priceList.end(), highestPrices[i]);
                auto lowIt = std::find(priceList.begin(), priceList.end(), lowestPrices[i]);
                auto openIt = std::find(priceList.begin(), priceList.end(), openPrices[i]);
                auto closeIt = std::find(priceList.begin(), priceList.end(), closePrices[i]);

                // Plot each price point
                // grid is 2D vector with x-pos and y-pos as parameters.
                // Note: priceList.end() indicates that find could not find the value looking for.
                // The code does not calculate the relative distance of each price level individually.
                // It aggregates all prices (OHLC from all timestamps) into the priceList, which is a consolidated list of unique prices.
                // The position of each OHLC value on the grid is determined using std::distance. This function calculates how many different price points (from across all timestamps) exist between the beginning of the priceList and the current price element.
                if (highIt != priceList.end()) {
                    grid[std::distance(priceList.begin(), highIt)][xPos] = '^';  // Representing high price
                }
                if (lowIt != priceList.end()) {
                    grid[std::distance(priceList.begin(), lowIt)][xPos] = 'v';  // Representing low price
                }
                if (openIt != priceList.end()) {
                    grid[std::distance(priceList.begin(), openIt)][xPos] = 'O';  // Representing open price
                }
                if (closeIt != priceList.end()) {
                    grid[std::distance(priceList.begin(), closeIt)][xPos] = 'C';  // Representing close price
                }
            }
    }
void TextBasedPlotter::drawVerticalAxis(
    const std::vector<double>& highestPrices,
    const std::vector<double>& lowestPrices,
    const std::vector<double>& openPrices,
    const std::vector<double>& closePrices,
    std::vector<std::string>& grid) {
    
    // Purpose of for loop: Add the vertical axis labels (unique prices) to the grid.
    // i: to access the corresponding row of the grid, starting from the top row and moving downwards.
    int i = 0;
  
    // it: access the next lower value in the set of unique prices (moving from higher to lower).
        // reverse iteration for the unitPrice set (by default ascending order but plotting needs desceing)
        // rbegin() points to the last (highest) element in the set
        // rend() is a special iterator that points just past the first (lowest) element in the set.
    for (auto it = uniquePrices.rbegin(); it != uniquePrices.rend() && i < grid.size(); ++it, ++i) {
        
        //ostringstream object (stream)is for its flexibility to set decimal and convert to different data type (string).
        std::ostringstream stream;
        // Some products (ex. DOGE/USDT) has very low decimal values (0.00241920 - 0.0025588) setting precision to 8
        // *it: dereferences the iterator to get the current price value form uniquePrices then inserted into the stream (converts the value to a string with 8 decimal places.
        stream << std::fixed << std::setprecision(8) << *it;
        //Purpose: update grid
            // stream.str() converts the contents of the stream to a string (the formatted price value).
            // to align labels, create space '' for the length of verticalAxisWidth - string length.
            // Concate nate the price, space and '| ' which draws vertical axis
        grid[i] = stream.str() + std::string(verticalAxisWidth - stream.str().length(), ' ') + "|" + grid[i];
    }
}
void TextBasedPlotter::drawBottomLineWithTimestamps(
    const std::vector<std::string>& timestamps,
    std::vector<std::string>& grid
    ) {
    
    const int canvasWidth = width + verticalAxisWidth;
    size_t bottomTextYPos = grid.size() - timestampHeight;

    // Purpose: Create the bottom line
    // Creates a string consisting of spaces (' ') repeated verticalAxisWidth times, concatenate with '-' repeated canvasWidth times.
    std::string bottomLine = std::string(verticalAxisWidth, ' ') + std::string(canvasWidth, '-');
    //places the bottomLine string into the grid at the bottomTextYpos.
    grid[bottomTextYPos] = bottomLine;

    // Place timestamps
    for (size_t i = 0; i < timestamps.size(); ++i) {
        // Extract the hour part and append 'h'
        std::string hourLabel = timestamps[i].substr(11, 2) + "h";

        // Calculate x-axis position similar to OHLC data plotting, with adjusted spacing
        // Note that verticalAxisWidth is doubled to have space from vertical axis and time label matches to OHLC data.
        int xPos = static_cast<int>((static_cast<double>(i) / timestamps.size()) * (width - 1)) + verticalAxisWidth*2;

        // Place the timestamp label on the grid. This is inner loop which checks each hourlabel (ex 14h) character by character.
        // so j=0 is '1', j=1 is '4' j=2 is 'h'. Outerloop owns looping from i= 11h to 14h.
            // size_t type ensures that j is an unsigned integer, suitable for indexing and length operations.
            // hourLabel.length() calcluates the character length of hourLabel (ex 13h = 3).
        for (size_t j = 0; j < hourLabel.length(); ++j) {
            // Check label position boundry:
                //xPos + j >= Vertical axis: ensures that the character position is not overlapping the vertical axis.
                //xPox + j < canvasWidth: ensures that the character position does not exceed the total width of the canvas
            if (xPos + j >= verticalAxisWidth && xPos + j < canvasWidth) {
                // places the current character from hourLabel onto the grid.
                // grid is 2D (1) bottomTextYpos (2) xPos + j
                grid[bottomTextYPos][xPos + j] = hourLabel[j];
            }
        }
    }
}
void TextBasedPlotter::drawCompleteChart(
    const std::vector<double>& highestPrices,
    const std::vector<double>& lowestPrices,
    const std::vector<double>& openPrices,
    const std::vector<double>& closePrices,
    const std::vector<std::string>& timestamps) {
    
    if (highestPrices.size() != lowestPrices.size() ||
        highestPrices.size() != openPrices.size() ||
        highestPrices.size() != closePrices.size()) {
        std::cerr << "Error: Price vectors have different lengths." << std::endl;
        return;
    }
    
    // Initialize uniquePrices
    initializeUniquePrices(highestPrices, lowestPrices, openPrices, closePrices);

    // Calculate the grid height based on the number of unique prices
    std::size_t gridHeight = uniquePrices.size() + timestampHeight;

    // Create the grid
    std::vector<std::string> grid(gridHeight, std::string(width + verticalAxisWidth, ' '));

    // Plot candlesticks on the grid
    plotCandlesticks(highestPrices, lowestPrices, openPrices, closePrices, grid);

    // Draw the bottom line with timestamps
    drawBottomLineWithTimestamps(timestamps, grid);

    // Draw the vertical axis labels
    drawVerticalAxis(highestPrices, lowestPrices, openPrices, closePrices,grid);

    // Print the complete grid to the console
    for (const auto& line : grid) {
        std::cout << line << std::endl;
    }
}
// Task 3: Draw Volume Graph
void TextBasedPlotter::initializeUniqueAmounts(const std::vector<double>& amounts) {
    // Clear any existing data in the uniqueAmounts set
    uniqueAmounts.clear();

    // Insert all amounts into the set to automatically handle uniqueness and sorting
    uniqueAmounts.insert(amounts.begin(), amounts.end());
}
void TextBasedPlotter::plotAmountGraph(
    const std::vector<double>& amounts,
    std::vector<std::string>& grid) {

    // Convert the set to a vector and reverse it for plotting
    std::vector<double> amountList(uniqueAmounts.begin(), uniqueAmounts.end());
    std::reverse(amountList.begin(), amountList.end());

    for (size_t i = 0; i < amounts.size(); ++i) {
        int xPos = static_cast<int>((static_cast<double>(i) / amounts.size()) * (width - 1)) + verticalAxisWidth;

        // Find the position of the amount in the amountList
        auto amountIt = std::find(amountList.begin(), amountList.end(), amounts[i]);

        // Plot the amount point
        if (amountIt != amountList.end()) {
            int yPos = std::distance(amountList.begin(), amountIt);
            grid[yPos][xPos] = '*';  // Representing the amount
        }
    }
}

void TextBasedPlotter::drawVolumeVerticalAxis(
    const std::vector<double>& amounts,
    std::vector<std::string>& grid) {

    // Ensure uniqueAmounts is already initialized before this method is called

    // Convert the set to a vector and reverse it for labeling
    std::vector<double> amountList(uniqueAmounts.begin(), uniqueAmounts.end());
    std::reverse(amountList.begin(), amountList.end());

    // Labeling the vertical axis with actual amount values
    for (size_t i = 0; i < amountList.size(); ++i) {
        std::ostringstream stream;
        stream << std::fixed << std::setprecision(1) << amountList[i]; // Set precision for amount
        std::string label = stream.str();

        // Adjust label placement
        if (i < grid.size()) {
            grid[i] = label + std::string(verticalAxisWidth - label.length(), ' ') + "|" + grid[i];
        }
    }
}


void TextBasedPlotter::drawVolumeChart(
    const std::vector<double>& amounts,
    const std::vector<std::string>& timestamps) {
    if (amounts.empty()) {
        std::cerr << "Error: Amounts vector is empty." << std::endl;
        return;
    }
    // Initialize unique amounts for the volume chart
        initializeUniqueAmounts(amounts);
    
    // Calculate the maximum amount for scaling (if needed for your plotting logic)
    double maxAmount = *std::max_element(amounts.begin(), amounts.end());

    // Determine the grid height
    int gridHeight = static_cast<int>(amounts.size()) + timestampHeight;

    // Create the grid for the volume chart
    std::vector<std::string> grid(gridHeight, std::string(width + verticalAxisWidth, ' '));

    // Plot the amount graph
    plotAmountGraph(amounts, grid);

    // Draw the vertical axis for the volume chart
    drawVolumeVerticalAxis(amounts, grid);

    // Draw the bottom line with timestamps (reusing the existing method)
    drawBottomLineWithTimestamps(timestamps, grid);

    // Print the volume chart to the console
    for (const auto& line : grid) {
        std::cout << line << std::endl;
    }
}
