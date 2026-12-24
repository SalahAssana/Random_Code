import random
import statistics

class WeatherStation:
    def __init__(self):
        self.temperature_data = []
        self.humidity_data = []

    def simulate_weather(self, num_days):
        for _ in range(num_days):
            temperature = round(random.uniform(10, 30), 2)
            humidity = round(random.uniform(40, 90), 2)
            self.temperature_data.append(temperature)
            self.humidity_data.append(humidity)

    def calculate_averages(self):
        avg_temp = statistics.mean(self.temperature_data)
        avg_humidity = statistics.mean(self.humidity_data)
        return avg_temp, avg_humidity

    def calculate_trends(self):
        temp_diff = [self.temperature_data[i] - self.temperature_data[i-1] for i in range(1, len(self.temperature_data))]
        humidity_diff = [self.humidity_data[i] - self.humidity_data[i-1] for i in range(1, len(self.humidity_data))]
        return temp_diff, humidity_diff

    def print_results(self):
        avg_temp, avg_humidity = self.calculate_averages()
        print(f"Average Temperature: {avg_temp}°C")
        print(f"Average Humidity: {avg_humidity}%")

        temp_diff, humidity_diff = self.calculate_trends()
        if len(temp_diff) > 0:
            temp_trend = f"{sum(temp_diff) / len(temp_diff)}°C/day"
        else:
            temp_trend = "No trend detected"

        if len(humidity_diff) > 0:
            humid_trend = f"{sum(humidity_diff) / len(humidity_diff)}% day"
        else:
            humid_trend = "No trend detected"

        print(f"Temperature Trend: {temp_trend}")
        print(f"Humidity Trend: {humid_trend}")

if __name__ == '__main__':
    weather_station = WeatherStation()
    weather_station.simulate_weather(30)
    weather_station.print_results()