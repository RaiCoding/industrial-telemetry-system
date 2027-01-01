#include "../include/SensorReading.hpp"
SensorReading::SensorReading(std::string readingId, 
    std::string machineId, 
    std::string sensorId, 
    SensorType type, 
    double value, 
    std::string unit, 
    std::chrono::system_clock::time_point timestamp)
    : readingId(readingId), machineId(machineId), sensorId(sensorId), type(type), value(value), unit(unit), timestamp(timestamp){}
std::string SensorReading::getReadingId() const{
    return readingId;
}
std::string SensorReading::getMachineId() const{
    return machineId;
}
std::string SensorReading::getSensorId() const{
    return sensorId;
}
SensorType SensorReading::getType() const{
    return type;
}
double SensorReading::getValue() const{
    return value;
}
std::string SensorReading::getUnit() const{
    return unit;
}
std::chrono::system_clock::time_point SensorReading::getTimestamp() const{
    return timestamp;
}



