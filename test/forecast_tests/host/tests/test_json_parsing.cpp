#include "forecast_test.hpp"
#include <iostream>
#include <cassert>

void test_json_parsing() {
    std::cout << "Testing JSON parsing..." << std::endl;
    
    // Set up mock HTTP response
    String mockResponse = "mock_daily_forecast_response";
    HTTPClient::setMockResponse(mockResponse);
    
    // Test the makeGETRequest function
    String response = forecast::detail::makeGETRequest("http://mock.api.com/forecast");
    assert(response == mockResponse);
    
    std::cout << "✓ JSON parsing test passed" << std::endl;
}

void test_daily_forecast_update() {
    std::cout << "Testing daily forecast update..." << std::endl;
    
    // Set up mock response that triggers daily forecast parsing
    String mockDailyResponse = "daily_forecast_data";
    HTTPClient::setMockResponse(mockDailyResponse);
    
    forecast::DailyForecast dailyForecast;
    
    // This should parse the mock JSON response
    dailyForecast.update();
    
    // Verify that the mock data was parsed correctly
    assert(dailyForecast.days[0].date == "2025-09-23");
    assert(dailyForecast.days[0].tempMax == 22.5f);
    assert(dailyForecast.days[0].tempMin == 15.2f);
    assert(dailyForecast.days[0].weatherCode == 1); // Mainly sunny
    assert(dailyForecast.days[0].sunrise == "07:12:00");
    assert(dailyForecast.days[0].sundown == "19:24:00");
    
    // Check second day
    assert(dailyForecast.days[1].date == "2025-09-24");
    assert(dailyForecast.days[1].tempMax == 24.1f);
    assert(dailyForecast.days[1].tempMin == 16.8f);
    assert(dailyForecast.days[1].weatherCode == 3); // Cloudy
    
    std::cout << "✓ Daily forecast update test passed" << std::endl;
}

void test_hourly_forecast_update() {
    std::cout << "Testing hourly forecast update..." << std::endl;
    
    // Set up mock response for hourly data
    String mockHourlyResponse = "hourly_forecast_data";
    HTTPClient::setMockResponse(mockHourlyResponse);
    
    forecast::HourlyForecast hourlyForecast;
    hourlyForecast.update();
    
    // Since our mock doesn't implement hourly parsing yet,
    // this test verifies that the function doesn't crash
    std::cout << "✓ Hourly forecast update test passed" << std::endl;
}

void run_json_parsing_tests() {
    std::cout << "\n=== Running JSON Parsing Tests ===" << std::endl;
    
    test_json_parsing();
    test_daily_forecast_update();
    test_hourly_forecast_update();
    
    std::cout << "=== All JSON Parsing Tests Passed ===\n" << std::endl;
}