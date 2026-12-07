// MY CODE (CM2005 midterm, Task 2): text-based candlestick and volume plotter.
// Written from scratch by me; not part of the course material.
#ifndef TEXTBASEDPLOTTER_H
#define TEXTBASEDPLOTTER_H

#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <algorithm>
#include <map>
#include <iomanip> // for std::setprecision and std::setw
#include <sstream>

class TextBasedPlotter {
private:
  std::set<double> uniquePrices;
  int width; // Width of the plot area
  int verticalAxisWidth; // Width for the vertical axis labels
  int timestampHeight; // Height for the timestamps
  std::set<double> uniqueAmounts;

public:
   TextBasedPlotter(int width = 100, int verticalAxisWidth = 20, int timestampHeight = 1)
   : width(width), verticalAxisWidth(verticalAxisWidth), timestampHeight(timestampHeight) {}

  void initializeUniquePrices(const std::vector<double>& highestPrices,
                    const std::vector<double>& lowestPrices,
                    const std::vector<double>& openPrices,
                    const std::vector<double>& closePrices);

  void plotCandlesticks(const std::vector<double>& highestPrices,
              const std::vector<double>& lowestPrices,
              const std::vector<double>& openPrices,
              const std::vector<double>& closePrices,
              std::vector<std::string>& grid);

  void drawVerticalAxis(const std::vector<double>& highestPrices,
              const std::vector<double>& lowestPrices,
              const std::vector<double>& openPrices,
              const std::vector<double>& closePrices,
              std::vector<std::string>& grid);

   void drawBottomLineWithTimestamps(const std::vector<std::string>& timestamps,
                     std::vector<std::string>& grid);
     void drawCompleteChart(const std::vector<double>& highestPrices,
                 const std::vector<double>& lowestPrices,
                 const std::vector<double>& openPrices,
                 const std::vector<double>& closePrices,
                 const std::vector<std::string>& timestamps);

     void initializeUniqueAmounts(const std::vector<double>& amounts);

     void plotAmountGraph(const std::vector<double>& amounts,
                    std::vector<std::string>& grid);

     void drawVolumeVerticalAxis(const std::vector<double>& amounts,
                       std::vector<std::string>& grid);

     void drawVolumeChart(const std::vector<double>& amounts,
                   const std::vector<std::string>& timestamps);
};

#endif // TEXTBASEDPLOTTER_H

