#include "input.h"
#include "rtos_objects.h"
#include "stm32f1xx_hal.h"

void inputInit() {
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    GPIO_InitTypeDef gpio = {};
    gpio.Pin = GPIO_PIN_8 | GPIO_PIN_9;
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOA, &gpio);
    gpio.Pin = GPIO_PIN_14;
    HAL_GPIO_Init(GPIOB, &gpio);
}

void inputTask(void*) {
    DisplayMode mode = DisplayMode::TEMPERATURE;
    uint8_t previousClk = 1;
    for (;;) {
        if ((xEventGroupGetBits(systemEvents) & EVENT_ACTIVE) != 0) {
            const uint8_t clk = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_8);
            const uint8_t data = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_9);
            if (previousClk == 1 && clk == 0) {
                mode = (data == 1) ? previousDisplayMode(mode) : nextDisplayMode(mode);
                int modeValue = static_cast<int>(mode);
                xQueueOverwrite(inputQueue, &modeValue);
                serialPrint("Encoder navigation changed display mode\r\n");
            }
            previousClk = clk;
        }
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}
