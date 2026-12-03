# STM32 Fan Controller

A bare-metal embedded fan controller built around the **STM32F103C8T6** microcontroller. The system is designed to regulate DC fan speed through temperature-based automatic control and user-operated manual control.

**Development status:** In Progress

---

## Project Overview

The objective of this project is to develop a temperature-based DC fan controller using low-level C programming and direct manipulation of STM32 peripheral registers.

The controller will feature three operating modes: OFF, MANUAL, and AUTO. In MANUAL mode, the user will adjust fan speed using a potentiometer. In AUTO mode, fan speed will be regulated according to temperature measurements from a sensor.

The firmware will use the STM32's built-in peripherals, including the ADC, timers, GPIO, and USART, with interrupt-driven operation where appropriate.

## System Architecture

The diagram below shows the planned components, power connections, and control flow.

<p align="center">
  <img src="docs/system-architecture.svg" alt="Planned system architecture of the STM32 fan controller" width="850">
</p>

<p align="center"><em>Conceptual design of the prototype. Individual circuit components and wiring details are not shown.</em></p>

## Operating Modes

| Mode | Description |
|---|---|
| **OFF** | Disables fan operation. |
| **MANUAL** | Allows the user to adjust fan speed using a potentiometer. |
| **AUTO** | Automatically adjusts fan speed based on measured temperature. |

A finite state machine (FSM) will manage transitions between operating modes and coordinate the corresponding control behavior.

## Planned Features

- Three operating modes: OFF, MANUAL, and AUTO.
- Analog temperature measurement using the ADC.
- Manual fan-speed adjustment through a potentiometer.
- Automatic temperature-based fan-speed regulation.
- Timer-triggered periodic ADC conversions.
- Interrupt-driven firmware operation.
- PWM-based fan-speed control.
- UART communication for PC monitoring and configuration.

## Firmware Architecture

The firmware is being developed using direct register manipulation to understand and configure the STM32's internal peripherals without relying on high-level peripheral abstraction libraries.

The main peripherals involved are:

- **RCC:** Peripheral clock configuration and clock distribution.
- **GPIO:** Digital input and output configuration.
- **ADC:** Analog signal acquisition from the temperature sensor and potentiometer.
- **Timers:** Periodic event generation and PWM output for fan-speed control.
- **USART:** UART communication with the PC.
- **NVIC:** Interrupt enabling and prioritization.

The control logic will coordinate sensor readings, operating modes, and fan output behavior.

## Development Environment

- **Language:** C
- **Microcontroller:** STM32F103C8T6
- **Framework:** STM32Cube through PlatformIO (peripherals are configured by direct register access)
- **IDE:** Visual Studio Code
- **Build System:** PlatformIO
- **Programmer / Debugger:** ST-Link
- **Version Control:** Git / GitHub

---

*This project is being developed incrementally, with an emphasis on understanding microcontroller architecture, peripheral configuration, interrupt handling, and embedded firmware design.*
