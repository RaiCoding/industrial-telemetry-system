#include "../include/MachineCondition.hpp"
#include "../include/Sensor.hpp"
#include "../include/SensorReading.hpp"
#include "../include/SensorType.hpp"
#include <string>
#include <iostream>
#include <stdexcept>
#include <vector>
#include "../include/Machine.hpp"
#include <ctime>
#include <chrono>
#include "../include/ReadingBuffer.hpp"

void displayReadings(Sensor& sensor, int numOfTests, MachineCondition condition);
void testSensorReadings(Sensor& sensor, int numOfTests);
std::string conditionToString(MachineCondition condition);
void testMachine(Machine& machine, int expectedSensorCount);
std::string typeToString(SensorType type);
void displaySensorReading(SensorReading& sensorRead);

int main(){
    Sensor s1 = Sensor("TEMP-001", SensorType::TEMPERATURE, "C", 50, 80);
    //testSensorReadings(s1, 5);
    
    Sensor s2 = Sensor("RPM-001", SensorType::RPM, "RPM", 1000, 3500);
    //testSensorReadings(s2, 5);

    Sensor s3 = Sensor("PRESSURE-001", SensorType::PRESSURE, "kPa", 400, 600);
    //testSensorReadings(s3, 5);

    Sensor s4 = Sensor("SPEED-001", SensorType::SPEED, "m/s", 1, 3);
    //testSensorReadings(s4, 5);

    Sensor s5 = Sensor("VIBRATION-001", SensorType::VIBRATION, "mm/s", 0.5, 4.5);
    //testSensorReadings(s5, 5);

    Sensor s6 = Sensor("VOLTAGE-001", SensorType::VOLTAGE, "V", 460,500);
    //testSensorReadings(s6, 5);
    
    //exception handling test
    /*MachineCondition condition = static_cast<MachineCondition>(90);
    try {
    conditionToString(condition);
    } catch (const std::invalid_argument& e){
        std::cout << e.what();
    }
*/
    std::vector<Sensor> sensors = {s1, s2, s3, s4, s5, s6};
    Machine m1 = Machine("MACHINE-001", MachineCondition::NORMAL, sensors);

    /* testing machine readings for different conditions
    MachineCondition conditions[] = {MachineCondition::NORMAL, MachineCondition::OVERHEATING, MachineCondition::EXCESSIVE_VIBRATION, MachineCondition::STOPPED};
    for(int i = 0; i < std::size(conditions); i++){
        m1.setCondition(conditions[i]);
        testMachine(m1, 6);
    }

    //exception handling test
    SensorType type = static_cast<SensorType>(20);
    try{
        typeToString(type);
    } catch (const std::invalid_argument& e){
        std::cout << e.what();
    }
    Sensor s7 = Sensor("SPEED-002", SensorType::SPEED, "m/s", 1, 3);
    std::cout << std::endl;
    m1.addSensor(s7);
    m1.setCondition(MachineCondition::NORMAL);
    testMachine(m1,7);
    */
   ReadingBuffer readingBuff = ReadingBuffer(6);
   std::cout << "Reading Buff Empty: " << std::boolalpha << readingBuff.isEmpty() << std::endl;
   std::cout << "Reading Buff Full: " << readingBuff.isFull() << std::endl;
   std::cout << "Just added " << readingBuff.addReadings(m1.collectReadings()) << "readings to the buffer." << std::endl;
   std::cout << "Reading Buff Full: " << readingBuff.isFull() << std::endl;
   readingBuff.removeReadings(1);
   std::cout << "Reading Buff Full: " << readingBuff.isFull() << std::endl; 
    try{
        readingBuff.removeReadings(7);
    } catch (const std::out_of_range& e){
        std::cout << e.what();
    }
    try{
        readingBuff.removeReadings(-1);
    } catch (const std::invalid_argument& e){
        std::cout << e.what();
    }
    try{
        ReadingBuffer readingBuff1 = ReadingBuffer(-1);
    } catch (const std::invalid_argument& e){
        std::cout << e.what();
    }
    try{
    std::vector<SensorReading> transmittedReadings = readingBuff.getReadings(-1);
    } catch(const std::invalid_argument& e){
        std::cout << e.what();
    }
    std::vector<SensorReading> transmittedReadings2 = readingBuff.getReadings(100);
    //okay for the rest i'll just explain my logic instead so for getReadings() after i'd display all their sensorReadings with the displaySensorReading func i have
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

std::string typeToString(SensorType type){
    switch(type){
        case SensorType::TEMPERATURE:
            return "Temperature";

        case SensorType::PRESSURE:
            return "Pressure";

        case SensorType::RPM:
            return "RPM";

        case SensorType::SPEED:
            return "Speed";

        case SensorType::VIBRATION:
            return "Vibration";

        case SensorType::VOLTAGE:
            return "Voltage";
        default:
            throw std::invalid_argument("Invalid: Sensor type cannot be converted.");
    }
}
