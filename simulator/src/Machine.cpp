#include "../include/Machine.hpp"
#include <chrono>
Machine::Machine(std::string machineId, MachineCondition condition, std::vector<Sensor> sensors)
        : machineId(machineId), condition(condition), sensors(sensors){}
std::string Machine::getMachineId(){
    return machineId;
}

MachineCondition Machine::getCondition(){
    return condition;
}

void Machine::setCondition(MachineCondition condition){
    this->condition = condition; 
}

void Machine::addSensor(Sensor sensor){
    sensors.push_back(sensor); 
}

std::vector<SensorReading> Machine::collectReadings(){
    std::vector<SensorReading> sensorReadings;
    static int counter = 1;
for(int i = 0; i < sensors.size(); i++){
    std::string readingId = "READ-" + std::to_string(counter); 
    double value = sensors[i].generateReading(condition);
    SensorReading sensorRead = SensorReading(readingId, machineId, sensors[i].getSensorId(), sensors[i].getType(), value, sensors[i].getUnit(), std::chrono::system_clock::now());
    sensorReadings.push_back(sensorRead);
    counter++;
}
return sensorReadings; 
}