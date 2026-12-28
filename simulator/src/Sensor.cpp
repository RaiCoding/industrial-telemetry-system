#include "../include/Sensor.hpp"
#include <string>
#include <random>
#include <stdexcept>
Sensor::Sensor(std::string id, SensorType type, std::string unit, double min, double max) 
: sensorId(id), type(type), unit(unit), normalMin(min), normalMax(max){
    if(normalMin>=normalMax){
        throw std::invalid_argument("normalMin must be less than normalMax");
    }
}

std::string Sensor::getSensorId() const{
    return sensorId;
}

SensorType Sensor::getType() const{
    return type;
}

std::string Sensor::getUnit() const{
    return unit;
}

double Sensor::generateReading(MachineCondition condition){
    double range = normalMax - normalMin;
    double elevatedMin = normalMax + (range * 0.10);
    double elevatedMax = normalMax + range;
    static std::random_device rd;
    static std::mt19937 generator(rd());
    
    switch(condition){
        case MachineCondition::NORMAL:
        {
        std::uniform_real_distribution<double> distribution(normalMin, normalMax);
        double number = distribution(generator);
        return number;
        }

        case MachineCondition::EXCESSIVE_VIBRATION:{
        
              if (type == SensorType::VIBRATION){
            std::uniform_real_distribution<double> distribution(elevatedMin, elevatedMax);
            double number = distribution(generator);
            return number;
        }
        else{
            std::uniform_real_distribution<double> distribution(normalMin, normalMax);
            double number = distribution(generator);
            return number;
        }
        }

        case MachineCondition::OVERHEATING:
        {
        if (type == SensorType::TEMPERATURE){
            std::uniform_real_distribution<double> distribution(elevatedMin, elevatedMax);
            double number = distribution(generator);
            return number;
        }
        else{
            std::uniform_real_distribution<double> distribution(normalMin, normalMax);
            double number = distribution(generator);
            return number;
        }
        }
        case MachineCondition::STOPPED:
        {
        if (type == SensorType::SPEED || type == SensorType::VIBRATION || type == SensorType::RPM){
            return 0;
        } else{
            std::uniform_real_distribution<double> distribution(normalMin, normalMax);
            double number = distribution(generator);
            return number;
        }
    }
        default:
        throw std::invalid_argument("Invalid condition");
    }
}