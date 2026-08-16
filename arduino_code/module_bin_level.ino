/*
  Module B: Bin Level Detection (standalone test sketch)
*/

#define TRIG2 4
#define ECHO2 5

const int BIN_HEIGHT_CM = 30;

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
  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);
}

void loop() {
  long dist = readDistanceCM(TRIG2, ECHO2);
  if (dist < 0) {
    Serial.println("Invalid reading");
  } else {
    int fillLevel = BIN_HEIGHT_CM - dist;
    if (fillLevel < 0) fillLevel = 0;
    int fillPercent = (fillLevel * 100) / BIN_HEIGHT_CM;
    Serial.print("Fill: "); Serial.print(fillPercent); Serial.println(" %");
  }
  delay(500);
}
