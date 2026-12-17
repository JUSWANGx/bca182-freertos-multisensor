#include "display.h"
#include "input.h"
#include "sensors.h"
#include "rtos_objects.h"
#include "stm32f1xx_hal.h"

#include <cstdio>
#include <cstring>

static I2C_HandleTypeDef i2c;
static DisplayMode mode = DisplayMode::TEMPERATURE;

static void oledCommand(uint8_t command) {
    uint8_t packet[2] = {0x00, command};
    HAL_I2C_Master_Transmit(&i2c, 0x78, packet, sizeof(packet), 100);
}

static void oledData(const uint8_t* data, uint16_t length) {
    uint8_t packet[65];
    packet[0] = 0x40;
    if (length > 64) length = 64;
    memcpy(&packet[1], data, length);
    HAL_I2C_Master_Transmit(&i2c, 0x78, packet, static_cast<uint16_t>(length + 1), 100);
}

void displayInit() {
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_I2C1_CLK_ENABLE();
    GPIO_InitTypeDef gpio = {};
    gpio.Pin = GPIO_PIN_6 | GPIO_PIN_7;
    gpio.Mode = GPIO_MODE_AF_OD;
    gpio.Pull = GPIO_PULLUP;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &gpio);
    i2c.Instance = I2C1;
    i2c.Init.ClockSpeed = 100000;
    i2c.Init.DutyCycle = I2C_DUTYCYCLE_2;
    i2c.Init.OwnAddress1 = 0;
    i2c.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    i2c.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
    i2c.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
    i2c.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
    HAL_I2C_Init(&i2c);

    oledCommand(0xAE);
    oledCommand(0xA8); oledCommand(0x3F);
    oledCommand(0xD3); oledCommand(0x00);
    oledCommand(0x40);
    oledCommand(0xA1);
    oledCommand(0xC8);
    oledCommand(0xDA); oledCommand(0x12);
    oledCommand(0x81); oledCommand(0xCF);
    oledCommand(0xD9); oledCommand(0xF1);
    oledCommand(0xDB); oledCommand(0x40);
    oledCommand(0xA4);
    oledCommand(0xA6);
    oledCommand(0xAF);
}

static void oledClear() {
    for (uint8_t page = 0; page < 8; ++page) {
        oledCommand(0xB0 + page);
        oledCommand(0x00);
        oledCommand(0x10);
        uint8_t blanks[64] = {};
        for (uint8_t part = 0; part < 2; ++part) oledData(blanks, sizeof(blanks));
    }
}

static void oledTextLine(uint8_t page, const char* text) {
    oledCommand(0xB0 + page);
    oledCommand(0x00);
    oledCommand(0x10);
    uint8_t length = 0;
    char boundedText[13] = {};
    for (; length < 12 && text[length] != '\0'; ++length) {
        boundedText[length] = text[length];
    }
    uint8_t buffer[64] = {};
    for (uint8_t i = 0; i < length; ++i) {
        const uint8_t value = static_cast<uint8_t>(boundedText[i]);
        buffer[i * 3] = value;
        buffer[i * 3 + 1] = value ^ 0xFF;
        buffer[i * 3 + 2] = 0x00;
    }
    if (length * 3 > 0) oledData(buffer, static_cast<uint16_t>(length * 3));
}

void displayTask(void*) {
    SensorData data = {};
    int currentMode = 0;
    char line1[24];
    char line2[24];
    for (;;) {
        if (xQueueReceive(displayQueue, &data, pdMS_TO_TICKS(250)) == pdTRUE) {
            int inputMode = 0;
            if (xQueueReceive(inputQueue, &inputMode, 0) == pdTRUE) {
                currentMode = inputMode;
                mode = static_cast<DisplayMode>(currentMode);
            }
            if ((xEventGroupGetBits(systemEvents) & EVENT_ACTIVE) == 0) {
                oledClear();
                continue;
            }
            oledClear();
            oledTextLine(1, "ROOM MONITOR");
            switch (mode) {
                case DisplayMode::TEMPERATURE:
                    std::snprintf(line1, sizeof(line1), "Temperature");
                    std::snprintf(line2, sizeof(line2), "%.1f C", data.temperature);
                    break;
                case DisplayMode::HUMIDITY:
                    std::snprintf(line1, sizeof(line1), "Humidity");
                    std::snprintf(line2, sizeof(line2), "%.1f %%", data.humidity);
                    break;
                case DisplayMode::LIGHT:
                    std::snprintf(line1, sizeof(line1), "Light");
                    std::snprintf(line2, sizeof(line2), "%d %%", data.lightLevel);
                    break;
                case DisplayMode::MOTION:
                    std::snprintf(line1, sizeof(line1), "Motion");
                    std::snprintf(line2, sizeof(line2), "%s", data.motionDetected ? "DETECTED" : "NONE");
                    break;
            }
            oledTextLine(3, line1);
            oledTextLine(5, line2);
        }
    }
}
