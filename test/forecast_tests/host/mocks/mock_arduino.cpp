#include "mock_arduino.h"
#include <chrono>

MockSerial Serial;

unsigned long millis() {
    static auto start = std::chrono::steady_clock::now();
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - start);
    return elapsed.count();
}