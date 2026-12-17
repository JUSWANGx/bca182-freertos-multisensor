#ifndef RTOS_OBJECTS_H
#define RTOS_OBJECTS_H

#include "FreeRTOS.h"
#include "queue.h"
#include "semphr.h"
#include "event_groups.h"
#include "stm32f1xx_hal.h"
#include "sensors.h"

#define EVENT_ACTIVE  (1U << 0)
#define EVENT_MOTION  (1U << 1)
#define EVENT_ALARM   (1U << 2)

extern QueueHandle_t sensorQueue;
extern QueueHandle_t displayQueue;
extern QueueHandle_t motionQueue;
extern QueueHandle_t inputQueue;
extern SemaphoreHandle_t serialMutex;
extern EventGroupHandle_t systemEvents;
extern UART_HandleTypeDef huart2;

void rtosObjectsInit();
void serialPrint(const char* text);

#endif
