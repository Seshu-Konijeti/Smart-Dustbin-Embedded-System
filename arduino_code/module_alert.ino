/*
  Module C: Alert System (standalone test sketch)
  Simulates a fill percentage sweep to test LED/buzzer thresholds.
*/

#define BUZZER_PIN 7
#define GREEN_LED 8
#define RED_LED 9

const int FULL_BIN_THRESHOLD_PERCENT = 85;

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
}

void updateAlert(int fillPercent) {
  Serial.print("Fill: "); Serial.print(fillPercent); Serial.println("%");
  if (fillPercent >= FULL_BIN_THRESHOLD_PERCENT) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(200);
    digitalWrite(BUZZER_PIN, LOW);
  } else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
  }
}

void loop() {
  for (int p = 0; p <= 100; p += 10) {
    updateAlert(p);
    delay(1000);
  }
}
