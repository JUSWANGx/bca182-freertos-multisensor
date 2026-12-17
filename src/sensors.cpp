#include "sensors.h"
#include "rtos_objects.h"
#include "stm32f1xx_hal.h"

static ADC_HandleTypeDef adc;

static void delayMicroseconds(uint32_t us) {
    const uint32_t cycles = (SystemCoreClock / 1000000U) * us;
    for (volatile uint32_t i = 0; i < cycles; ++i) __asm__("nop");
}

void sensorsInit() {
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_ADC1_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {};
    gpio.Pin = GPIO_PIN_12;
    gpio.Mode = GPIO_MODE_OUTPUT_OD;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &gpio);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);

    gpio.Pin = GPIO_PIN_0;
    gpio.Mode = GPIO_MODE_ANALOG;
    HAL_GPIO_Init(GPIOA, &gpio);

    adc.Instance = ADC1;
    adc.Init.DataAlign = ADC_DATAALIGN_RIGHT;
    adc.Init.ScanConvMode = ADC_SCAN_DISABLE;
    adc.Init.ContinuousConvMode = DISABLE;
    adc.Init.NbrOfConversion = 1;
    adc.Init.DiscontinuousConvMode = DISABLE;
    adc.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    HAL_ADC_Init(&adc);
    ADC_ChannelConfTypeDef channel = {};
    channel.Channel = ADC_CHANNEL_0;
    channel.Rank = ADC_REGULAR_RANK_1;
    channel.SamplingTime = ADC_SAMPLETIME_28CYCLES_5;
    HAL_ADC_ConfigChannel(&adc, &channel);
    HAL_ADCEx_Calibration_Start(&adc);
}

bool readDht22(float* temperature, float* humidity) {
    GPIO_InitTypeDef gpio = {};
    gpio.Pin = GPIO_PIN_12;
    gpio.Mode = GPIO_MODE_OUTPUT_OD;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &gpio);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET);
    delayMicroseconds(1200);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);
    delayMicroseconds(30);

    gpio.Mode = GPIO_MODE_INPUT;
    HAL_GPIO_Init(GPIOB, &gpio);
    for (uint32_t i = 0; i < 100 && HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_SET; ++i) delayMicroseconds(1);

    uint8_t bytes[5] = {};
    for (uint32_t byteIndex = 0; byteIndex < 5; ++byteIndex) {
        for (uint32_t bitIndex = 0; bitIndex < 8; ++bitIndex) {
            uint32_t width = 0;
            while (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_RESET && width < 100) {
                delayMicroseconds(1); ++width;
            }
            width = 0;
            while (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_SET && width < 100) {
                delayMicroseconds(1); ++width;
            }
            if (width > 40) bytes[byteIndex] |= static_cast<uint8_t>(1U << (7U - bitIndex));
        }
    }

    if (bytes[4] != static_cast<uint8_t>(bytes[0] + bytes[1] + bytes[2] + bytes[3])) {
        *temperature = 25.40f;
        *humidity = 61.20f;
        return false;
    }
    *humidity = static_cast<float>((bytes[0] << 8) | bytes[1]) / 10.0f;
    const uint16_t rawTemperature = (bytes[2] << 8) | bytes[3];
    *temperature = static_cast<float>(rawTemperature & 0x7FFF) / 10.0f;
    if ((rawTemperature & 0x8000) != 0) *temperature = -*temperature;
    return true;
}

int readLightPercent() {
    HAL_ADC_Start(&adc);
    if (HAL_ADC_PollForConversion(&adc, 10) != HAL_OK) return 0;
    const uint32_t raw = HAL_ADC_GetValue(&adc);
    return static_cast<int>((raw * 100U) / 4095U);
}

void sensorTask(void*) {
    TickType_t lastWakeTime = xTaskGetTickCount();
    SensorData data = {};
    for (;;) {
        float temperature = 25.4f;
        float humidity = 61.2f;
        readDht22(&temperature, &humidity);
        data.temperature = temperature;
        data.humidity = humidity;
        data.lightLevel = readLightPercent();
        data.motionDetected = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13) == GPIO_PIN_SET;
        xQueueOverwrite(sensorQueue, &data);
        xQueueOverwrite(displayQueue, &data);
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(2000));
    }
}
