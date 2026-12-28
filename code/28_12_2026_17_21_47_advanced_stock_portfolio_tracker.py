import pandas as pd
from datetime import datetime
from collections import defaultdict

class Stock:
    def __init__(self, ticker, quantity):
        self.ticker = ticker
        self.quantity = quantity
        self.prices = []

class Portfolio:
    def __init__(self):
        self.stocks = {}

    def add_stock(self, stock):
        self.stocks[stock.ticker] = stock

    def remove_stock(self, ticker):
        if ticker in self.stocks:
            del self.stocks[ticker]

    def get_portfolio_value(self):
        value = 0
        for stock in self.stocks.values():
            value += stock.quantity * (self.get_latest_price(stock.ticker) or 0)
        return value

    def get_latest_price(self, ticker):
        if ticker in self.stocks:
            return max([price for price in self.stocks[ticker].prices])

class StockPriceTracker:
    def __init__(self):
        self.prices = defaultdict(list)

    def add_price(self, ticker, date, price):
        self.prices[ticker].append((date, price))

    def get_latest_price(self, ticker):
        if ticker in self.prices:
            return max([price for date, price in self.prices[ticker]])

def main():
    tracker = StockPriceTracker()
    portfolio = Portfolio()

    # Add some sample data
    tracker.add_price('AAPL', datetime(2022, 1, 1), 150.0)
    tracker.add_price('AAPL', datetime(2022, 1, 15), 155.0)
    tracker.add_price('GOOG', datetime(2022, 1, 1), 2500.0)
    tracker.add_price('GOOG', datetime(2022, 1, 15), 2600.0)

    stock_aapl = Stock('AAPL', 100)
    stock_goog = Stock('GOOG', 10)
    portfolio.add_stock(stock_aapl)
    portfolio.add_stock(stock_goog)

    print(f"Initial Portfolio Value: {portfolio.get_portfolio_value()}")

    # Simulate some time passing and prices changing
    for _ in range(5):
        for ticker, stock in portfolio.stocks.items():
            new_price = tracker.get_latest_price(ticker) + (tracker.get_latest_price(ticker) * 0.01)
            tracker.add_price(ticker, datetime.now(), new_price)

    print(f"Portfolio Value after {5} days: {portfolio.get_portfolio_value()}")

if __name__ == '__main__':
    main()