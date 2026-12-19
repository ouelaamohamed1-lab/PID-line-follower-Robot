<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0b132b,100:00d1ff&height=220&section=header&text=Fast%20Line%20Follower&fontSize=50&fontColor=ffffff&animation=fadeIn&fontAlignY=36&desc=PID-Controlled%20Competition%20Robot&descSize=20&descAlignY=58" width="100%" />

<div align="center">

![Arduino](https://img.shields.io/badge/Arduino_Nano-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![PID](https://img.shields.io/badge/Control-PID-0A66C2?style=for-the-badge)
![Competition](https://img.shields.io/badge/Competition-[Event_Name]-E7352C?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-In_Development-orange?style=for-the-badge)

**High-speed autonomous line follower built for [competition name, year].**
Closed-loop PID control on an Arduino Nano for stable tracking at high speed.

<img src="images/robot.jpg" width="75%" alt="Robot photo" />

</div>

---

## 📑 Table of Contents
- [Overview](#-overview)
- [Competition](#-competition)
- [Team and my role](#-team-and-my-role)
- [Hardware](#-hardware)
- [System architecture](#-system-architecture)
- [How the PID works](#-how-the-pid-works)
- [Firmware](#-firmware)
- [PID tuning log](#-pid-tuning-log)
- [Challenges and solutions](#-challenges-and-solutions)
- [Results](#-results)
- [Repository structure](#-repository-structure)
- [Getting started](#-getting-started)
- [Future improvements](#-future-improvements)
- [Author](#-author)

---

## 🎯 Overview
This robot is designed to follow a black line on a white track as fast as possible without losing it. The firmware reads an array of IR sensors, estimates where the line is, and uses a **PID controller** to adjust the speed of the two motors in real time.

**Key features**
- Closed-loop **PID control** (proportional, integral, derivative)
- [number]-sensor IR array for precise line position estimation
- Custom firmware in **C/C++** on **Arduino Nano (ATmega328P)**
- [Interrupt-driven sensor handling, only if your code really uses it]
- Tuned on a real track over [number] test sessions

---

## 🏆 Competition
| | |
|---|---|
| **Event** | [competition name and year] |
| **Category** | Line follower [speed / standard] |
| **Location** | [city, country] |
| **Result** | Preparing |

---

## 👥 Team and my role
| Member | Role |
|---|---|
| **Mohamed Said** | [your real role, for example: circuit design, firmware, PID tuning, testing] |
| [teammate] | [their role] |

*Delete this table and write "Solo project" if you built it alone.*

---

## 🔧 Hardware
| Component | Model | Purpose |
|---|---|---|
| Microcontroller | Arduino Nano (ATmega328P) | Runs the control loop |
| Sensors | [model, number] | Detect the line |
| Motor driver | [L298N / other] | Drives the motors |
| Motors | [type, RPM] | Movement |
| Battery | [type, voltage] | Power |
| Chassis | [3D printed / custom / kit] | Structure |

---

## 🧠 System architecture
```mermaid
flowchart LR
    A[IR sensor array] --> B[Arduino Nano]
    B --> C[Position and error calculation]
    C --> D[PID controller]
    D --> E[Motor driver]
    E --> F[Left motor]
    E --> G[Right motor]
    F --> H[Robot moves]
    G --> H
    H --> A
```

---

## 📐 How the PID works
1. The sensors read the track and the firmware computes the line **position**.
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
// Simplified version. Replace it with your real code.
float error = readLinePosition() - setpoint;
integral   += error;
float derivative = error - lastError;

float correction = Kp * error + Ki * integral + Kd * derivative;
lastError = error;

setMotors(baseSpeed + correction, baseSpeed - correction);
```

</details>

**Main modules**
- Sensor reading and line position calculation
- PID controller
- Motor control (PWM)
- [Anything else your code really has]

---

## 📈 PID tuning log
| Test | Kp | Ki | Kd | Base speed | Observation |
|---|---|---|---|---|---|
| 1 | | | | | [oscillates / too slow / stable] |

---

## 🛠️ Challenges and solutions
| Problem | Solution |
|---|---|
| [problem you really had] | [how you fixed it] |

---

## 📊 Results
| Metric | Value |
|---|---|
| Best lap time | [add after measuring] |
| Average speed | [add after measuring] |
| Competition rank | [add after the event] |

▶️ **Demo video:** [link, add later]

---

## 📁 Repository structure
```
├── firmware/    # Arduino source code
├── hardware/    # wiring diagram and schematics
├── images/      # photos of the robot and the circuit
└── README.md
```

---

## 🚀 Getting started
1. Clone the repository:
   ```bash
   git clone https://github.com/ouelaamohamed1-lab/fast-line-follower-arduino-nano-pid.git
   ```
2. Open the sketch in the `firmware/` folder with the Arduino IDE.
3. Select **Arduino Nano** as the board and the correct processor.
4. Wire the circuit as shown in `hardware/`.
5. Upload the code, place the robot on the track, and power it on.

---

## 🔮 Future improvements
- [For example: speed control in curves]
- [For example: encoder feedback]
- [For example: a better sensor array]

---

## 👤 Author
**Mohamed Said** | Electronics student, embedded systems and robotics

<a href="https://www.linkedin.com/in/ouelaa-mohamed-said-9b0317425/"><img src="https://img.shields.io/badge/LinkedIn-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white" /></a>

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:00d1ff,100:0b132b&height=100&section=footer" width="100%" />
