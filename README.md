# Mobile Robotic Arm (ESP32 & 4WD) 🦾🚗

A four-wheel mobile robotic arm designed to collect and transport lightweight waste. Controlled via Bluetooth using a smartphone interface, the system integrates an **ESP32** microcontroller with four geared DC motors for mobility and a 4-DOF acrylic robotic arm powered by SG90 micro-servos.

Developed by Engineering students at the **Egyptian Chinese University (ECU)** — *Faculty of Engineering and Technology*.

---

## ⚙️ Hardware & Electrical Specifications

### 1. Drive System (4WD Chassis)
* **Actuators:** 4x Geared DC Motors (48:1 gearbox ratio, ~208 RPM no-load at 5V).
* **Motor Driver:** L298N Dual H-Bridge (controls polarity for direction and PWM for speed).
* **Power Estimate:** Nominal input at 4.5V per motor is $4.5\text{V} \times 0.17\text{A} = 0.765\text{W}$ each (**3.06W** total for four motors).

### 2. 4-DOF Robotic Arm
* **Actuators:** 4x SG90 Micro Servos (Base, Shoulder, Elbow, Gripper).
* **Servo Driver:** PCA9685 16-Channel 12-bit PWM Driver (I2C interface).
* **Power Estimate (at 5V):**
  * **No-load:** $5\text{V} \times 0.15\text{A} = 0.75\text{W}$ per servo.
  * **Stalled under load:** $5\text{V} \times 0.65\text{A} = 3.25\text{W}$ per servo.
* **Reach & Payload:** At a horizontal reach of 15 cm, a stall torque of $1.2\text{ kgf}\cdot\text{cm}$ (at 4.8V) yields an ideal payload limit of **80g**.

---

## 🔌 Pinout & Wiring Configuration

### L298N Motor Driver $\rightarrow$ ESP32
| L298N Pin | ESP32 GPIO | Function |
| :--- | :--- | :--- |
| `ENA` | `GPIO 18` | Left Motors Speed (PWM) |
| `IN1` | `GPIO 25` | Left Motors Direction A |
| `IN2` | `GPIO 26` | Left Motors Direction B |
| `ENB` | `GPIO 13` | Right Motors Speed (PWM) |
| `IN3` | `GPIO 14` | Right Motors Direction A |
| `IN4` | `GPIO 27` | Right Motors Direction B |

### PCA9685 Servo Driver $\rightarrow$ ESP32
| PCA9685 Pin | ESP32 GPIO | PCA9685 Channel | Joint |
| :--- | :--- | :--- | :--- |
| `SDA` | `GPIO 21` | `Channel 0` | Base Rotation |
| `SCL` | `GPIO 22` | `Channel 1` | Shoulder |
| `VCC / GND` | `3.3V / GND` | `Channel 2` | Elbow |
| `V+` | `External 5V` | `Channel 3` | Gripper |

---

## 📱 Bluetooth Control Protocol

The ESP32 broadcasts as **`ESP32_Motor_Car`** via Classic Bluetooth (`BluetoothSerial`). Pressing a button sends an uppercase character to start movement, and releasing sends a lowercase character to stop and save the servo position to non-volatile memory (`Preferences`).

| Action | Press Command | Release Command |
| :--- | :---: | :---: |
| **Move Forward** | `F` | `f` |
| **Move Backward** | `D` | `d` |
| **Turn Left** | `L` | `l` |
| **Turn Right** | `R` | `r` |
| **Speed Control** | `1` – `9` | *(Maps PWM 150–255)* |
| **Base (+ / -)** | `C` / `E` | `c` / `e` |
| **Shoulder (+ / -)** | `A` / `G` | `a` / `g` |
| **Elbow (+ / -)** | `B` / `H` | `b` / `h` |
| **Gripper (Open / Close)** | `K` / `J` | `k` / `j` |
| **Emergency Stop All** | `S` / `s` / `0` | — |

---

## 🚀 Getting Started

1. **Install Arduino IDE** with the **ESP32 Board Manager** installed.
2. **Install Required Libraries:**
   * `Adafruit PWM Servo Driver Library`
   * `BluetoothSerial` & `Preferences` (included in ESP32 core)
3. **Upload Firmware:** Open `firmware/mobile_robotic_arm.ino`, select your ESP32 board and COM port, and upload.
4. **Connect & Control:** Pair your smartphone with `ESP32_Motor_Car` using a Bluetooth Serial Controller app (e.g., *Bluetooth Electronics*) and configure the buttons according to the table above.

---

## 📄 Documentation
For detailed power calculations, torque analysis, and floor test observations, refer to the full report in [`docs/ECU_Electrical_Power_Report.pdf`](docs/ECU_Electrical_Power_Report.pdf).
```[cite: 1, 2]

---

## 3. خطوات الرفع السريعة

1. أنشئ مستودعاً جديداً باسم `ESP32-Mobile-Robotic-Arm` وفعل خيار **Add a README file**.
2. اضغط **Add file** $\leftarrow$ **Create new file**، واكتب `firmware/mobile_robotic_arm.ino`، والصق الكود البرمجي ثم احفظ (**Commit changes**).
3. لرفع التقرير: اضغط **Add file** $\leftarrow$ **Create new file**، واكتب `docs/.gitkeep` ثم احفظ، وبعدها ادخل على مجلد `docs` وارفع ملف `ECU_Electrical_Power_Report.pdf`.
4. افتح ملف `README.md` واضغط على أيقونة القلم (Edit)، والصق المحتوى المنسق أعلاه ثم احفظ.
