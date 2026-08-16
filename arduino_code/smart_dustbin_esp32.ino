/*
  Smart Dustbin - Industry-Oriented Embedded System
  ESP32 build (pin-remapped for wokwi-esp32-devkit-v1)

  Sensors: 2x HC-SR04 Ultrasonic
  Actuator: SG90 Servo
  Indicators: Buzzer, Green LED, Red LED
*/

#include <ESP32Servo.h>

// ---------- Pin Configuration (ESP32-safe GPIOs) ----------
#define TRIG1 2      // Hand/object detection sensor - Trigger
#define ECHO1 4      // Hand/object detection sensor - Echo
#define TRIG2 5      // Bin level sensor - Trigger
#define ECHO2 18     // Bin level sensor - Echo
#define SERVO_PIN 19
#define BUZZER_PIN 21
#define GREEN_LED 22
#define RED_LED 23

// ---------- Threshold Configuration ----------
const int HAND_DETECT_DISTANCE_CM = 15;
const int LID_OPEN_ANGLE = 90;
const int LID_CLOSE_ANGLE = 0;
const unsigned long LID_OPEN_HOLD_MS = 3000;

const int BIN_HEIGHT_CM = 30;
const int FULL_BIN_THRESHOLD_PERCENT = 85;

Servo lidServo;

void setup() {
  Serial.begin(115200);

  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);
  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  lidServo.setPeriodHertz(50);
  lidServo.attach(SERVO_PIN, 500, 2400);
  lidServo.write(LID_CLOSE_ANGLE);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);

  Serial.println("Smart Dustbin System Initialized (ESP32)");
}

long readDistanceCM(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) return -1;

  return duration * 0.034 / 2;
}

void handleLid() {
  long dist = readDistanceCM(TRIG1, ECHO1);

  if (dist > 0 && dist <= HAND_DETECT_DISTANCE_CM) {
    Serial.print("Hand detected at ");
    Serial.print(dist);
    Serial.println(" cm -> Opening lid");

    lidServo.write(LID_OPEN_ANGLE);
    delay(LID_OPEN_HOLD_MS);
    lidServo.write(LID_CLOSE_ANGLE);
    Serial.println("Lid closed");
  }
}

void handleBinLevel() {
  long dist = readDistanceCM(TRIG2, ECHO2);
  if (dist < 0) {
    Serial.println("Bin level sensor: invalid reading");
    return;
  }

  int fillLevel = BIN_HEIGHT_CM - dist;
  if (fillLevel < 0) fillLevel = 0;

  int fillPercent = (fillLevel * 100) / BIN_HEIGHT_CM;
  if (fillPercent > 100) fillPercent = 100;

  Serial.print("Bin Fill: ");
  Serial.print(fillPercent);
  Serial.println(" %");

  if (fillPercent >= FULL_BIN_THRESHOLD_PERCENT) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(200);
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("ALERT: Bin nearly full!");
  } else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER_PIN, LOW);
  }
}

void loop() {
  handleLid();
  handleBinLevel();
  delay(500);
}
