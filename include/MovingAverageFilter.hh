#ifndef MOVING_AVERAGE_FILTER_H
#define MOVING_AVERAGE_FILTER_H

template <typename T, int num_readings>
class MovingAverageFilter {
public: 
    MovingAverageFilter();
    T calculate(T new_reading);
    T getAverage();
private:
    T readings[num_readings];
    int readIndex = 0;
    T total = 0;
    T average = 0;
};

template <typename T, int num_readings>
MovingAverageFilter<T, num_readings>::MovingAverageFilter() {
    for (int i = 0; i < num_readings; i++) {
        readings[i] = 0;
    }
}

template <typename T, int num_readings>
T MovingAverageFilter<T, num_readings>::calculate(T new_reading) {
    total -= readings[readIndex]; // Subtract the oldest reading
    readings[readIndex] = new_reading; // Store the new reading
    total += new_reading; // Add the new reading to the total
    readIndex = (readIndex + 1) % num_readings; // Advance to the next position in the array
    average = total / num_readings; // Calculate the average
    return average;
}

template <typename T, int num_readings>
T MovingAverageFilter<T, num_readings>::getAverage() {
    return average;
}


#endif