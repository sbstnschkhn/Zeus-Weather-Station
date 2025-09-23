cmake_minimum_required(VERSION 3.16)


project(ThingSpeakTests)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add compile definition for unit tests
add_compile_definitions(UNIT_TEST)

# Include directories
include_directories(.)
include_directories(mocks)  # For mock_arduino.h
include_directories(../../..)  # For src/ directory
include_directories(../../../src)  # For prototype headers
include_directories(../../../src/prototype)  # For direct prototype includes

# Source files for mocks and fakes
set(MOCK_SOURCES
    mocks/mock_arduino.cpp
    fakes/fake_dht.cpp
)

# Source files for the actual implementation (excluding Arduino-specific parts)
set(SRC_SOURCES
    # Note: dht.cpp is replaced by fake_dht.cpp for testing
    # thermometer.cpp removed as it's not needed for testing
)

# Test source files
set(TEST_SOURCES
    tests/test_time.cpp
    tests/test_dht.cpp
    main.cpp
)

# Create the executable
add_executable(thingspeak_tests
    ${MOCK_SOURCES}
    ${SRC_SOURCES}
    ${TEST_SOURCES}
)

# Link threading library for std::thread
find_package(Threads REQUIRED)
target_link_libraries(thingspeak_tests Threads::Threads)