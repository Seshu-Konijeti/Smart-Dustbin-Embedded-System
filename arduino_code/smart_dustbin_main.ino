/*
  Smart Dustbin - Industry-Oriented Embedded System
  Main integrated firmware

  Board: Arduino UNO (also works on ESP32 with pin remap)
  Sensors: 2x HC-SR04 Ultrasonic
  Actuator: SG90 Servo
  Indicators: Buzzer, Green LED, Red LED

  Functionality:
   1. Detects hand/object near lid -> opens lid via servo -> auto closes after delay
   2. Measures bin fill level with a second ultrasonic sensor -> computes fill %
   3. Drives Green LED when bin is OK, Red LED + Buzzer when bin is full
   4. Streams status to Serial Monitor for debugging / screenshots
*/

#include <Servo.h>

// ---------- Pin Configuration ----------
#define TRIG1 2      // Hand/object detection sensor - Trigger
#define ECHO1 3      // Hand/object detection sensor - Echo
#define TRIG2 4      // Bin level sensor - Trigger
#define ECHO2 5      // Bin level sensor - Echo
#define SERVO_PIN 6
#define BUZZER_PIN 7
#define GREEN_LED 8
#define RED_LED 9

// ---------- Threshold Configuration ----------
const int HAND_DETECT_DISTANCE_CM = 15;   // object closer than this opens lid
const int LID_OPEN_ANGLE = 90;
const int LID_CLOSE_ANGLE = 0;
const unsigned long LID_OPEN_HOLD_MS = 3000;

const int BIN_HEIGHT_CM = 30;             // empty-bin sensor-to-bottom distance
const int FULL_BIN_THRESHOLD_PERCENT = 85;

Servo lidServo;

void setup() {
  Serial.begin(9600);

  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);
  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  lidServo.attach(SERVO_PIN);
  lidServo.write(LID_CLOSE_ANGLE);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);

  Serial.println("Smart Dustbin System Initialized");
}

// Reads distance in cm from an HC-SR04 sensor
long readDistanceCM(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000); // 30ms timeout ~5m range
  if (duration == 0) return -1; // invalid reading

  long distance = duration * 0.034 / 2;
  return distance;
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
