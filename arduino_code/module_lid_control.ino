/*
  Module A: Automatic Lid Control (standalone test sketch)
  Test this alone before integrating full system.
*/

#include <Servo.h>

#define TRIG1 2
#define ECHO1 3
#define SERVO_PIN 6

const int HAND_DETECT_DISTANCE_CM = 15;

Servo lidServo;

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

void setup() {
  Serial.begin(9600);
  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);
  lidServo.attach(SERVO_PIN);
  lidServo.write(0);
}

void loop() {
  long dist = readDistanceCM(TRIG1, ECHO1);
  Serial.print("Distance: "); Serial.println(dist);

  if (dist > 0 && dist <= HAND_DETECT_DISTANCE_CM) {
    lidServo.write(90);
    delay(3000);
    lidServo.write(0);
  }
  delay(300);
}
