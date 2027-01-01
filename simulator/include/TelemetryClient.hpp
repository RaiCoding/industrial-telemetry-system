#pragma once
#include "SensorReading.hpp" 
#include <string>
#include <vector> 
#include <chrono>

class TelemetryClient{
    private:
        std::string backendUrl;
        int timeoutMs;
        std::string timestampToString(std::chrono::system_clock::time_point timestamp) const;
        std::string serializeReadings(const std::vector<SensorReading>& readings) const;
        public:
        TelemetryClient(std::string backendUrl, int timeoutMs);
        bool sendReadings(const std::vector<SensorReading>& readingsToSend) const;
        
}; 