#include <iostream>

// Test function declarations
void run_forecast_structure_tests();
void run_weather_code_tests();
void run_json_parsing_tests();
void run_lcd_display_tests();

int main() {
    std::cout << "===============================================" << std::endl;
    std::cout << "          FORECAST FUNCTIONALITY TESTS        " << std::endl;
    std::cout << "===============================================" << std::endl;
    
    try {
        // Run all test suites
        run_forecast_structure_tests();
        run_weather_code_tests();
        run_json_parsing_tests();
        run_lcd_display_tests();
        
        std::cout << "===============================================" << std::endl;
        std::cout << "              ALL TESTS PASSED!               " << std::endl;
        std::cout << "===============================================" << std::endl;
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "TEST FAILED: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "TEST FAILED: Unknown exception" << std::endl;
        return 1;
    }
}