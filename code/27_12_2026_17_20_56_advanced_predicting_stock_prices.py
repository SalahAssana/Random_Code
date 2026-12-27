import numpy as np
from keras.models import Sequential
from keras.layers import Dense
from keras.optimizers import Adam
from sklearn.preprocessing import MinMaxScaler

class StockPricePredictor:
    def __init__(self):
        self.model = None
        self.scaler = MinMaxScaler()

    def load_data(self, file_path):
        data = np.loadtxt(file_path)
        X = data[:, :-1]
        y = data[:, -1:]
        return X, y

    def preprocess_data(self, X, y):
        X_scaled = self.scaler.fit_transform(X)
        y_scaled = self.scaler.transform(y)
        return X_scaled, y_scaled

    def build_model(self):
        if self.model is None:
            self.model = Sequential()
            self.model.add(Dense(128, input_dim=10, activation='relu'))
            self.model.add(Dense(64, activation='relu'))
            self.model.add(Dense(1))
            self.model.compile(loss='mean_squared_error', optimizer=Adam())

    def train_model(self, X_train, y_train):
        self.build_model()
        self.model.fit(X_train, y_train, epochs=1000, verbose=2)

    def make_prediction(self, X_test):
        return self.model.predict(X_test)

if __name__ == '__main__':
    predictor = StockPricePredictor()
    X_train, y_train = predictor.load_data('stock_prices_train.txt')
    X_test, y_test = predictor.load_data('stock_prices_test.txt')
    X_train_scaled, y_train_scaled = predictor.preprocess_data(X_train, y_train)
    X_test_scaled = predictor.scaler.transform(X_test)
    predictor.train_model(X_train_scaled, y_train_scaled)
    predictions = predictor.make_prediction(X_test_scaled)