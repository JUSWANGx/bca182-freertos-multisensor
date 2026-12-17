# BCA182 Real-Time Multisensor Room Monitoring System

## Project Overview

This project implements an STM32F103 Blue Pill room-monitoring system with STM32 HAL drivers and native FreeRTOS APIs. It monitors temperature, humidity, relative light level, and motion and provides OLED navigation and temperature alarm control.

## Features

- FreeRTOS SensorTask using `vTaskDelayUntil()` for two-second sampling
- DHT22 temperature/humidity acquisition
- LDR ADC measurement reported as relative 0-100%
- OLED display owned by DisplayTask
- Rotary encoder navigation through four display modes
- PIR motion monitoring and ACTIVE/INACTIVE state machine
- 18 C / 30 C temperature alarm thresholds
- Sensor and mode queues, serial mutex, and system event group

## Learning Objectives

The project demonstrates STM32Cube PlatformIO development, Wokwi simulation, HAL peripheral access, FreeRTOS scheduling and synchronization, hardware-independent unit tests, static analysis, and incremental Git documentation.

## System Architecture

```text
DHT22 + LDR -> SensorTask -> sensorQueue -> DisplayTask / AlarmTask
PIR -> MotionTask -> motionQueue -> StateTask -> event group
Rotary encoder -> InputTask -> display mode queue -> DisplayTask
OLED <- DisplayTask
Buzzer <- AlarmTask
```

## FreeRTOS Architecture

| Task | Responsibility | Priority | Trigger / period | IPC | Typical block |
|---|---|---:|---|---|---|
| MotionTask | PIR activity | 3 | 250 ms | Queue/event group | Delay |
| InputTask | Encoder navigation | 3 | 5 ms | Queue | Delay |
| SensorTask | DHT22 and LDR | 2 | 2 s | Queue | vTaskDelayUntil |
| StateTask | ACTIVE/INACTIVE state | 2 | 1 s/250 ms | Queue/event group | Queue/delay |
| AlarmTask | Evaluate temperature | 2 | Sensor update | Queue/event group | Queue receive |
| DisplayTask | OLED owner | 1 | Sensor/update events | Queue | Queue receive |

## Hardware / Simulated Components

- STM32 Blue Pill: STM32F103C8T6
- DHT22: PB12
- LDR: PA0/ADC1 channel 0
- PIR: PB13
- Rotary encoder: PA8 CLK, PA9 DT, PB14 switch
- SSD1306: I2C1 PB6 SCL / PB7 SDA
- Buzzer: PB15
- USART2: PA2 TX / PA3 RX, 115200 baud

## Pin Configuration

The complete wiring is defined in `diagram.json`.

## Inter-Task Communication

- `sensorQueue`: latest `SensorData` copy
- `displayQueue`: sensor snapshots for OLED rendering
- `motionQueue`: latest PIR state
- `inputQueue`: encoder-selected display mode
- `serialMutex`: protects UART diagnostic writes
- `systemEvents`: ACTIVE, MOTION, and ALARM event bits

## State Machine

```text
ACTIVE -- inactivity timeout (15 s) --> INACTIVE
INACTIVE -- PIR motion detected --> ACTIVE
ACTIVE -- PIR motion detected --> reset inactivity timer
```

INACTIVE mode clears the OLED and leaves PIR monitoring active. Motion restores ACTIVE immediately.

## Repository Structure

```text
include/
src/
lib/decision_logic/
test/
docs/
platformio.ini
diagram.json
wokwi.toml
README.md
```

## Getting Started

Install Git, Python, PlatformIO Core, and a C/C++ compiler for native tests.

```powershell
git clone https://github.com/YOUR_USERNAME/bca182-freertos-multisensor.git
cd bca182-freertos-multisensor
pio run
pio test
pio check
```

## Building the Project

```powershell
pio run -e bluepill_f103c8
```

The environment uses `platform = ststm32`, `board = bluepill_f103c8`, and `framework = stm32cube`.

## Running the Wokwi Simulation

1. Open the project folder in VS Code.
2. Build `firmware.elf`.
3. Open `diagram.json` in Wokwi.
4. Start the simulator and inspect the serial monitor.

## Unit Testing

`pio test -e native` runs 13 hardware-independent tests:

- 5 temperature-alarm boundary tests
- 4 display-navigation tests
- 4 ACTIVE/INACTIVE state tests

## Static Code Analysis

```powershell
pio check -e bluepill_f103c8
```

## Functional Verification

The academic report in `docs/laboratory-report.html` contains FT-01 through FT-10. Replace each `[record observation]` field only after observing the Wokwi run.

## Engineering Decisions

Sensor sampling uses `vTaskDelayUntil()` to maintain a fixed reference wake time. Display ownership is centralized in DisplayTask. The mutex protects complete UART diagnostic writes. Event bits communicate ACTIVE, MOTION, and ALARM conditions.

## Limitations

- The LDR result is relative ADC percentage, not calibrated lux.
- DHT22 timing and I2C behavior depend on Wokwi timing accuracy.
- OLED text rendering is intentionally small.

## Future Improvements

- Add interrupt-driven rotary encoder decoding
- Add DMA or calibrated sensor conversion
- Add I2C reconnection recovery
- Increase stack-usage and heap monitoring

## References and Acknowledgments

- STM32CubeF1 HAL and bundled FreeRTOS distribution
- PlatformIO STM32 platform
- Wokwi STM32 and peripheral documentation
- Laboratory instructions prepared by Asst. Prof. Paul Rodolf P. Castor, M.Sc.
