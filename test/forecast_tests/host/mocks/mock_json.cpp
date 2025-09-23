#include "mock_json.h"
#include <cstring>

JSONVar MockJSON::parse(const String& jsonString) {
    // Simple mock JSON parser for testing
    // This creates a mock daily forecast response
    if (jsonString.c_str() && std::string(jsonString.c_str()).find("daily") != std::string::npos) {
        // Mock daily forecast data
        std::unordered_map<std::string, JSONVar> daily;
        
        // Times array
        std::vector<JSONVar> times = {
            JSONVar("2025-09-23"),
            JSONVar("2025-09-24"),
            JSONVar("2025-09-25"),
            JSONVar("2025-09-26"),
            JSONVar("2025-09-27")
        };
        daily["time"] = JSONVar(times);
        
        // Temperature max array
        std::vector<JSONVar> tempMax = {
            JSONVar(22.5),
            JSONVar(24.1),
            JSONVar(19.8),
            JSONVar(17.3),
            JSONVar(21.7)
        };
        daily["temperature_2m_max"] = JSONVar(tempMax);
        
        // Temperature min array
        std::vector<JSONVar> tempMin = {
            JSONVar(15.2),
            JSONVar(16.8),
            JSONVar(12.4),
            JSONVar(9.1),
            JSONVar(13.5)
        };
        daily["temperature_2m_min"] = JSONVar(tempMin);
        
        // Weather codes
        std::vector<JSONVar> weatherCodes = {
            JSONVar(1),  // Mainly sunny
            JSONVar(3),  // Cloudy
            JSONVar(61), // Light rain
            JSONVar(71), // Light snow
            JSONVar(0)   // Sunny
        };
        daily["weather_code"] = JSONVar(weatherCodes);
        
        // Sunrise times
        std::vector<JSONVar> sunrise = {
            JSONVar("2025-09-23T07:12:00"),
            JSONVar("2025-09-24T07:14:00"),
            JSONVar("2025-09-25T07:16:00"),
            JSONVar("2025-09-26T07:18:00"),
            JSONVar("2025-09-27T07:20:00")
        };
        daily["sunrise"] = JSONVar(sunrise);
        
        // Sunset times
        std::vector<JSONVar> sunset = {
            JSONVar("2025-09-23T19:24:00"),
            JSONVar("2025-09-24T19:22:00"),
            JSONVar("2025-09-25T19:20:00"),
            JSONVar("2025-09-26T19:18:00"),
            JSONVar("2025-09-27T19:16:00")
        };
        daily["sunset"] = JSONVar(sunset);
        
        std::unordered_map<std::string, JSONVar> root;
        root["daily"] = JSONVar(daily);
        
        return JSONVar(root);
    }
    
    // Return empty JSON for other cases
    return JSONVar(std::unordered_map<std::string, JSONVar>());
}

String MockJSON::typeOf(const JSONVar& var) {
    // Simple type checking for our mocks
    try {
        const char* str = var;
        if (str && strlen(str) > 0) {
            return String("string");
        }
        // Empty string is still a string, but check if it's actually empty
        if (str) {
            return String("string");
        }
    } catch (...) {}
    
    try {
        double d = var;
        (void)d; // Suppress unused variable warning
        return String("number");
    } catch (...) {}
    
    return String("undefined");
}