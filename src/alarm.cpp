#include "alarm.h"
#include "sensors.h"
#include "rtos_objects.h"
#include "stm32f1xx_hal.h"

static GPIO_TypeDef* buzzerPort = GPIOB;
static const uint16_t buzzerPin = GPIO_PIN_15;

void alarmInit() {
    __HAL_RCC_GPIOB_CLK_ENABLE();
    GPIO_InitTypeDef gpio = {};
    gpio.Pin = buzzerPin;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(buzzerPort, &gpio);
    HAL_GPIO_WritePin(buzzerPort, buzzerPin, GPIO_PIN_RESET);
}

void alarmTask(void*) {
    SensorData data = {};
    for (;;) {
        if (xQueueReceive(sensorQueue, &data, portMAX_DELAY) == pdTRUE) {
            const AlarmState state = evaluateTemperature(data.temperature);
            const bool alarmActive = state != AlarmState::NORMAL &&
                                     ((xEventGroupGetBits(systemEvents) & EVENT_ACTIVE) != 0);
            HAL_GPIO_WritePin(buzzerPort, buzzerPin,
                              alarmActive ? GPIO_PIN_SET : GPIO_PIN_RESET);
            if (alarmActive) xEventGroupSetBits(systemEvents, EVENT_ALARM);
            else xEventGroupClearBits(systemEvents, EVENT_ALARM);
        }
    }
}
