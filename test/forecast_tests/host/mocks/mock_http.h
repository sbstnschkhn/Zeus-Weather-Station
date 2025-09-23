#ifndef MOCK_HTTP_H
#define MOCK_HTTP_H

#include "mock_arduino.h"

class MockHTTPClient {
private:
    static String mockResponse;
    
public:
    void begin(const String& url) {}
    int GET() { return 200; }
    String getString() { return mockResponse; }
    void end() {}
    
    // Test helper to set mock response
    static void setMockResponse(const String& response) {
        mockResponse = response;
    }
};

typedef MockHTTPClient HTTPClient;

#endif // MOCK_HTTP_H