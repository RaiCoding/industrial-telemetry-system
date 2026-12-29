#pragma once
#include <string>
#include "MachineCondition.hpp"
#include <vector>
#include "Sensor.hpp"
#include "SensorReading.hpp"
class Machine {
    private:
        std::string machineId;
        MachineCondition condition;
        std::vector<Sensor> sensors; 
    public:
        Machine(std::string machineId, MachineCondition condition, std::vector<Sensor> sensors);
        std::string getMachineId();
        MachineCondition getCondition();
        void setCondition(MachineCondition condition);
        void addSensor(Sensor sensor);
        std::vector<SensorReading> collectReadings();
};