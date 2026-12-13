import numpy as np
from scipy.optimize import minimize
import pandas as pd

class OptimalTradingAlgorithm:
    def __init__(self, data):
        self.data = data

    def calculate_returns(self):
        returns = []
        for i in range(1, len(self.data)):
            return_ = (np.log(self.data.iloc[i]['Close']) - np.log(self.data.iloc[i-1]['Close'])) / 252
            returns.append(return_)
        return pd.Series(returns)

    def calculate_covariance_matrix(self):
        returns = self.calculate_returns()
        covariance_matrix = returns.cov() * 252
        return covariance_matrix

    def optimize_portfolio(self, risk_free_rate=0.02, target_return=0.1):
        n_assets = len(self.data.columns)
        weights_init = np.array([1.0 / n_assets] * n_assets)

        def neg_sharpe_ratio(weights):
            portfolio_return = np.sum((self.calculate_returns().mean() * weights))
            portfolio_volatility = np.sqrt(np.dot(weights.T, np.dot(self.calculate_covariance_matrix(), weights)))
            return -(portfolio_return - risk_free_rate) / portfolio_volatility

        cons = ({'type': 'eq', 'fun': lambda x: np.sum(x) - 1.0})
        bnds = tuple((0.0, 1.0) for _ in range(n_assets))

        result = minimize(neg_sharpe_ratio, weights_init, method='SLSQP', bounds=bnds, constraints=cons)

        return result.x

    def generate_trading_signals(self):
        optimized_weights = self.optimize_portfolio()
        trading_signals = []
        for i in range(1, len(self.data)):
            portfolio_value = 0
            for j, asset in enumerate(self.data.columns):
                portfolio_value += self.data.iloc[i][asset] * optimized_weights[j]
            if portfolio_value > self.data.iloc[i-1]['Close']:
                trading_signal = 1.0
            elif portfolio_value < self.data.iloc[i-1]['Close']:
                trading_signal = -1.0
            else:
                trading_signal = 0.0
            trading_signals.append(trading_signal)
        return pd.Series(trading_signals)

    def backtest(self):
        trading_signals = self.generate_trading_signals()
        initial_balance = 10000
        balance = initial_balance
        portfolio_value = 0
        for i, signal in enumerate(trading_signals):
            if signal == 1:
                portfolio_value += self.data.iloc[i]['Close']
            elif signal == -1:
                portfolio_value -= self.data.iloc[i]['Close']
            else:
                portfolio_value = self.data.iloc[i]['Close']
            balance += portfolio_value
        return balance

if __name__ == '__main__':
    data = pd.read_csv('stock_data.csv')
    algorithm = OptimalTradingAlgorithm(data)
    print(algorithm.backtest())