import datetime as dt
from collections import defaultdict
import heapq

class WeatherStation:
    def __init__(self, station_id):
        self.station_id = station_id
        self.temperature_records = []

    def record_temperature(self, temperature):
        self.temperature_records.append((temperature, dt.datetime.now()))

class WeatherForecastSystem:
    def __init__(self):
        self.stations = defaultdict(WeatherStation)

    def add_station(self, station_id):
        self.stations[station_id] = WeatherStation(station_id)

    def record_temperature(self, station_id, temperature):
        if station_id in self.stations:
            self.stations[station_id].record_temperature(temperature)
        else:
            print("Invalid station ID")

    def get_forecast(self, station_id):
        if station_id in self.stations:
            records = self.stations[station_id].temperature_records
            return sum(x[0] for x in records) / len(records)
        else:
            print("Invalid station ID")
            return None

    def get_top_stations_by_average(self, n=5):
        top_stations = []
        for station, records in self.stations.items():
            average_temperature = sum(x[0] for x in records) / len(records)
            heapq.heappush(top_stations, (-average_temperature, station))
        return [(station_id, -avg_temp) for avg_temp, station_id in heapq.nsmallest(n, top_stations)]

if __name__ == '__main__':
    forecast_system = WeatherForecastSystem()
    forecast_system.add_station("Station1")
    forecast_system.record_temperature("Station1", 25)
    forecast_system.record_temperature("Station2", 20)
    forecast_system.record_temperature("Station1", 30)
    print(forecast_system.get_forecast("Station1"))
    print(forecast_system.get_top_stations_by_average())