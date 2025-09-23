#ifndef MOCK_LCD_H
#define MOCK_LCD_H

#include "mock_arduino.h"
#include <vector>

namespace lcd {
    void init(int sda, int scl);
    void clear();
    void setCursor(int col, int row);
    void print(const String& text);
    void print(const char* text);
    void printStringCentered(const String& text, int row);
    
    // Test helpers
    std::vector<String> getDisplayBuffer();
    void clearTestBuffer();
}

#endif // MOCK_LCD_H