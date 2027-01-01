#include "../include/Sensor.hpp"
#include "../include/Machine.hpp"
#include <iostream>
#include <chrono>
#include <ctime>
#include "../include/SensorType.hpp"
#include "../include/SensorReading.hpp" 
#include <vector>
#include <string>
#include <stdexcept>
#include "../include/MachineCondition.hpp"



void displayReadings(Sensor& sensor, int numOfTests, MachineCondition condition);
void testSensorReadings(Sensor& sensor, int numOfTests);
std::string conditionToString(MachineCondition condition);
void testMachine(Machine& machine, int expectedSensorCount);
void displaySensorReading(SensorReading& sensorRead);

void displayReadings(Sensor& sensor, int numOfTests, MachineCondition condition){
    for(int i = 0; i < numOfTests; i++){
        double reading = sensor.generateReading(condition);
        std::cout << sensor.getSensorId() << " Reading: " << reading << " " << sensor.getUnit() << '\n';
    }
    std::cout << '\n'; 
}

void testSensorReadings(Sensor& sensor, int numOfTests){
    MachineCondition conditions[4] = {MachineCondition::NORMAL, MachineCondition::EXCESSIVE_VIBRATION, MachineCondition::OVERHEATING, MachineCondition::STOPPED};
       for (int i = 0; i < 4; i++){
            std::string label = conditionToString(conditions[i]);
            std::cout << label << '\n';
            displayReadings(sensor, numOfTests, conditions[i]);
       }
    }

std::string conditionToString(MachineCondition condition){
    switch(condition){
        case MachineCondition::NORMAL:
        return "NORMAL SIMULATED READINGS:";

        case MachineCondition::EXCESSIVE_VIBRATION:
        return "EXCESSIVE VIBRATION READINGS:";
        
        case MachineCondition::OVERHEATING:
        return "OVERHEATING READINGS:";

        case MachineCondition::STOPPED:
        return "STOPPED";

        default:
        throw std::invalid_argument("Invalid: Condition cannot be converted.");
    }
}

//testing stuff for machine
void testMachine(Machine& machine, int expectedSensorCount){
std::vector<SensorReading> sensorReadings = machine.collectReadings();
if(sensorReadings.size() != expectedSensorCount)
{
    std::cout << "The expected sensor count of " << expectedSensorCount << " is not equivalent to the actual reading count of " << sensorReadings.size();
    return;
} else{
    for(int i = 0; i < sensorReadings.size(); i++){
        displaySensorReading(sensorReadings[i]);
    }
}
}
void displaySensorReading(SensorReading& sensorRead){
    std::string readingId = sensorRead.getReadingId();
    std::string machineId = sensorRead.getMachineId();
    std::string sensorId = sensorRead.getSensorId();
    std::string sensorType = typeToString(sensorRead.getType());
    double value = sensorRead.getValue();
    std::string unit = sensorRead.getUnit();

    std::time_t time = std::chrono::system_clock::to_time_t(sensorRead.getTimestamp());
    std::string timeString = std::ctime(&time);

    std::cout << "Reading " << readingId << " Information:" << '\n'
              << "Machine ID: " << machineId << '\n'
              << "Sensor ID: " << sensorId << '\n'
              << "Sensor Type: " << sensorType << '\n'
              << "Reading Value: " << value << " " << unit << '\n'
              << "Timestamp: " << timeString << '\n';
}