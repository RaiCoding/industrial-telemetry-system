#pragma once
#include <vector>
#include "SensorReading.hpp"
#include <cstddef>

class ReadingBuffer{
    private:
        std::vector<SensorReading> pendingReadings;
        int maxCapacity;
    public:
        ReadingBuffer(int maxCapacity);
        int getMaxCapacity() const;
        int addReadings(const std::vector<SensorReading>& readings); 
        std::vector<SensorReading> getReadings(int maxBatchSize) const;
        bool isEmpty() const;
        bool isFull() const;
        std::size_t size() const;
        void removeReadings(int numOfReadings);
};
