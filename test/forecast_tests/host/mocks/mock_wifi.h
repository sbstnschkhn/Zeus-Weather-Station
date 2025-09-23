#ifndef MOCK_WIFI_H
#define MOCK_WIFI_H

#include "mock_arduino.h"

// Mock WiFi status codes
enum wl_status_t {
    WL_CONNECTED = 3,
    WL_DISCONNECTED = 6
};

class MockWiFi {
public:
    static wl_status_t status() { return WL_CONNECTED; }
    static void begin(const char* ssid, const char* password) {}
};

extern MockWiFi WiFi;

// Mock UDP
class MockWiFiUDP {
public:
    void begin(int port) {}
};

typedef MockWiFiUDP WiFiUDP;

#endif // MOCK_WIFI_H