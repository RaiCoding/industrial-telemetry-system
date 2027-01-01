#include "../include/MachineCondition.hpp"
#include "../include/Sensor.hpp"
#include "../include/SensorType.hpp"
#include "../include/Machine.hpp"
#include <vector>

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
}



