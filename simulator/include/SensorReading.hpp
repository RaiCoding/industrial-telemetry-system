#pragma once
#include <string>
#include "SensorType.hpp"
#include <chrono>
class SensorReading{
    private:
        std::string readingId;
        std::string machineId;
        std::string sensorId;
        SensorType type;
        double value;
        std::string unit;
        std::chrono::system_clock::time_point timestamp;
    public:
        SensorReading(std::string readingId, std::string machineId, std::string sensorId, SensorType type, double value, std::string unit, std::chrono::system_clock::time_point timestamp);
        std::string getReadingId() const;
        std::string getMachineId() const;
        std::string getSensorId() const;
        SensorType getType() const;
        double getValue() const;
        std::string getUnit() const;
        std::chrono::system_clock::time_point getTimestamp() const;

};