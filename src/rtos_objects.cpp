#include "rtos_objects.h"
#include "stm32f1xx_hal.h"
#include <stdio.h>
#include <string.h>

QueueHandle_t sensorQueue;
QueueHandle_t displayQueue;
QueueHandle_t motionQueue;
QueueHandle_t inputQueue;
SemaphoreHandle_t serialMutex;
EventGroupHandle_t systemEvents;

void rtosObjectsInit() {
    sensorQueue = xQueueCreate(5, sizeof(struct SensorData));
    displayQueue = xQueueCreate(5, sizeof(struct SensorData));
    motionQueue = xQueueCreate(5, sizeof(bool));
    inputQueue = xQueueCreate(5, sizeof(int));
    serialMutex = xSemaphoreCreateMutex();
    systemEvents = xEventGroupCreate();
}

void serialPrint(const char* text) {
    if (serialMutex != nullptr && xSemaphoreTake(serialMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        for (const char* p = text; *p != '\0'; ++p) {
            while (__HAL_UART_GET_FLAG(&huart2, UART_FLAG_TXE) == RESET) {}
            huart2.Instance->DR = static_cast<uint16_t>(*p);
        }
        xSemaphoreGive(serialMutex);
    }
}
