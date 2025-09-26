cmake_minimum_required(VERSION 3.16)

project(ForecastTests)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add compile definition for unit tests
add_compile_definitions(UNIT_TEST)

# Source files for mocks and fakes
set(MOCK_SOURCES
    mocks/mock_arduino.cpp
    mocks/mock_wifi.cpp
    mocks/mock_http.cpp
    mocks/mock_json.cpp
    mocks/mock_lcd.cpp
    fakes/fake_ntp.cpp
    forecast_impl.cpp
)

# Test source files
set(TEST_SOURCES
    tests/test_forecast_structures.cpp
    tests/test_weather_codes.cpp
    tests/test_json_parsing.cpp
    tests/test_lcd_display.cpp
    main.cpp
)

# Create the executable
add_executable(forecast_tests
    ${MOCK_SOURCES}
    ${TEST_SOURCES}
)

# Target-scoped, relative include directories
target_include_directories(forecast_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/mocks
    ${CMAKE_CURRENT_SOURCE_DIR}/fakes
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../src
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../src/prototype
)

# Link threading library for std::thread
find_package(Threads REQUIRED)
target_link_libraries(forecast_tests Threads::Threads)