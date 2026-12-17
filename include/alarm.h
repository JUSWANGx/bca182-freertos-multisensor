#ifndef ALARM_H
#define ALARM_H

enum class AlarmState {
    NORMAL,
    LOW_TEMPERATURE,
    HIGH_TEMPERATURE
};

constexpr float LOW_TEMPERATURE_LIMIT = 18.0f;
constexpr float HIGH_TEMPERATURE_LIMIT = 30.0f;

AlarmState evaluateTemperature(float temperature);
void alarmTask(void* parameters);
void alarmInit();

#endif
