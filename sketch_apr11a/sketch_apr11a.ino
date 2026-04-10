// ─────────────────────────────────────
// Пины моторов (L298N)
// ─────────────────────────────────────
const uint8_t leftForward  = 3;
const uint8_t leftBackward = 2;
const uint8_t rightForward = 5;
const uint8_t rightBackward = 4;
const int motorSpeed = 130; // Скорость моторов (0-255)

// Пины входа от управляющей ESP32 (моторы)
const uint8_t pin6 = 6; // Вперёд
const uint8_t pin8 = 8; // Поворот

// Пины входа для серво (последовательный протокол)
const uint8_t pin7 = 7;   // DATA
const uint8_t pin9 = 9;   // CLOCK

#include <Servo.h>
Servo camServo;

void setup() {
  Serial.begin(9600);

  // Настройка пинов управления моторами
  pinMode(leftForward, OUTPUT);
  pinMode(leftBackward, OUTPUT);
  pinMode(rightForward, OUTPUT);
  pinMode(rightBackward, OUTPUT);
  stopMotors(); // Старт с остановленными моторами

  // Настройка входов для команд
  pinMode(pin6, INPUT);
  pinMode(pin8, INPUT);

  // Настройка входов для серво
  pinMode(pin7, INPUT);
  pinMode(pin9, INPUT);

  // Подключение серво к пину 11
  camServo.attach(11);
  camServo.write(90); // Стартовое положение

  Serial.println("✅ Готово. Ожидаю команды...");
}

void loop() {
  // === Управление моторами ===
  bool p6 = digitalRead(pin6);
  bool p8 = digitalRead(pin8);

  if (p6 && !p8) {
    moveForward();
  }
  else if (!p6 && p8) {
    turnLeft();
  }
  else if (p6 && p8) {
    turnRight();
  }
  else {
    stopMotors();
  }

  // === Управление серво ===
  int servoPos = readServoData();
  if (servoPos >= 0 && servoPos <= 180) {
    static int lastServoPos = -1;
    if (servoPos != lastServoPos) {
      camServo.write(servoPos);
      // Исправленный вывод в Serial
      Serial.print("🔹 Серво -> ");
      Serial.print(servoPos);
      Serial.println("°");
      lastServoPos = servoPos;
    }
  }

  delay(20); // Небольшая задержка для стабильности
}

// ─────────────────────────────────────
// Чтение данных серво (битбанг)
// ─────────────────────────────────────
int readServoData() {
  static unsigned long lastClock = 0;
  static int bitIndex = 7;
  static uint8_t receivedByte = 0;

  bool clockState = digitalRead(pin9);
  bool dataState = digitalRead(pin7);

  unsigned long now = micros();

  // Ждем переход clock с LOW на HIGH
  if (clockState == HIGH && (now - lastClock) > 100) {
    if (bitIndex >= 0) {
      if (dataState == HIGH) {
        receivedByte |= (1 << bitIndex);
      }
      bitIndex--;
    } else {
      bitIndex = 7;
      int result = receivedByte;
      receivedByte = 0;
      lastClock = now;
      return result;
    }
    lastClock = now;
  }

  return -1; // Данные не готовы
}

// ─────────────────────────────────────
// Функции управления моторами
// ─────────────────────────────────────
void moveForward() {
  analogWrite(leftForward, motorSpeed);   digitalWrite(leftBackward, LOW);
  analogWrite(rightForward, motorSpeed); digitalWrite(rightBackward, LOW);
}
void turnLeft() {
  digitalWrite(leftForward, LOW); analogWrite(leftBackward, motorSpeed);
  analogWrite(rightForward, motorSpeed); digitalWrite(rightBackward, LOW);
}
void turnRight() {
  analogWrite(leftForward, motorSpeed); digitalWrite(leftBackward, LOW);
  digitalWrite(rightForward, LOW); analogWrite(rightBackward, motorSpeed);
}
void stopMotors() {
  digitalWrite(leftForward, LOW); digitalWrite(leftBackward, LOW);
  digitalWrite(rightForward, LOW); digitalWrite(rightBackward, LOW);
}
