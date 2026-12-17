#include "system_state.h"
#include "motion.h"
#include "rtos_objects.h"

static constexpr uint32_t INACTIVITY_TIMEOUT_SECONDS = 15;

void systemStateInit() {}

void systemStateTask(void*) {
    RoomState state = RoomState::ACTIVE;
    uint32_t activeSeconds = 0;
    for (;;) {
        bool motion = false;
        if (xQueueReceive(motionQueue, &motion, pdMS_TO_TICKS(1000)) == pdTRUE) {
            const RoomState next = evaluateSystemState(state, motion, activeSeconds);
            if (motion) activeSeconds = 0;
            state = next;
        } else {
            ++activeSeconds;
            state = evaluateSystemState(state, false, activeSeconds);
        }

        if (state == RoomState::ACTIVE) xEventGroupSetBits(systemEvents, EVENT_ACTIVE);
        else xEventGroupClearBits(systemEvents, EVENT_ACTIVE);
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
