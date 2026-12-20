<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0b132b,100:00d1ff&height=220&section=header&text=Fast%20Line%20Follower&fontSize=50&fontColor=ffffff&animation=fadeIn&fontAlignY=36&desc=ESP32%20PID-Controlled%20Competition%20Robot&descSize=20&descAlignY=58" width="100%" />

<div align="center">

![ESP32](https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino_Framework-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![PID](https://img.shields.io/badge/Control-PID-0A66C2?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-In_Development-orange?style=for-the-badge)

**High-speed autonomous line follower designed for competition.**
Closed-loop PID control on an ESP32 for stable tracking at high speed.

</div>

---

## 📑 Table of Contents
- [Overview](#-overview)
- [Hardware](#-hardware)
- [System architecture](#-system-architecture)
- [How the PID works](#-how-the-pid-works)
- [Firmware](#-firmware)
- [PID tuning](#-pid-tuning)
- [Design considerations](#-design-considerations)
- [Roadmap](#-roadmap)
- [Repository structure](#-repository-structure)
- [Getting started](#-getting-started)
- [Author](#-author)

---

## 🎯 Overview
This robot is designed to follow a black line on a white track as fast as possible without losing it. The firmware reads an array of IR sensors, estimates where the line is, and uses a **PID controller** to adjust the speed of the two motors in real time.

**Key features**
- Closed-loop **PID control** (proportional, integral, derivative)
- 8-sensor IR array for precise line position estimation
- Firmware in **C++** (Arduino framework) on the **ESP32**
- Fixed-rate control loop for consistent PID behavior
- Designed to be tuned experimentally on a real track
- Planned: wheel encoders for speed control and Bluetooth for live PID tuning

**Current status:** in development. The project is built step by step: a basic working robot first, then improvements.

---

## 🔧 Hardware
Planned hardware for the robot:

| Component | Model | Purpose |
|---|---|---|
| Microcontroller | ESP32 DevKit | Runs the control loop (3.3V logic) |
| Sensors | 8-channel IR reflective array | Detect the line |
| Motor driver | TB6612FNG | Drives the motors efficiently |
| Motors | N20 micro metal gear motors (about 1000 RPM at 6V) | Movement |
| Encoders | Magnetic encoders (planned) | Measure real wheel speed |
| Battery | 2S LiPo (7.4V) | Power |
| Regulator | Buck converter | Powers the ESP32 from the battery |
| Wheels | Soft silicone wheels | Grip |
| Chassis | Lightweight, short wheelbase | Structure |

---

## 🧠 System architecture
```mermaid
flowchart LR
    A[IR sensor array] --> B[ESP32]
    B --> C[Position and error calculation]
    C --> D[PID controller]
    D --> E[TB6612FNG motor driver]
    E --> F[Left motor]
    E --> G[Right motor]
    F --> H[Robot moves]
    G --> H
    H --> A
```

---

## 📐 How the PID works
1. The sensors read the track and the firmware computes the line **position** (weighted average of the sensor values).
2. The **error** is the difference between that position and the center of the robot.
3. The PID controller computes a correction:

```
correction = Kp * error + Ki * integral + Kd * derivative
```

| Term | Role | Effect if too high |
|---|---|---|
| **Kp** | Reacts to the current error | Oscillation |
| **Ki** | Corrects accumulated error | Overshoot, instability |
| **Kd** | Reacts to how fast the error changes | Noise sensitivity, jitter |

4. The correction is added to one motor speed and subtracted from the other, steering the robot back to the line.

---

## 💻 Firmware

<details>
<summary><b>Core control loop (click to expand)</b></summary>

```cpp
// Simplified excerpt of the control loop (ESP32, Arduino core 3.x)
const uint32_t LOOP_US = 1000;   // fixed-rate loop: 1 kHz
uint32_t lastTick = 0;

void loop() {
  uint32_t now = micros();
  if (now - lastTick < LOOP_US) return;
  lastTick = now;

  float error      = readLinePosition() - setpoint;
  integral        += error;
  float derivative = error - lastError;
  lastError        = error;

  float correction = Kp * error + Ki * integral + Kd * derivative;

  setMotors(baseSpeed + correction, baseSpeed - correction);
}
```

</details>

**Main modules**
- Sensor reading, calibration, and line position calculation
- PID controller
- Motor control (PWM with the ESP32 LEDC peripheral)
- Fixed-rate timing of the control loop

---

## 📈 PID tuning
The PID gains are tuned experimentally on a real track, in this order:

1. Set **Ki = 0** and **Kd = 0**, then increase **Kp** until the robot follows the line with small oscillations.
2. Increase **Kd** to damp the oscillations.
3. Add a very small **Ki** only if there is a constant offset.
4. Increase the base speed and repeat.

---

## 🛠️ Design considerations
| Topic | Decision |
|---|---|
| ESP32 ADC is noisy and not linear | Average several readings and calibrate each sensor (min and max values) |
| ESP32 pins are 3.3V only | Use the TB6612FNG, which works with 3.3V logic |
| Consistent PID behavior | Run the control loop at a fixed rate instead of using `delay()` |
| Reliable encoder counting | Use the ESP32 hardware pulse counter (PCNT) |
| Wireless tuning | Use Bluetooth to change PID values without re-uploading, and keep it off during a race |

---

## 🗺️ Roadmap
- [x] Choose the architecture and components
- [ ] Basic robot with simple PID and fixed speed
- [ ] Tune the PID until the robot follows the line smoothly
- [ ] 8-sensor array with calibration
- [ ] Encoder feedback and speed control
- [ ] Variable speed (fast on straights, slow in curves)
- [ ] Bluetooth PID tuning
- [ ] Lap time measurements and demo video

---

## 📁 Repository structure
```
├── firmware/    # ESP32 source code (Arduino framework)
├──
