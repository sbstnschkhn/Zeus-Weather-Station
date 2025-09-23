#include "forecast_test.hpp"
#include <iostream>
#include <cassert>

void test_forecast_day_creation() {
    std::cout << "Testing ForecastDay creation..." << std::endl;
    
    forecast::ForecastDay day;
    day.date = "2025-09-23";
    day.tempMin = 15.2f;
    day.tempMax = 22.5f;
    day.weatherCode = 1; // Mainly sunny
    day.sunrise = "07:12:00";
    day.sundown = "19:24:00";
    
    assert(day.date == "2025-09-23");
    assert(day.tempMin == 15.2f);
    assert(day.tempMax == 22.5f);
    assert(day.weatherCode == 1);
    assert(day.sunrise == "07:12:00");
    assert(day.sundown == "19:24:00");
    
    std::cout << "✓ ForecastDay creation test passed" << std::endl;
}

void test_daily_forecast_creation() {
    std::cout << "Testing DailyForecast creation..." << std::endl;
    
    forecast::DailyForecast forecast;
    
    // Initialize first day
    forecast.days[0].date = "2025-09-23";
    forecast.days[0].tempMin = 15.2f;
    forecast.days[0].tempMax = 22.5f;
    forecast.days[0].weatherCode = 1;
    
    assert(forecast.days[0].date == "2025-09-23");
    assert(forecast.days[0].tempMin == 15.2f);
    assert(forecast.days[0].tempMax == 22.5f);
    assert(forecast.days[0].weatherCode == 1);
    
    std::cout << "✓ DailyForecast creation test passed" << std::endl;
}

void test_forecast_hour_creation() {
    std::cout << "Testing ForecastHour creation..." << std::endl;
    
    forecast::ForecastHour hour;
    hour.hour = 14;
    hour.weatherCode = 3; // Cloudy
    hour.temperatureCelsius = 20.5f;
    
    assert(hour.hour == 14);
    assert(hour.weatherCode == 3);
    assert(hour.temperatureCelsius == 20.5f);
    
    std::cout << "✓ ForecastHour creation test passed" << std::endl;
}

void test_hourly_forecast_creation() {
    std::cout << "Testing HourlyForecast creation..." << std::endl;
    
    forecast::HourlyForecast hourlyForecast;
    
    // Initialize first hour
    hourlyForecast.hours[0].hour = 0;
    hourlyForecast.hours[0].temperatureCelsius = 16.2f;
    hourlyForecast.hours[0].weatherCode = 0;
    
    assert(hourlyForecast.hours[0].hour == 0);
    assert(hourlyForecast.hours[0].temperatureCelsius == 16.2f);
    assert(hourlyForecast.hours[0].weatherCode == 0);
    
    std::cout << "✓ HourlyForecast creation test passed" << std::endl;
}

void run_forecast_structure_tests() {
    std::cout << "\n=== Running Forecast Structure Tests ===" << std::endl;
    
    test_forecast_day_creation();
    test_daily_forecast_creation();
    test_forecast_hour_creation();
    test_hourly_forecast_creation();
    
    std::cout << "=== All Forecast Structure Tests Passed ===\n" << std::endl;
}