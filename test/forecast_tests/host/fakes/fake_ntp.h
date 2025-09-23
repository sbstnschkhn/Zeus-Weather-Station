#ifndef FAKE_NTP_H
#define FAKE_NTP_H

#include "mock_wifi.h"

class MockNTPClient {
public:
    MockNTPClient(WiFiUDP& udp, const char* ntpServerName, long timeOffset, unsigned long updateInterval) {}
    
    void begin() {}
    bool update() { return true; }
    unsigned int getHours() { return 14; } // Mock time: 14:30
    unsigned int getMinutes() { return 30; }
};

typedef MockNTPClient NTPClient;

#endif // FAKE_NTP_H