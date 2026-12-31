#include "../include/ReadingBuffer.hpp"
#include <stdexcept>
ReadingBuffer::ReadingBuffer(int maxCapacity) 
: maxCapacity(maxCapacity){
    if (maxCapacity <= 0)
        throw std::invalid_argument("Max capacity should be greater than 0.");
}
int ReadingBuffer::getMaxCapacity() const{
    return maxCapacity;
}
int ReadingBuffer::addReadings(const std::vector<SensorReading>& readings){
    int beforeAddSize = pendingReadings.size();
    for(int i = 0; i < maxCapacity-beforeAddSize && i < readings.size(); i++){
        pendingReadings.push_back(readings[i]);
    }
    return pendingReadings.size() - beforeAddSize;
}
 std::vector<SensorReading> ReadingBuffer::getReadings(int maxBatchSize) const{
    std::vector<SensorReading> batchReadings;
    if(maxBatchSize < 0){
        throw std::invalid_argument("Max Batch Size cannot be negative.");
    } else if(maxBatchSize > pendingReadings.size()){
        maxBatchSize = pendingReadings.size();
    }  
    batchReadings.insert(batchReadings.begin(),  pendingReadings.begin(), pendingReadings.begin() + maxBatchSize);
    return batchReadings;
 }

 void ReadingBuffer::removeReadings(int numOfReadings){//numOfReadings represents the number that the backend has accepted so ofc it can't remove more readings than the buffer contains.
    if (numOfReadings < 0){
        throw std::invalid_argument("Invalid number of readings being removed: Cannot be negative.");
    }
    if(numOfReadings > pendingReadings.size()){
        throw std::out_of_range("Cannot remove more readings than the buffer contains.");
    }
    pendingReadings.erase(pendingReadings.begin(), pendingReadings.begin() + numOfReadings);
 }

bool ReadingBuffer::isEmpty() const{
    return pendingReadings.empty(); 
}
bool ReadingBuffer::isFull() const{
    return pendingReadings.size() == maxCapacity;
}
std::size_t ReadingBuffer::size() const{
    return pendingReadings.size();
}
