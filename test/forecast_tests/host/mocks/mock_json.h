#ifndef MOCK_JSON_H
#define MOCK_JSON_H

#include "mock_arduino.h"
#include <unordered_map>
#include <vector>
#include <variant>

class JSONVar {
private:
    using Value = std::variant<std::string, double, std::vector<JSONVar>, std::unordered_map<std::string, JSONVar>>;
    Value value;
    
public:
    JSONVar() : value(std::string()) {}
    JSONVar(const char* str) : value(std::string(str)) {}
    JSONVar(const std::string& str) : value(str) {}
    JSONVar(double d) : value(d) {}
    JSONVar(int i) : value(static_cast<double>(i)) {}
    
    // Array constructor
    JSONVar(const std::vector<JSONVar>& arr) : value(arr) {}
    
    // Object constructor
    JSONVar(const std::unordered_map<std::string, JSONVar>& obj) : value(obj) {}
    
    // Array access
    JSONVar operator[](int index) const {
        if (auto* arr = std::get_if<std::vector<JSONVar>>(&value)) {
            if (index >= 0 && index < static_cast<int>(arr->size())) {
                return (*arr)[index];
            }
        }
        return JSONVar();
    }
    
    // Object access
    JSONVar operator[](const char* key) const {
        if (auto* obj = std::get_if<std::unordered_map<std::string, JSONVar>>(&value)) {
            auto it = obj->find(key);
            if (it != obj->end()) {
                return it->second;
            }
        }
        return JSONVar();
    }
    
    // Type conversion operators
    operator const char*() const {
        if (auto* str = std::get_if<std::string>(&value)) {
            return str->c_str();
        }
        // Convert number to string for display
        if (auto* d = std::get_if<double>(&value)) {
            static char buffer[32];
            std::snprintf(buffer, sizeof(buffer), "%f", *d);
            return buffer;
        }
        return "";
    }
    
    operator double() const {
        if (auto* d = std::get_if<double>(&value)) {
            return *d;
        }
        return 0.0;
    }
    
    operator int() const {
        return static_cast<int>(operator double());
    }
    
    // Length for arrays
    int length() const {
        if (auto* arr = std::get_if<std::vector<JSONVar>>(&value)) {
            return static_cast<int>(arr->size());
        }
        return 0;
    }
};

class MockJSON {
public:
    static JSONVar parse(const String& jsonString);
    static String typeOf(const JSONVar& var);
};

typedef MockJSON JSON;

#endif // MOCK_JSON_H