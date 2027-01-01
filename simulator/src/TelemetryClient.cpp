#include "../include/TelemetryClient.hpp"
#include <nlohmann/json.hpp>
#include "../include/SensorType.hpp"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <cpr/cpr.h>
TelemetryClient::TelemetryClient(std::string backendUrl, int timeoutMs)
: backendUrl(backendUrl), timeoutMs(timeoutMs){}
bool TelemetryClient::sendReadings(const std::vector<SensorReading>& readingsToSend) const{

std::string serializedReading = serializeReadings(readingsToSend);
cpr::Response response = cpr::Post(
    cpr::Url{backendUrl},
    cpr::Body{serializedReading},
    cpr::Header{{"Content-Type", "application/json"}},
    cpr::Timeout{timeoutMs}
);
if((response.status_code >= 200 && response.status_code <300) && response.error.code == cpr::ErrorCode::OK){
return true;
} else{
    return false;
}
}
std::string TelemetryClient::serializeReadings(const std::vector<SensorReading>& readings) const{
nlohmann::json jsonArray = nlohmann::json::array();
for(std::size_t i = 0; i < readings.size(); i++){
    nlohmann::json jsonObject = nlohmann::json::object(); 
    jsonObject["readingId"] = readings[i].getReadingId();
    jsonObject["machineId"] = readings[i].getMachineId();
    jsonObject["sensorId"] = readings[i].getSensorId();
    jsonObject["sensorType"] = typeToString(readings[i].getType());
    jsonObject["value"] = readings[i].getValue();
    jsonObject["unit"] = readings[i].getUnit();
    jsonObject["timestamp"] = timestampToString(readings[i].getTimestamp());
    jsonArray.push_back(jsonObject);
}
return jsonArray.dump();
}

std::string TelemetryClient::timestampToString(std::chrono::system_clock::time_point timestamp) const{
    std::time_t time = std::chrono::system_clock::to_time_t(timestamp);
    std::tm utcTime{};
    gmtime_s(&utcTime, &time);
    std::ostringstream stream;
    stream << std::put_time(&utcTime, "%Y-%m-%dT%H:%M:%SZ");
    return stream.str();
}
