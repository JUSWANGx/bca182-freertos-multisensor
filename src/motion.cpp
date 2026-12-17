#include "motion.h"
#include "rtos_objects.h"
#include "stm32f1xx_hal.h"

void motionInit() {
    __HAL_RCC_GPIOB_CLK_ENABLE();
    GPIO_InitTypeDef gpio = {};
    gpio.Pin = GPIO_PIN_13;
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOB, &gpio);
}

void motionTask(void*) {
    for (;;) {
        bool motion = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13) == GPIO_PIN_SET;
        xQueueOverwrite(motionQueue, &motion);
        if (motion) xEventGroupSetBits(systemEvents, EVENT_MOTION);
        else xEventGroupClearBits(systemEvents, EVENT_MOTION);
        vTaskDelay(pdMS_TO_TICKS(250));
    }
}
