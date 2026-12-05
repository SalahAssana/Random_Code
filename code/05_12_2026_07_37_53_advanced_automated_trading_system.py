import pandas as pd
from sklearn.preprocessing import MinMaxScaler
from keras.models import Sequential
from keras.layers import LSTM, Dense, Dropout
from tensorflow.keras.utils import to_categorical
from sklearn.model_selection import train_test_split
from sklearn.metrics import accuracy_score, classification_report
from sklearn.ensemble import RandomForestClassifier

class TradingSystem:
    def __init__(self):
        self.data = None
        self.scaler = MinMaxScaler()
        self.model = None

    def load_data(self):
        self.data = pd.read_csv('stock_prices.csv')

    def preprocess_data(self):
        self.data[['Open', 'High', 'Low', 'Close']] = self.scaler.fit_transform(self.data[['Open', 'High', 'Low', 'Close']])

    def create_lstm_model(self):
        model = Sequential()
        model.add(LSTM(units=50, return_sequences=True, input_shape=(self.data.shape[1], 1)))
        model.add(Dropout(0.2))
        model.add(Dense(100, activation='relu'))
        model.add(Dropout(0.2))
        model.add(Dense(self.data.shape[1], activation='sigmoid'))
        self.model = model

    def train_lstm_model(self):
        x_train, x_test, y_train, y_test = train_test_split(self.data.drop('Label', axis=1), self.data['Label'], test_size=0.2)
        self.model.compile(loss='binary_crossentropy', optimizer='adam')
        self.model.fit(x_train, y_train, epochs=10, batch_size=32)

    def evaluate_lstm_model(self):
        loss, accuracy = self.model.evaluate(x_test, y_test)
        print(f'LSTM Model Accuracy: {accuracy:.3f}')
        print(classification_report(y_test, self.model.predict(x_test) > 0.5))

    def create_random_forest_model(self):
        model = RandomForestClassifier(n_estimators=100, random_state=42)
        return model

    def train_random_forest_model(self):
        x_train, x_test, y_train, y_test = train_test_split(self.data.drop('Label', axis=1), self.data['Label'], test_size=0.2)
        model = self.create_random_forest_model()
        model.fit(x_train, y_train)

    def evaluate_random_forest_model(self):
        accuracy = accuracy_score(y_test, model.predict(x_test))
        print(f'Random Forest Model Accuracy: {accuracy:.3f}')
        print(classification_report(y_test, model.predict(x_test)))

if __name__ == '__main__':
    system = TradingSystem()
    system.load_data()
    system.preprocess_data()
    system.create_lstm_model()
    system.train_lstm_model()
    system.evaluate_lstm_model()
    system.create_random_forest_model()
    system.train_random_forest_model()
    system.evaluate_random_forest_model()