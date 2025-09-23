#include "forecast_test.hpp"
#include <iostream>
#include <cassert>

void test_forecast_day_display_weather_name() {
    std::cout << "Testing ForecastDay displayWeatherName..." << std::endl;
    
    lcd::clearTestBuffer();
    
    forecast::ForecastDay day;
    day.date = "2025-09-23";
    day.weatherCode = 1; // Mainly Sunny
    
    day.displayWeatherName();
    
    auto buffer = lcd::getDisplayBuffer();
    
    // Check that date is displayed on row 0
    assert(buffer[0].c_str() != nullptr);
    assert(std::string(buffer[0].c_str()).find("2025-09-23") != std::string::npos);
    
    // Check that weather name is displayed on row 1
    assert(buffer[1].c_str() != nullptr);
    assert(std::string(buffer[1].c_str()).find("Mainly Sunny") != std::string::npos);
    
    std::cout << "✓ ForecastDay displayWeatherName test passed" << std::endl;
}

void test_forecast_day_display_lo_hi() {
    std::cout << "Testing ForecastDay displayLoHi..." << std::endl;
    
    lcd::clearTestBuffer();
    
    forecast::ForecastDay day;
    day.date = "2025-09-23";
    day.tempMax = 22.5f;
    day.tempMin = 15.2f;
    
    day.displayLoHi();
    
    auto buffer = lcd::getDisplayBuffer();
    
    // Check that date is displayed on row 0
    assert(buffer[0].c_str() != nullptr);
    assert(std::string(buffer[0].c_str()).find("2025-09-23") != std::string::npos);
    
    // Check that temperature range is displayed on row 1
    assert(buffer[1].c_str() != nullptr);
    std::string tempDisplay = buffer[1].c_str();
    assert(tempDisplay.find("22.5") != std::string::npos);
    assert(tempDisplay.find("15.2") != std::string::npos);
    
    std::cout << "✓ ForecastDay displayLoHi test passed" << std::endl;
}

void test_forecast_day_display_suntime() {
    std::cout << "Testing ForecastDay displaySuntime..." << std::endl;
    
    lcd::clearTestBuffer();
    
    forecast::ForecastDay day;
    day.date = "2025-09-23";
    day.sunrise = "07:12:00";
    day.sundown = "19:24:00";
    
    day.displaySuntime();
    
    auto buffer = lcd::getDisplayBuffer();
    
    // Check that date is displayed on row 0
    assert(buffer[0].c_str() != nullptr);
    assert(std::string(buffer[0].c_str()).find("2025-09-23") != std::string::npos);
    
    // Check that sun times are displayed on row 1
    assert(buffer[1].c_str() != nullptr);
    std::string sunDisplay = buffer[1].c_str();
    assert(sunDisplay.find("07:12:00") != std::string::npos);
    assert(sunDisplay.find("19:24:00") != std::string::npos);
    
    std::cout << "✓ ForecastDay displaySuntime test passed" << std::endl;
}

void test_forecast_hour_display() {
    std::cout << "Testing ForecastHour display..." << std::endl;
    
    lcd::clearTestBuffer();
    
    forecast::ForecastHour hour;
    hour.hour = 14;
    hour.temperatureCelsius = 20.5f;
    hour.weatherCode = 3; // Cloudy
    
    hour.display();
    
    auto buffer = lcd::getDisplayBuffer();
    
    // Check that hour and temperature are displayed on row 0
    assert(buffer[0].c_str() != nullptr);
    std::string timeDisplay = buffer[0].c_str();
    assert(timeDisplay.find("14:00") != std::string::npos);
    assert(timeDisplay.find("20.5") != std::string::npos);
    
    // Check that weather condition is displayed on row 1
    assert(buffer[1].c_str() != nullptr);
    assert(std::string(buffer[1].c_str()).find("Cloudy") != std::string::npos);
    
    std::cout << "✓ ForecastHour display test passed" << std::endl;
}

void test_lcd_basic_functions() {
    std::cout << "Testing LCD basic functions..." << std::endl;
    
    lcd::clearTestBuffer();
    
    // Test basic printing
    lcd::setCursor(0, 0);
    lcd::print("Hello");
    lcd::setCursor(0, 1);
    lcd::print("World");
    
    auto buffer = lcd::getDisplayBuffer();
    assert(std::string(buffer[0].c_str()).find("Hello") != std::string::npos);
    assert(std::string(buffer[1].c_str()).find("World") != std::string::npos);
    
    // Test centered printing
    lcd::clearTestBuffer();
    lcd::printStringCentered("Test", 0);
    
    buffer = lcd::getDisplayBuffer();
    assert(std::string(buffer[0].c_str()).find("Test") != std::string::npos);
    
    std::cout << "✓ LCD basic functions test passed" << std::endl;
}

void run_lcd_display_tests() {
    std::cout << "\n=== Running LCD Display Tests ===" << std::endl;
    
    test_forecast_day_display_weather_name();
    test_forecast_day_display_lo_hi();
    test_forecast_day_display_suntime();
    test_forecast_hour_display();
    test_lcd_basic_functions();
    
    std::cout << "=== All LCD Display Tests Passed ===\n" << std::endl;
}