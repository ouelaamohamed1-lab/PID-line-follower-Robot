&#x20;\<div align="center">

\<img src="[https://capsule-render.vercel.app/api?type=waving&color=0:0b132b,100:00d1ff&height=220&section=header&text=Fast%20Line%20Follower&fontSize=50&fontColor=ffffff&animation=fadeIn&fontAlignY=36&desc=ESP32%20PID-Controlled%20Competition%20Robot&descSize=20&descAlignY=58](https://capsule-render.vercel.app/api?type=waving\&color=0:0b132b,100:00d1ff\&height=220\&section=header\&text=Fast%20Line%20Follower\&fontSize=50\&fontColor=ffffff\&animation=fadeIn\&fontAlignY=36\&desc=ESP32%20PID-Controlled%20Competition%20Robot\&descSize=20\&descAlignY=58)" width="100%" />




\


**A high-speed autonomous line follower built around ESP32 and PID control.**

\</div>

---

## 📑 Table of Contents

- [Overview](#-overview)
- [Hardware](#-hardware)
- [Wiring Diagram](#-wiring-diagram)
- [Circuit Simulation](#-circuit-simulation)
- [System Architecture](#-system-architecture)
- [PID Control](#-pid-control)
- [Firmware](#-firmware)
- [PID Tuning](#-pid-tuning)
- [Getting Started](#-getting-started)
- [Roadmap](#-roadmap)

---

## 🎯 Overview

This project focuses on developing a fast and reliable autonomous line-following robot designed for robotics competitions.

The robot uses an **ESP32** to process readings from an 8-channel infrared sensor array and estimate the position of the line. A PID controller then calculates corrections to adjust the speed of the two motors, allowing the robot to follow the track accurately.

### Key Features

- ESP32-based embedded control.
- 8-channel analog IR sensor array.
- PID-based steering correction.
- TB6612FNG dual motor driver.
- Two N20 DC gear motors.
- Encoder pulse counting using ESP32 interrupts.
- Fixed-period control loop.
- Circuit designed and simulated using MOKI.

**Current status:** In development. The current firmware implements sensor-based PID steering and motor control. Encoder readings are collected for monitoring but are not yet integrated into closed-loop speed control.

---

## 🔧 Hardware

| Component         | Model                 | Purpose                   |
| ----------------- | --------------------- | ------------------------- |
| Microcontroller   | ESP32 DevKit          | Main controller           |
| Sensors           | 8-channel IR array    | Line detection            |
| Motor driver      | TB6612FNG             | Motor control             |
| Motors            | 2 × N20 DC motors     | Robot movement            |
| Encoders          | Quadrature encoders   | Wheel movement monitoring |
| Battery           | 2S LiPo (7.4V)        | Power supply              |
| Voltage regulator | MP1584 buck converter | Voltage regulation        |
| Breadboard        | Simulation only       | Circuit prototyping       |

---

## 🔌 Wiring Diagram

The following diagram illustrates the electrical connections between the ESP32, motor driver, sensors, encoders, motors, and power supply.

\<p align="center">
&#x20; \<img src="assets/wiring-diagram.webp" width="100%" alt="ESP32 line follower wiring diagram">
\</p>

The diagram includes the GPIO assignments used in the firmware, along with the power distribution and signal connections.

---

## 🧪 Circuit Simulation

The circuit was designed and assembled in the **MOKI simulator** to visualize the connections before implementing the physical robot.

\<p align="center">
&#x20; \<img src="assets/moki-circuit-simulation.webp" width="100%" alt="Fast line follower MOKI circuit simulation">
\</p>

The simulation includes the ESP32, TB6612FNG motor driver, IR sensor array, power regulation, and motor connections.

**Simulator:** MOKI

The original simulation project file will be provided in the `simulation/` directory so the circuit can be opened and explored.

---

## 🧠 System Architecture

```mermaid
flowchart LR
    A[8-Channel IR Array] --> B[ESP32]
    B --> C[Line Position Calculation]
    C --> D[PID Controller]
    D --> E[TB6612FNG]
    E --> F[Left N20 Motor]
    E --> G[Right N20 Motor]
    F --> H[Robot Movement]
    G --> H
    H --> A
```

The control system continuously reads the sensor array, calculates the line-position error, and adjusts the motor speeds accordingly.

---

## 📐 PID Control

The robot uses a PID controller to calculate the steering correction based on the position of the detected line.

Each sensor is assigned a weight:

```cpp
const int weights[8] = {-7, -5, -3, -1, 1, 3, 5, 7};
```

The weighted sensor readings are used to estimate the line position.

The controller calculates:

```text
correction = Kp × error
           + Ki × integral
           + Kd × derivative
```

The correction is applied to the motors:

```text
leftSpeed  = baseSpeed + correction
rightSpeed = baseSpeed - correction
```

| Parameter | Function                      |
| --------- | ----------------------------- |
| Kp        | Responds to the current error |
| Ki        | Corrects accumulated error    |
| Kd        | Responds to changes in error  |

---

## 💻 Firmware

The firmware is written in **C++ using the Arduino framework** and runs on the ESP32.

### Main functionalities

- Reading and processing 8 analog IR sensors.
- Calculating the weighted line position.
- Detecting line loss and maintaining the last known direction.
- Computing PID corrections.
- Controlling motor direction and PWM through the TB6612FNG.
- Counting encoder pulses using hardware interrupts.
- Monitoring position, motor commands, and encoder values through the Serial Monitor.

The complete source code is available here:

[**`firmware/line_follower.ino`**](firmware/line_follower.ino)

### Current Configuration

| Parameter           |  Value |
| ------------------- | -----: |
| Kp                  |     10 |
| Ki                  |      0 |
| Kd                  |      8 |
| Base speed          |    150 |
| Control loop period |   2 ms |
| Control frequency   | 500 Hz |
| PWM frequency       | 20 kHz |
| PWM resolution      |  8-bit |

These are initial tuning values and will be adjusted through testing on the physical robot.

**Encoder status:** Encoder pulses are currently counted and displayed for monitoring. They are not yet used for closed-loop motor speed control.

---

## 📈 PID Tuning

PID parameters will be adjusted experimentally to achieve stable and fast line tracking.

The tuning process:

1. Start with Ki = 0 and Kd = 0.
2. Increase Kp until the robot responds properly to line-position errors.
3. Introduce Kd to reduce oscillations.
4. Add Ki if persistent tracking errors remain.
5. Gradually increase the base speed and repeat testing.

---

## 🚀 Getting Started

### Requirements

- Arduino IDE.
- ESP32 board support package.
- ESP32 DevKit.
- Required hardware listed above.

### Uploading the Firmware

1. Clone or download this repository.
2. Open `firmware/line_follower.ino`.
3. Select your ESP32 board.
4. Verify the GPIO connections.
5. Upload the firmware.
6. Open the Serial Monitor at **115200 baud**.

---

## 🗺️ Roadmap

- [x] Select the hardware architecture and components.
- [x] Configure the 8-channel IR sensor array.
- [x] Implement weighted line-position calculation.
- [x] Implement PID-based steering.
- [x] Implement TB6612FNG motor control.
- [x] Add encoder pulse counting.
- [x] Tune PID parameters on the physical robot.
- [x] Test on different track layouts.
- [x] Implement encoder-based speed control.
- [x] Develop adaptive speed control for straights and curves.
- [x] Record and publish real-robot testing.

---

## 📁 Repository Structure

```text
Fast-Line-Follower-PID/
│
├── assets/
│   ├── wiring-diagram.webp
│   └── moki-circuit-simulation.webp
│
├── firmware/
│   └── line_follower.ino
│
├── simulation/
│   └── MOKI project file
│
└── README.md
```

---

## 👤 Author

**Ouelaa Mohamed Said**

Electronics Student | Robotics & Embedded Systems

- GitHub: [@ouelaamohamed1-lab](https://github.com/ouelaamohamed1-lab)
