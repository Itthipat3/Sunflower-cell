# 🌞 Sunflower cell 🌻

This project is an **Arduino-based Dual Axis Solar Tracker** that automatically adjusts the position of a solar panel to follow the direction of maximum sunlight intensity. It uses **four LDR sensors** to detect light, a **servo motor** for vertical movement, and a **stepper motor** for horizontal rotation.  
Additionally, the system includes a **relay module** for controlling LED which refer to LED light panel that can turn on automaticly when sun is set or manually when the button is pressed   
An **I2C LCD display** to shows the **Irradiance percentage** in real time.

---

## 🧠 Features

- **Dual-axis sun tracking**
  - Vertical axis controlled by a servo motor.
  - Horizontal axis controlled by a stepper motor.
- **Automatic relay control** based on ambient light (LDR threshold).
- **Manual mode toggle** using a joystick button.
- **Real-time Irradiance (%) display** on LCD.
- **Low-power, high-efficiency solar tracking** for improved energy capture.
- **Automatic LED system** can be control with manual mode 

---

## ⚙️ Hardware Components

| Component | Quantity | Description |
|------------|-----------|-------------|
| Arduino Uno / Mega | 1 | Main controller board |
| Servo Motor  | 1 | Controls vertical tilt |
| Stepper Motor 28BYJ-48 | 1 | Controls horizontal rotation |
| LDR Sensors | 4 | Detect light intensity from 4 directions |
| Relay Module | 1 | Controls external load |
| Joystick (Button only) | 1 | Toggles manual/auto mode |
| 16x2 I2C LCD | 1 | Displays irradiance percentage |
| TP4056 Module | 1 | Power control device from battery to load
| Solar cell | 1 | Power-generating component
| Jumper Wires | — | For connections |
| Power Supply | — | For motors and logic |

---

## 🔌 Pin Configuration

| Component | Arduino Pin | Description |
|------------|--------------|-------------|
| Relay Module | D5 | Controls external load |
| Joystick Button | D6 | Toggles manual/auto mode (active LOW) |
| Servo Motor | D7 | Vertical axis control |
| Stepper Motor | D8, D9, D10, D11 | Horizontal axis control |
| LDR Top Right | A1 | Detects top-right light intensity |
| LDR Top Left | A2 | Detects top-left light intensity |
| LDR Bottom Right | A0 | Detects bottom-right light intensity |
| LDR Bottom Left | A3 | Detects bottom-left light intensity |
| LCD (I2C) | SDA/SCL | Displays irradiance percentage |

---

## 🧩 Software and Libraries

Install the following libraries in the Arduino IDE before uploading:

```cpp
#include <Servo.h>              // For vertical servo control
#include <Stepper.h>            // For horizontal stepper control
#include <Wire.h>               // I2C communication
#include <LiquidCrystal_I2C.h>  // LCD I2C display