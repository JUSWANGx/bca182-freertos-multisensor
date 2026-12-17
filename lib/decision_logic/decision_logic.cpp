#include "alarm.h"
#include "input.h"
#include "system_state.h"

AlarmState evaluateTemperature(float temperature) {
    if (temperature < LOW_TEMPERATURE_LIMIT) return AlarmState::LOW_TEMPERATURE;
    if (temperature > HIGH_TEMPERATURE_LIMIT) return AlarmState::HIGH_TEMPERATURE;
    return AlarmState::NORMAL;
}

DisplayMode nextDisplayMode(DisplayMode mode) {
    switch (mode) {
        case DisplayMode::TEMPERATURE: return DisplayMode::HUMIDITY;
        case DisplayMode::HUMIDITY: return DisplayMode::LIGHT;
        case DisplayMode::LIGHT: return DisplayMode::MOTION;
        case DisplayMode::MOTION: return DisplayMode::TEMPERATURE;
    }
    return DisplayMode::TEMPERATURE;
}

DisplayMode previousDisplayMode(DisplayMode mode) {
    switch (mode) {
        case DisplayMode::TEMPERATURE: return DisplayMode::MOTION;
        case DisplayMode::HUMIDITY: return DisplayMode::TEMPERATURE;
        case DisplayMode::LIGHT: return DisplayMode::HUMIDITY;
        case DisplayMode::MOTION: return DisplayMode::LIGHT;
    }
    return DisplayMode::TEMPERATURE;
}

RoomState evaluateSystemState(RoomState current, bool motionDetected, uint32_t elapsedSeconds) {
    if (motionDetected) return RoomState::ACTIVE;
    if (current == RoomState::ACTIVE && elapsedSeconds >= 15U) return RoomState::INACTIVE;
    return current;
}
