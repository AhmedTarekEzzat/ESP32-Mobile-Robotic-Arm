# Mobile Robotic Arm (ESP32 & 4WD) 🦾🚗

A four-wheel mobile robotic arm designed to collect and transport lightweight waste. Controlled via Bluetooth using a smartphone interface, the system integrates an **ESP32** microcontroller with four geared DC motors for mobility and a 4-DOF acrylic robotic arm powered by SG90 micro-servos.

Developed by Engineering students at the **Egyptian Chinese University (ECU)** — *Faculty of Engineering and Technology*.

---

## 📸 Project Showcase

| Robot Assembly | Gripper & Arm Mechanism |
| :---: | :---: |
| ![Robot Assembly](media/robot_front.jpg) | ![Arm Closeup](media/robot_closeup.jpg) |

| Smartphone Controller UI | ECU Project Team |
| :---: | :---: |
| ![Controller UI](media/app_interface.jpg) | ![Team](media/team_photo.jpg) |

> 🎥 **Demo Videos:** Check the [`/media`](media/) folder to watch the arm picking up small items (`demo_grip.mp4`) and performing the floor payload test (`demo_floor_test.mp4`).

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

## 👥 Project Team (ECU)

| Student Name | Student ID | Student Name | Student ID |
| :--- | :--- | :--- | :--- |
| **Jana Ehab** | `192400289` | **Renata Ahmed** | `192400444` |
| **Nadeen Sherif** | `192400343` | **Alaa Hussien** | `192400207` |
| **Mariz Magdy** | `192400346` | **Ahmed Tarek** | `192400219` |
| **Malak Ahmed** | `192400508` | **Ahmed Hassan** | `192400184` |

---

## 📄 Documentation
For detailed power calculations, torque analysis, and floor test observations, refer to the full report in [`docs/ECU_Electrical_Power_Report.pdf`](docs/ECU_Electrical_Power_Report.pdf).
```[cite: 1, 2, 3, 4, 5]

---

## 3. خطوات الرفع على GitHub بالتفصيل

1. **إنشاء المستودع:**
   * افتح [GitHub](https://github.com) واضغط على **`+`** في الأعلى ثم **New repository**.
   * اكتب الاسم: `ESP32-Mobile-Robotic-Arm`.
   * اختر **Public**، وفعل خيار **Add a README file**، ثم اضغط **Create repository**.
2. **إضافة الكود البرمجي:**
   * اضغط على **Add file** $\leftarrow$ **Create new file**.
   * اكتب في خانة اسم الملف: `firmware/mobile_robotic_arm.ino` (كتابة `/` تنشئ المجلد تلقائياً).
   * الصق الكود البرمجي في المساحة المخصصة، ثم اضغط **Commit changes**.
3. **رفع الصور والفيديوهات والتقرير:**
   * قبل الرفع، غير أسماء الملفات على جهازك لتطابق الأسماء في الهيكلة (`robot_front.jpg`, `robot_closeup.jpg`, `app_interface.jpg`, `team_photo.jpg`, `demo_grip.mp4`, `demo_floor_test.mp4`, `ECU_Electrical_Power_Report.pdf`).
   * لإنشاء مجلد `media`: اضغط **Add file** $\leftarrow$ **Create new file**، واكتب `media/.gitkeep` ثم اضغط **Commit changes**. بعد ذلك ادخل على مجلد `media` واضغط **Add file** $\leftarrow$ **Upload files** وارفع الصور والفيديوهات.
   * كرر نفس الخطوة لإنشاء مجلد `docs` (`docs/.gitkeep`) وارفع بداخله ملف الـ PDF.
4. **تحديث واجهة المشروع (`README.md`):**
   * ارجع للصفحة الرئيسية للمستودع، افتح ملف `README.md` واضغط على أيقونة القلم (Edit).
   * امسح الموجود والصق الكود المنسق أعلاه بالكامل، ثم اضغط **Commit changes**.

هل تود أن أجهز لك نسخة من الكود البرمجي بتعليقات إنجليزية أيضاً ليكون متناسقاً مع باقي الملفات؟
