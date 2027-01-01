cmake_minimum_required(VERSION 3.20)

project(industrial-telemetry-system LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(cpr CONFIG REQUIRED)
add_executable(main
src/main.cpp src/SensorReading.cpp src/Machine.cpp src/TelemetryClient.cpp src/Sensor.cpp src/ReadingBuffer.cpp src/SensorType.cpp)
target_link_libraries(main PRIVATE nlohmann_json::nlohmann_json)
target_link_libraries(main PRIVATE cpr::cpr)