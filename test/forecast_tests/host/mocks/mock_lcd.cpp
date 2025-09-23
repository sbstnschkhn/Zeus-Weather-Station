#include "mock_lcd.h"
#include <iostream>

namespace lcd {
    static std::vector<String> displayBuffer(2); // 2 rows
    static int currentRow = 0;
    static int currentCol = 0;
    
    void init(int sda, int scl) {
        std::cout << "LCD initialized (mock)" << std::endl;
        clear();
    }
    
    void clear() {
        displayBuffer[0] = String("");
        displayBuffer[1] = String("");
        currentRow = 0;
        currentCol = 0;
    }
    
    void setCursor(int col, int row) {
        currentCol = col;
        currentRow = row;
    }
    
    void print(const String& text) {
        if (currentRow >= 0 && currentRow < 2) {
            // Pad the current row to currentCol position
            while (displayBuffer[currentRow].length() < static_cast<size_t>(currentCol)) {
                displayBuffer[currentRow] = displayBuffer[currentRow] + String(" ");
            }
            displayBuffer[currentRow] = displayBuffer[currentRow] + text;
            currentCol += text.length();
        }
    }
    
    void print(const char* text) {
        print(String(text));
    }
    
    void printStringCentered(const String& text, int row) {
        if (row >= 0 && row < 2) {
            const int LCD_WIDTH = 16; // Assuming 16x2 LCD
            int padding = (LCD_WIDTH - text.length()) / 2;
            if (padding < 0) padding = 0;
            
            String centeredText = String("");
            for (int i = 0; i < padding; i++) {
                centeredText = centeredText + String(" ");
            }
            centeredText = centeredText + text;
            
            displayBuffer[row] = centeredText;
        }
    }
    
    // Test helpers
    std::vector<String> getDisplayBuffer() {
        return displayBuffer;
    }
    
    void clearTestBuffer() {
        clear();
    }
}