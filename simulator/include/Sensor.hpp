#pragma once
#include <string>
#include "MachineCondition.hpp"
#include "SensorType.hpp"
class Sensor {
    private:
        std::string sensorId;
        SensorType type;
        std::string unit;
        double normalMin;
        double normalMax;
    public:
        Sensor(std::string sensorId, SensorType type, std::string unit, double normalMin, double normalMax);
        std::string getSensorId() const;
        SensorType getType() const;
        std::string getUnit() const;
        double generateReading(MachineCondition condition); 
};