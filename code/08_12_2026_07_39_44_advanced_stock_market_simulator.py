# Stock Market Simulator
import datetime as dt
from collections import defaultdict
class Stock:
    def __init__(self, symbol):
        self.symbol = symbol
        self.trades = []

class Trade:
    def __init__(self, time, amount, price):
        self.time = time
        self.amount = amount
        self.price = price

class MarketSimulator:
    def __init__(self):
        self.stocks = {}
        self.trade_history = defaultdict(list)

    def add_stock(self, symbol):
        self.stocks[symbol] = Stock(symbol)

    def place_order(self, symbol, time, amount, type):
        if symbol not in self.stocks:
            raise ValueError("Stock does not exist")

        stock = self.stocks[symbol]
        trade = Trade(time, amount, 0)  # price is unknown yet

        if type == "buy":
            stock.trades.append(trade)
        elif type == "sell":
            stock.trades.append(trade)
        else:
            raise ValueError("Invalid order type")

    def update_price(self, symbol, time, price):
        if symbol not in self.stocks:
            raise ValueError("Stock does not exist")

        stock = self.stocks[symbol]
        for trade in stock.trades:
            if trade.price == 0:
                trade.price = price
                break

    def get_trade_history(self, symbol):
        return self.trade_history.get(symbol, [])

if __name__ == '__main__':
    simulator = MarketSimulator()
    simulator.add_stock("AAPL")
    simulator.place_order("AAPL", dt.datetime(2022, 1, 1), 100, "buy")
    simulator.place_order("AAPL", dt.datetime(2022, 1, 2), 50, "sell")
    simulator.update_price("AAPL", dt.datetime(2022, 1, 3), 150)
    print(simulator.get_trade_history("AAPL"))