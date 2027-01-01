#include "../include/SensorType.hpp"
#include <stdexcept>
std::string typeToString(SensorType type){
    switch(type){
        case SensorType::TEMPERATURE:
            return "TEMPERATURE";

        case SensorType::PRESSURE:
            return "PRESSURE";

        case SensorType::RPM:
            return "RPM";

        case SensorType::SPEED:
            return "SPEED";

        case SensorType::VIBRATION:
            return "VIBRATION";

        case SensorType::VOLTAGE:
            return "VOLTAGE";
        default:
            throw std::invalid_argument("Invalid: Sensor type cannot be converted.");
    }
}