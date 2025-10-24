# 🏎️ Line Follower Robot using ESP32, TB6612FNG & 5-Array Analog IR Sensor

This project implements a **line follower robot** based on the **ESP32 microcontroller**, using a **5-channel analog IR sensor array** for line detection and a **TB6612FNG motor driver** to control two **N20 300 RPM DC motors**.  
The robot uses a **PID control algorithm** for smooth, stable, and precise tracking of a white line on a dark surface.

---

## ⚙️ Hardware Components

| Component | Description |
|------------|--------------|
| **ESP32** | Main controller for reading sensor values and executing PID logic |
| **5-Channel Analog IR Sensor Array** | Detects the position of the white/black line |
| **TB6612FNG Motor Driver** | Drives both DC motors with PWM speed control |
| **N20 300 RPM DC Motors** | Compact, high-speed drive motors |
| **Lipo Battery (7.4V / 11.1V)** | Power supply for motors and controller |
| **Chassis & Wheels** | Base structure for the robot |

---

## 🔌 Pin Connections

### 🧠 ESP32 → IR Sensor Array
| Sensor | ESP32 Pin | Function |
|:-------:|:----------:|:---------|
| S1 | GPIO 14 | Leftmost sensor |
| S2 | GPIO 27 | Left sensor |
| S3 | GPIO 26 | Center sensor |
| S4 | GPIO 25 | Right sensor |
| S5 | GPIO 33 | Rightmost sensor |

### ⚡ ESP32 → TB6612FNG Motor Driver
| Function | ESP32 Pin | Description |
|:----------|:-----------|:-------------|
| AIN1 | GPIO 16 | Right Motor Direction 1 |
| AIN2 | GPIO 17 | Right Motor Direction 2 |
| PWMA | GPIO 4  | Right Motor PWM Speed |
| BIN1 | GPIO 5  | Left Motor Direction 1 |
| BIN2 | GPIO 18 | Left Motor Direction 2 |
| PWMB | GPIO 19 | Left Motor PWM Speed |
| STBY | Not used (driver always active) | Standby pin |

---

## 🧩 Working Principle

1. The IR sensor array detects the **contrast between white and black surfaces**.  
2. The ESP32 reads all five analog sensor values and computes a **weighted line position**.  
3. A **PID controller** calculates the correction value based on the deviation (error) from the center line.  
4. The ESP32 adjusts motor speeds accordingly using PWM signals.  
5. The TB6612FNG motor driver drives the motors for **smooth turning and alignment** with the line.

---

## ⚙️ PID Control

The PID control helps achieve smooth and accurate movement by adjusting motor speed based on line deviation.  
You can fine-tune the constants in the code:

```cpp
float Kp = 0.0989;   // Proportional gain
float Ki = 0.0005;   // Integral gain
float Kd = 1.43;     // Derivative gain
