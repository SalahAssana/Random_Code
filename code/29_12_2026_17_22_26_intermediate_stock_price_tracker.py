import csv
import datetime
from collections import defaultdict

class Stock:
    def __init__(self, symbol):
        self.symbol = symbol
        self.prices = []

    def add_price(self, date, price):
        self.prices.append((date, float(price)))

    def get_max_price(self):
        return max([price for _, price in self.prices])

    def get_min_price(self):
        return min([price for _, price in self.prices])

def read_stock_data(filename):
    stocks = defaultdict(Stock)
    with open(filename, 'r') as file:
        reader = csv.reader(file)
        next(reader)  # Skip header
        for row in reader:
            symbol, date, price = row
            stock = stocks[symbol]
            stock.add_price(date, price)
    return dict(stocks)

def analyze_stock_data(data):
    for symbol, stock in data.items():
        print(f"Stock: {symbol}")
        print(f"Max Price: {stock.get_max_price()}")
        print(f"Min Price: {stock.get_min_price()}")
        print()

if __name__ == '__main__':
    filename = 'stock_prices.csv'
    data = read_stock_data(filename)
    analyze_stock_data(data)