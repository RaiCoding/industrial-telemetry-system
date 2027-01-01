#pragma once
#include <string>
enum class SensorType{
    TEMPERATURE,
    RPM,
    SPEED,
    VOLTAGE,
    PRESSURE,
    VIBRATION
};
std::string typeToString(SensorType type);