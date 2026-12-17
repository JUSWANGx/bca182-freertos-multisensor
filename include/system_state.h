#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H

#include <stdint.h>

enum class RoomState {
    ACTIVE,
    INACTIVE
};

RoomState evaluateSystemState(RoomState current, bool motionDetected, uint32_t elapsedSeconds);
void systemStateTask(void* parameters);
void systemStateInit();

#endif
