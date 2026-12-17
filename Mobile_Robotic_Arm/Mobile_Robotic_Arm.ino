#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include "BluetoothSerial.h"
#include <Preferences.h>

BluetoothSerial SerialBT;
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40, Wire);
Preferences preferences;

// --- 1. بنات المواتير (L298N) ---
#define ENA 18
#define IN1 25
#define IN2 26
#define ENB 13
#define IN3 14
#define IN4 27

int motorSpeed = 255;

// --- 2. إعدادات السيرفوهات على PCA9685 ---
#define SERVOMIN 110
#define SERVOMAX 510

// قنوات السيرفوهات: 0=القاعدة، 1=الكتف، 2=الكوع، 3=الكماشة
const uint8_t servoChannels[4] = {0, 1, 2, 3};

int servoAngles[4];
int servoDirs[4]   = {0, 0, 0, 0};
bool needsSave[4]  = {false, false, false, false};

unsigned long lastServoUpdate = 0;
const int servoStepDelay = 15; 
const int servoStepSize  = 2;  

void setServoAngle(uint8_t ch, int angle) {
  int pulse = map(angle, 0, 180, SERVOMIN, SERVOMAX);
  pwm.setPWM(ch, 0, pulse);
}

void releaseServoAndSave(int idx) {
  servoDirs[idx] = 0;
  if (needsSave[idx]) {
    String key = "s" + String(idx);
    preferences.putInt(key.c_str(), servoAngles[idx]);
    needsSave[idx] = false;
  }
}

void stopAllServos() {
  for (int i = 0; i < 4; i++) {
    releaseServoAndSave(i);
  }
}

void setup() {
  Serial.begin(115200);

  preferences.begin("arm-pos", false);
  for (int i = 0; i < 4; i++) {
    String key = "s" + String(i);
    servoAngles[i] = preferences.getInt(key.c_str(), 90);
  }

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  stopCar();

  // --- بنات I2C القياسية (SDA = 21, SCL = 22) ---
  Wire.begin(21, 22);
  pwm.begin();
  pwm.setPWMFreq(50);
  delay(10);

  for (int i = 0; i < 4; i++) {
    setServoAngle(servoChannels[i], servoAngles[i]);
  }

  SerialBT.begin("ESP32_Motor_Car");
  
  while (SerialBT.available()) {
    SerialBT.read();
  }
}

void loop() {
  while (SerialBT.available()) {
    char cmd = SerialBT.read();
    Serial.println(cmd); 
    handleCommand(cmd);
  }

  if (millis() - lastServoUpdate >= servoStepDelay) {
    lastServoUpdate = millis();
    for (int i = 0; i < 4; i++) {
      if (servoDirs[i] != 0) {
        servoAngles[i] = constrain(servoAngles[i] + (servoDirs[i] * servoStepSize), 0, 180);
        setServoAngle(servoChannels[i], servoAngles[i]);
        needsSave[i] = true;
      }
    }
  }
}

void handleCommand(char cmd) {
  switch (cmd) {
    // --- أوامر العربية ---
    case 'F': moveForward();  break;
    case 'D': moveBackward(); break;
    case 'L': turnLeft();     break;
    case 'R': turnRight();    break;
    case 'f': case 'd': case 'r': case 'l': stopCar(); break;
    case '1' ... '9': motorSpeed = map(cmd - '0', 1, 9, 150, 255); break;

    // --- إيقاف شامل ---
    case 'S': case 's': case '0':
      stopCar();
      stopAllServos();
      break;

    // --- سيرفو 0 (قناة 0): القاعدة ---
    case 'C': servoDirs[0] = 1;  break;
    case 'E': servoDirs[0] = -1; break;
    case 'c': case 'e': releaseServoAndSave(0); break;

    // --- سيرفو 1 (قناة 1): الكتف ---
    case 'A': servoDirs[1] = 1;  break;
    case 'G': servoDirs[1] = -1; break;
    case 'a': case 'g': releaseServoAndSave(1); break;

    // --- سيرفو 2 (قناة 2): الكوع ---
    case 'B': servoDirs[2] = 1;  break;
    case 'H': servoDirs[2] = -1; break;
    case 'b': case 'h': releaseServoAndSave(2); break;

    // --- سيرفو 3 (قناة 3): الكماشة ---
    case 'K': servoDirs[3] = 1;  break;
    case 'J': servoDirs[3] = -1; break;
    case 'k': case 'j': releaseServoAndSave(3); break;
  }
}

// --- دوال حركة العربية ---
void moveForward() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, motorSpeed); analogWrite(ENB, motorSpeed);
}

void moveBackward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  analogWrite(ENA, motorSpeed); analogWrite(ENB, motorSpeed);
}

void turnLeft() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH); 
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH); 
  analogWrite(ENA, motorSpeed); analogWrite(ENB, motorSpeed);
}

void turnRight() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, motorSpeed); analogWrite(ENB, motorSpeed);
}

void stopCar() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  analogWrite(ENA, 0); analogWrite(ENB, 0);
}