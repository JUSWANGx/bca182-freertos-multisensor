#ifndef SENSORS_H
#define SENSORS_H

#include <stdbool.h>

struct SensorData {
    float temperature;
    float humidity;
    int lightLevel;
    bool motionDetected;
};

void sensorsInit();
bool readDht22(float* temperature, float* humidity);
int readLightPercent();
void sensorTask(void* parameters);

#endif
