#include "../include/MachineCondition.hpp"
#include "../include/Sensor.hpp"
#include "../include/SensorReading.hpp"
#include "../include/SensorType.hpp"
#include <string>
#include <iostream>
#include <stdexcept>
void displayReadings(Sensor& sensor, int numOfTests, MachineCondition condition);
void testSensorReadings(Sensor& sensor, int numOfTests);
std::string conditionToString(MachineCondition condition);

int main(){
    Sensor s1 = Sensor("TEMP-001", SensorType::TEMPERATURE, "C", 50, 80);
    testSensorReadings(s1, 5);
    
    Sensor s2 = Sensor("RPM-001", SensorType::RPM, "RPM", 1000, 3500);
    testSensorReadings(s2, 5);

    Sensor s3 = Sensor("PRESSURE-001", SensorType::PRESSURE, "kPa", 400, 600);
    testSensorReadings(s3, 5);

    Sensor s4 = Sensor("SPEED-001", SensorType::SPEED, "m/s", 1, 3);
    testSensorReadings(s4, 5);

    Sensor s5 = Sensor("VIBRATION-001", SensorType::VIBRATION, "mm/s", 0.5, 4.5);
    testSensorReadings(s5, 5);

    Sensor s6 = Sensor("VOLTAGE-001", SensorType::VOLTAGE, "V", 460,500);
    testSensorReadings(s6, 5);
    
    //exception handling test
    MachineCondition condition = static_cast<MachineCondition>(90);
    try {
    conditionToString(condition);
    } catch (const std::invalid_argument& e){
        std::cout << e.what();
    }
}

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
