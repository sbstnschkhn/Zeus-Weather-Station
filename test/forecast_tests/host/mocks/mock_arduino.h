#ifndef MOCK_ARDUINO_H
#define MOCK_ARDUINO_H

#include <string>
#include <cstdio>
#include <cstdint>
#include <iostream>

// Mock Arduino String class
class String {
private:
    std::string str;

public:
    String() = default;
    String(const char* cstr) : str(cstr ? cstr : "") {}
    String(const std::string& s) : str(s) {}
    String(int n) : str(std::to_string(n)) {}
    String(unsigned int n) : str(std::to_string(n)) {}
    String(long n) : str(std::to_string(n)) {}
    String(unsigned long n) : str(std::to_string(n)) {}
    String(float f) : str(std::to_string(f)) {}
    String(double d) : str(std::to_string(d)) {}

    const char* c_str() const { return str.c_str(); }
    size_t length() const { return str.length(); }
    String substring(int start) const { return String(str.substr(start)); }
    String substring(int start, int end) const { return String(str.substr(start, end - start)); }
    
    int toInt() const { 
        if (str.empty()) return 0;
        try {
            return std::stoi(str);
        } catch (...) {
            return 0;
        }
    }
    float toFloat() const { 
        if (str.empty()) return 0.0f;
        try {
            return std::stof(str);
        } catch (...) {
            return 0.0f;
        }
    }
    
    String& operator=(const String& other) { str = other.str; return *this; }
    String& operator=(const char* cstr) { str = cstr ? cstr : ""; return *this; }
    
    String operator+(const String& other) const { return String(str + other.str); }
    String operator+(const char* cstr) const { return String(str + (cstr ? cstr : "")); }
    
    bool operator==(const String& other) const { return str == other.str; }
    bool operator!=(const String& other) const { return str != other.str; }
    
    friend std::ostream& operator<<(std::ostream& os, const String& s) {
        return os << s.str;
    }
};

// Mock Serial
class MockSerial {
public:
    void begin(int baud) {}
    void print(const String& s) { std::cout << s.c_str(); }
    void print(const char* s) { std::cout << s; }
    void print(int n) { std::cout << n; }
    void print(float f) { std::cout << f; }
    void println(const String& s) { std::cout << s.c_str() << std::endl; }
    void println(const char* s) { std::cout << s << std::endl; }
    void println(int n) { std::cout << n << std::endl; }
    void println(float f) { std::cout << f << std::endl; }
    void println() { std::cout << std::endl; }
    
    template<typename... Args>
    void printf(const char* format, Args... args) {
        std::printf(format, args...);
    }
};

extern MockSerial Serial;

// Mock millis function
unsigned long millis();

#endif // MOCK_ARDUINO_H