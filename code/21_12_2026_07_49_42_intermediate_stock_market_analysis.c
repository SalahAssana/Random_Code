#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to represent a stock
typedef struct {
    char symbol[10];
    float openingPrice;
    float closingPrice;
    int volume;
} Stock;

// Function to calculate the daily return of a stock
float dailyReturn(Stock stock) {
    if (stock.closingPrice == 0) {
        printf("Error: Closing price cannot be zero.\n");
        exit(EXIT_FAILURE);
    }
    return (stock.closingPrice - stock.openingPrice) / stock.openingPrice;
}

// Function to calculate the average daily return of a portfolio
float averageDailyReturn(Stock* stocks, int numStocks) {
    float totalReturn = 0.0;
    for (int i = 0; i < numStocks; i++) {
        totalReturn += dailyReturn(stocks[i]);
    }
    return totalReturn / numStocks;
}

// Function to calculate the standard deviation of a portfolio
float stdDev(Stock* stocks, int numStocks) {
    float mean = averageDailyReturn(stocks, numStocks);
    float sum = 0.0;
    for (int i = 0; i < numStocks; i++) {
        sum += pow(dailyReturn(stocks[i]) - mean, 2);
    }
    return sqrt(sum / numStocks);
}

// Function to predict the future price of a stock based on its historical data
float predictFuturePrice(Stock stock) {
    // Simple moving average (SMA) prediction model
    float sma = (stock.openingPrice + stock.closingPrice) / 2.0;
    return sma * 1.05; // Assuming a 5% growth rate
}

// Main function to test the code
int main() {
    Stock stocks[] = {
        {"AAPL", 150.0, 160.0, 100000},
        {"GOOG", 2000.0, 2100.0, 50000},
        {"AMZN", 2500.0, 2600.0, 30000}
    };
    int numStocks = sizeof(stocks) / sizeof(Stock);

    float avgReturn = averageDailyReturn(stocks, numStocks);
    printf("Average daily return: %.2f%%\n", avgReturn * 100);

    float stdDeviation = stdDev(stocks, numStocks);
    printf("Standard deviation: %.2f\n", stdDeviation);

    Stock predictedStock;
    strcpy(predictedStock.symbol, "AAPL");
    predictedStock.openingPrice = predictFuturePrice(stocks[0]);
    predictedStock.closingPrice = predictFuturePrice(stocks[0]);
    predictedStock.volume = 50000;

    printf("Predicted future price of %s: %.2f\n", predictedStock.symbol, predictedStock.closingPrice);

    return 0;
}