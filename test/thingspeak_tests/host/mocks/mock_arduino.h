#pragma once
#include <cstdint>
#include <string>
#include <iostream>
#include <thread>

using std::cout;
using std::endl;

using byte = uint8_t;

#ifndef HIGH
#define HIGH 0x1
#endif
#ifndef LOW
#define LOW  0x0
#endif
#ifndef INPUT
#define INPUT 0x0
#endif
#ifndef OUTPUT
#define OUTPUT 0x1
#endif

void initialize_mock_arduino();
unsigned long millis();
unsigned long micros();
void delay(unsigned long ms);
void delayMicroseconds(unsigned int us);

void pinMode(int pin, int mode);
int digitalRead(int pin);
void digitalWrite(int pin, int value);
int analogRead(int pin);

void mockSetAnalogReadValue(int value); // test helper

struct MockSerial {
  void begin(unsigned long) {}
  void print(const std::string& s) { cout << s; }
  void print(const char* s) { cout << s; }
  void print(char c) { cout << c; }
  void print(int v) { cout << v; }
  void print(unsigned v) { cout << v; }
  void print(long v) { cout << v; }
  void print(unsigned long v) { cout << v; }
  void print(float v) { cout << v; }
  void print(double v) { cout << v; }
  template<typename T>
  void println(const T& v) { print(v); cout << "\n"; }
  void println() { cout << "\n"; }
};

extern MockSerial Serial;

struct MockWire { void begin() {} };
extern MockWire Wire;

struct MockSPI { void begin() {} };
extern MockSPI SPI;

struct MockWiFi { int begin(const char*, const char*) { return 0; } int status() const { return 3; } };
extern MockWiFi WiFi;

struct MockWiFiClient {
  bool connect(const char*, uint16_t) { return true; }
  size_t print(const char* s) { cout << s; return std::char_traits<char>::length(s); }
  size_t println(const char* s) { cout << s << "\n"; return std::char_traits<char>::length(s) + 1; }
  void stop() {}
  bool connected() const { return true; }
  int available() const { return 0; }
  int read() { return -1; }
};

