#include "stm32f1xx_hal.h"
#include "FreeRTOS.h"
#include "task.h"

#include "rtos_objects.h"
#include "sensors.h"
#include "display.h"
#include "input.h"
#include "alarm.h"
#include "motion.h"
#include "system_state.h"

UART_HandleTypeDef huart2;

static void systemClockConfig() {
    RCC_OscInitTypeDef osc = {};
    osc.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    osc.HSIState = RCC_HSI_ON;
    osc.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    osc.PLL.PLLState = RCC_PLL_ON;
    osc.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
    osc.PLL.PLLMUL = RCC_PLL_MUL16;
    HAL_RCC_OscConfig(&osc);

    RCC_ClkInitTypeDef clk = {};
    clk.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    clk.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    clk.AHBCLKDivider = RCC_SYSCLK_DIV1;
    clk.APB1CLKDivider = RCC_HCLK_DIV2;
    clk.APB2CLKDivider = RCC_HCLK_DIV1;
    HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_2);
}

static void uartInit() {
    __HAL_RCC_USART2_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    GPIO_InitTypeDef gpio = {};
    gpio.Pin = GPIO_PIN_2;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &gpio);
    gpio.Pin = GPIO_PIN_3;
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &gpio);

    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    HAL_UART_Init(&huart2);
}

void app_main();

int main(void) {
    HAL_Init();
    systemClockConfig();
    uartInit();
    app_main();
    for (;;) {}
}

void app_main() {
    serialPrint("BCA182 FreeRTOS Multisensor\r\n");
    serialPrint("System starting...\r\n");

    rtosObjectsInit();
    sensorsInit();
    displayInit();
    inputInit();
    alarmInit();
    motionInit();
    systemStateInit();

    xTaskCreate(sensorTask, "SensorTask", 256, nullptr, 2, nullptr);
    xTaskCreate(motionTask, "MotionTask", 128, nullptr, 3, nullptr);
    xTaskCreate(inputTask, "InputTask", 128, nullptr, 3, nullptr);
    xTaskCreate(systemStateTask, "StateTask", 192, nullptr, 2, nullptr);
    xTaskCreate(alarmTask, "AlarmTask", 192, nullptr, 2, nullptr);
    xTaskCreate(displayTask, "DisplayTask", 256, nullptr, 1, nullptr);

    vTaskStartScheduler();
}
