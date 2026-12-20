<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0b132b,100:00d1ff&height=220&section=header&text=Fast%20Line%20Follower&fontSize=50&fontColor=ffffff&animation=fadeIn&fontAlignY=36&desc=ESP32%20PID-Controlled%20Robot&descSize=20&descAlignY=58" width="100%" />

![ESP32](https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino_Framework-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![PID](https://img.shields.io/badge/Control-PID-0A66C2?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-In_Development-orange?style=for-the-badge)

**A high-speed line-following robot based on an ESP32 and PID control.**

</div>

---

## 📑 Table of Contents

- [Overview](#-overview)
- [Hardware](#-hardware)
- [Wiring Diagram](#-wiring-diagram)
- [Pin Mapping](#-pin-mapping)
- [Circuit Simulation](#-circuit-simulation)
- [System Architecture](#-system-architecture)
- [PID Control](#-pid-control)
- [Firmware](#-firmware)
- [Getting Started](#-getting-started)
- [Repository Structure](#-repository-structure)
- [Roadmap](#-roadmap)

---

## 🎯 Overview

This project focuses on developing a fast and reliable autonomous line-following robot. An **ESP32** reads an 8-channel infrared sensor array to estimate the line position, then uses a **PID controller** to calculate corrections for the left and right motors.

The project is being developed incrementally, starting with sensor reading, motor control, and PID-based steering before moving on to further performance improvements and real-track testing.

### Key Features

- ESP32-based embedded control.
- 8-channel analog IR sensor array.
- PID-based steering correction.
- TB6612FNG dual motor driver.
- Two N20 DC gear motors with encoders.
- Encoder signals captured using ESP32 interrupts.
- Fixed-period control loop running every 2 ms.
- Circuit built and tested in the Mokxi simulator.

**Project status:** In development. The current firmware implements sensor-based PID steering and motor commands. Encoder counts are collected for monitoring, but are not yet part of the PID control loop.

---

## 🔧 Hardware

| Component | Model / Specification | Purpose |
|---|---|---|
| Microcontroller | ESP32 DevKit | Reads sensors and runs the control algorithm |
| Line sensors | 8-channel analog IR array | Detects the line and estimates its position |
| Motor driver | TB6612FNG | Controls the two DC motors |
| Motors | 2 × N20 DC gear motors with encoders | Drives the robot |
| Encoders | Left and right quadrature encoder signals | Provides wheel movement counts |
| Battery | 2S LiPo, 7.4 V nominal | Main power source |
| Voltage regulator | MP1584 buck converter | Steps the battery voltage down to 5 V for the ESP32 |
| Capacitor | 470 µF (planned for the real robot) | Smooths the motor supply, placed between TB6612 VM and GND |
| Prototyping | Breadboard | Used for the simulation setup |

---

## 🔌 Wiring Diagram

The diagram below summarizes the hardware connections, including the ESP32 GPIO assignments, motor driver control signals, sensor outputs, encoder signals, and power distribution.

<p align="center">
  <img src="./assets/wiring-diagram.png" alt="ESP32 line follower wiring diagram" width="100%">
</p>

**Power summary**

- The battery **+** feeds the buck converter input and the TB6612 **VM** pin (motor power).
- The buck converter output (5 V) feeds the ESP32 **VIN** pin. The ESP32 creates its own 3.3 V.
- The sensors, the TB6612 logic supply (**VCC**), and the encoders are powered from the ESP32 **3V3** pin.
- All grounds are connected together.

**Important:** The GPIO numbers shown in the diagram correspond to the pin assignments used in the firmware. Check the wiring against your actual hardware before powering the robot.

---

## 📍 Pin Mapping

| Function | ESP32 GPIO |
|---|---|
| IR sensors 1 to 8 (left to right) | 13, 14, 32, 33, 34, 35, 36, 39 |
| Left motor: PWMA / AIN1 / AIN2 | 25 / 26 / 27 |
| Right motor: PWMB / BIN1 / BIN2 | 4 / 21 / 22 |
| Motor driver standby (STBY) | 23 |
| Left encoder A / B | 16 / 17 |
| Right encoder A / B | 18 / 19 |

**Notes**

- GPIO 34, 35, 36, and 39 are input-only pins, which is fine for the sensors.
- GPIO 13 and 14 are ADC2 pins. ADC2 cannot be used while Wi-Fi is active, and this firmware does not use Wi-Fi.

---

## 🧪 Circuit Simulation

The circuit was assembled in the **Mokxi** browser simulator to verify the connections and the firmware logic before moving to the physical prototype.

<p align="center">
  <img src="./assets/mokxi-circuit-simulation.webp" alt="Line follower circuit in the Mokxi simulator" width="100%">
</p>

- **Simulator:** [Mokxi](https://mokxi.com)
- **Simulation image:** [`assets/mokxi-circuit-simulation.webp`](./assets/mokxi-circuit-simulation.webp)
- **Project file:** [`simulation/line_follower.mokxi.json`](simulation/line_follower.mokxi.json). Open it in Mokxi with *Open JSON or SPICE...*

The simulation checks the sensor reading, line-position calculation, PID output, motor driver commands, and encoder counting. It does not replace tests on the real robot: motor behavior, wheel grip, weight, and final PID tuning need the physical hardware. More details are in [`simulation/README.md`](simulation/README.md).

---

## 🧠 System Architecture

```mermaid
flowchart LR
    A[8-channel IR sensor array] --> B[ESP32]
    B --> C[Line position and error calculation]
    C --> D[PID controller]
    D --> E[TB6612FNG motor driver]
    E --> F[Left N20 motor]
    E --> G[Right N20 motor]
    F --> H[Robot movement]
    G --> H
    H --> A
```

The sensor array provides the line-position estimate. The ESP32 calculates the error relative to the desired center position, and the PID controller converts that error into a steering correction for the motors.

---

## 📐 PID Control

The firmware assigns each sensor a position weight:

```cpp
const int weights[8] = {-7, -5, -3, -1, 1, 3, 5, 7};
```

The weighted sensor readings are used to estimate the line position. The target position is the center of the array, represented by zero. If the line is lost, the position jumps to ±9 so the robot keeps turning toward the side where it last saw the line.

The controller calculates:

```text
correction = Kp × error
           + Ki × integral
           + Kd × derivative
```

The correction is applied differentially:

```text
leftSpeed  = baseSpeed + correction
rightSpeed = baseSpeed - correction
```

| Term | Function |
|---|---|
| **Kp** | Responds to the current line-position error |
| **Ki** | Accumulates error over time to address persistent offset |
| **Kd** | Responds to changes in error to help reduce oscillation |

### Current Starting Parameters

| Parameter | Current value |
|---|---:|
| `Kp` | 10 |
| `Ki` | 0 |
| `Kd` | 8 |
| `baseSpeed` | 150 |
| Control-loop period | 2 ms (500 Hz) |
| PWM frequency | 20 kHz |
| PWM resolution | 8-bit |

These are the current firmware values, not guaranteed final tuning values. They should be tuned and validated on the actual robot and track.

---

## 💻 Firmware

The ESP32 firmware is written in **C++ using the Arduino framework**.

The main source file is:

[`firmware/line_follower/line_follower.ino`](firmware/line_follower/line_follower.ino)

### Main Firmware Tasks

1. Read the eight analog IR sensor channels.
2. Normalize sensor readings and filter small values.
3. Calculate the weighted line position.
4. Calculate the PID correction.
5. Set the direction and PWM speed of each motor through the TB6612FNG.
6. Count encoder pulses using interrupt routines.
7. Print position, motor commands, and encoder counts to the Serial Monitor.

### Configuration

- `LINE_IS_HIGH`: set to `false` if your sensor array gives low values on the line.
- If a motor spins in the wrong direction, swap its two motor wires.

### Encoder Status

The left and right encoder channels are configured and their pulse counts are updated through interrupts. At this stage, the counts are printed for monitoring; they are **not yet used for closed-loop wheel-speed control or PID steering**.

---

## 🚀 Getting Started

### 1. Requirements

- Arduino IDE (or another Arduino-compatible environment such as PlatformIO).
- **Arduino-ESP32 core 3.x** (the firmware uses `ledcAttach`, which does not exist in core 2.x).
- ESP32 DevKit.
- Required hardware listed in the [Hardware](#-hardware) section.

### 2. Open the Firmware

1. Clone or download this repository.
2. Open `firmware/line_follower/line_follower.ino` in the Arduino IDE.
3. Select **ESP32 Dev Module** and the correct serial port.
4. Verify the GPIO connections match the wiring diagram.
5. Upload the firmware to the ESP32. If the upload stays on "Connecting...", hold the **BOOT** button on the board.

### 3. Monitor the Robot

Open the Serial Monitor at **115200 baud** to view the estimated line position, motor commands, and encoder counts.

---

## 📁 Repository Structure

```text
Fast-Line-Follower-PID/
├── assets/
│   ├── wiring-diagram.png
│   └── mokxi-circuit-simulation.webp
├── firmware/
│   └── line_follower/
│       └── line_follower.ino
├── simulation/
│   ├── README.md
│   └── line_follower.mokxi.json
└── README.md
```

---

## 🗺️ Roadmap

- [x] Select the main controller and hardware architecture.
- [x] Set up the 8-channel sensor reading.
- [x] Implement weighted line-position calculation.
- [x] Implement PID-based steering correction.
- [x] Implement TB6612FNG motor control.
- [x] Add encoder pulse counting.
- [x] Simulate the circuit and firmware in Mokxi.
- [x] Tune PID parameters on the physical robot.
- [x] Validate performance on different track layouts.
- [x] Add encoder-based wheel-speed control.
- [x] Implement adaptive speed control for straights and curves.
- [ ] Record and publish a real-robot demonstration.

---

## 👤 Author

**Ouelaa Mohamed Said**  
Electronics Student | Robotics & Embedded Systems

- GitHub: [@ouelaamohamed1-lab](https://github.com/ouelaamohamed1-lab)
