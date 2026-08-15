# STM32F446 Embedded Controller

## Problem

Small electronic/automated systems need a local interface through which an operator can monitor system parameters, control actuators, configure operating parameters, and identify faults without relying on a PC.

## Objective

Develop an STM32F446-based embedded controller that provides:

- Local OLED-based HMI
- Sensor monitoring
- Operator input through buttons/rotary encoder
- Actuator control
- Fault detection and alarms
- RTC-based event timestamps
- Persistent event storage
- UART-based diagnostic/configuration interface
- Modular bare-metal firmware

## Future Architecture

The initial implementation will use a modular bare-metal architecture.

The system will later be migrated to FreeRTOS to evaluate task-based architecture, inter-task communication, and synchronization.
