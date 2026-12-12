import pandas as pd
from sklearn.ensemble import RandomForestRegressor
from sklearn.model_selection import train_test_split
from sklearn.metrics import mean_squared_error
from scipy.spatial import KDTree
from datetime import datetime, timedelta
import numpy as np

class WeatherForecastingSystem:
    def __init__(self):
        self.weather_data = None
        self.model = None

    def load_weather_data(self, file_path):
        # Load weather data from CSV file
        self.weather_data = pd.read_csv(file_path)

    def split_data(self):
        # Split weather data into training and testing sets
        X = self.weather_data.drop('temperature', axis=1)
        y = self.weather_data['temperature']
        X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.2, random_state=42)
        return X_train, X_test, y_train, y_test

    def train_model(self):
        # Train Random Forest Regressor model on training data
        X_train, _, y_train, _ = self.split_data()
        self.model = RandomForestRegressor(n_estimators=100, random_state=42)
        self.model.fit(X_train, y_train)

    def predict_temperature(self, location, date):
        # Use trained model to predict temperature for given location and date
        X_test = pd.DataFrame({'location': [location], 'date': [date]})
        predicted_temperature = self.model.predict(X_test)[0]
        return predicted_temperature

    def get_nearest_stations(self, location):
        # Find the nearest weather stations using K-D Tree
        kdtree = KDTree(self.weather_data[['latitude', 'longitude']])
        dist, ind = kdtree.query([location['latitude'], location['longitude']], k=5)
        return self.weather_data.iloc[ind]['station_id'].values

    def get_weather_forecast(self, location):
        # Get weather forecast for the given location
        nearest_stations = self.get_nearest_stations(location)
        temperatures = []
        for station in nearest_stations:
            date = datetime.now() + timedelta(days=1)
            temperature = self.predict_temperature(station, date)
            temperatures.append(temperature)
        return np.mean(temperatures)

if __name__ == '__main__':
    system = WeatherForecastingSystem()
    system.load_weather_data('weather_data.csv')
    system.train_model()
    location = {'latitude': 37.7749, 'longitude': -122.4194}
    forecast = system.get_weather_forecast(location)
    print(f"Predicted temperature for {location['latitude']}, {location['longitude']} is {forecast:.2f} degrees Celsius")