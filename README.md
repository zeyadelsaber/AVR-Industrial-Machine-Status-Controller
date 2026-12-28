# Industrial Machine Status Controller

![Embedded C](https://img.shields.io/badge/Language-Embedded_C-blue)
![ATmega32](https://img.shields.io/badge/MCU-ATmega32-red)
![Proteus](https://img.shields.io/badge/Simulation-Proteus-green)
![Build](https://img.shields.io/badge/Build-Passing-brightgreen)

## Project Overview

A register-level embedded firmware project implementing an industrial machine status controller on an ATmega32 microcontroller.

The project demonstrates modular firmware architecture, interrupt-driven timekeeping, non-blocking task scheduling, finite-state machine design, software debouncing, fault management, and SRAM optimization.

## Key Achievements

- 66% reduction in static SRAM consumption.
- Custom MCAL and HAL drivers.
- Non-blocking execution without blocking delays.
- Interrupt-driven 1 ms system time.
- Independent button debouncing.
- Fault event latching and manual fault recovery.
- Successful Proteus simulation.
- Zero compilation errors and warnings.

## System Architecture

| Layer | Responsibility |
|---|---|
| APP | Application logic, FSM and task scheduling |
| HAL | Button debouncing and hardware abstraction |
| MCAL | Register-level GPIO and Timer1 drivers |
| SERV | Common data types and utilities |

## Finite-State Machine
### FSM State Transition Diagram

![Industrial Machine FSM](Simulation/FSM_Diagram_Updated.png)

| State | Output |
|---|---|
| IDLE | All machine status LEDs OFF |
| RUNNING | Green LED ON |
| WARNING | Green LED ON, yellow LED blinking |
| FAULT | Red LED ON |

The controller enters WARNING after 10 seconds of continuous operation.

FAULT has the highest event priority. Recovery requires fault clearance and a RESET event.

An independent blue heartbeat LED indicates firmware activity.

## Timing Configuration

| Task | Interval |
|---|---:|
| Input sampling | 5 ms |
| FSM evaluation | 10 ms |
| Button debounce | 20 ms |
| Warning LED toggle | 250 ms |
| Heartbeat LED toggle | 500 ms |

## Memory Optimization

The original button driver allocated state storage for all 32 GPIO pins.

A configurable pin-mapping mechanism was introduced to allocate storage only for the required buttons while preserving driver reusability.

| Resource | Before optimization | Final firmware |
|---|---:|---:|
| Flash | 6,472 B | 6,568 B |
| Static SRAM | 256 B | 87 B |
| SRAM utilization | 12.5% | 4.2% |

**Final static SRAM reduction: 66%.**

## Development Environment

- Microcontroller: ATmega32
- Clock frequency: 8 MHz
- Language: Embedded C
- IDE: Eclipse
- Compiler: AVR-GCC
- Simulation: Proteus ISIS

## Repository Structure

    APP/          Application and state machine
    HAL/          Hardware abstraction drivers
    MCAL/         Microcontroller drivers
    SERV/         Common data types
    Simulation/   Proteus project and firmware

## Simulation

![Proteus Simulation](Simulation/Schematic.png)

## Verification Status

- Compilation: Passed
- Linking: Passed
- Proteus simulation: Successfully demonstrated
- Physical hardware testing: Pending

This project is an educational firmware implementation, not a certified industrial safety controller. Polling may miss fault pulses occurring entirely between input samples.

## Author

**Zeyad Elsaber**

Mechatronics Engineering | Embedded Firmware Development
