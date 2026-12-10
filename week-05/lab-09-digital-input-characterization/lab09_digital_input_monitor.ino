
const uint8_t START_PIN = 2;
const uint8_t DRIVER_PIN = 8;

const unsigned long SAMPLE_INTERVAL_MS = 10;

bool lastReportedState = HIGH;
unsigned long lastSampleAt = 0;

void setup() {
  // Command the existing transistor-driver output OFF.
  digitalWrite(DRIVER_PIN, LOW);
  pinMode(DRIVER_PIN, OUTPUT);

  // Use the Arduino's internal input pull-up.
  pinMode(START_PIN, INPUT);

  Serial.begin(9600);

  lastReportedState = digitalRead(START_PIN);
  lastSampleAt = millis();

  Serial.println();
  Serial.println("WEEK 5 - LAB 9");
  Serial.println("DIGITAL INPUT CHARACTERIZATION");
  Serial.println("Mode: INPUT (external 9.95k pull-up)");
  Serial.println("Sampling interval: 10 ms");
  Serial.println("Debouncing: DISABLED");
  Serial.println("D8 driver output: OFF");

  Serial.print("Initial D2 state: ");
  Serial.println(lastReportedState == HIGH ? "HIGH" : "LOW");
}

void loop() {
  // Keep the transistor driver commanded OFF.
  digitalWrite(DRIVER_PIN, LOW);

  unsigned long now = millis();

  if (now - lastSampleAt >= SAMPLE_INTERVAL_MS) {
    lastSampleAt = now;

    bool currentState = digitalRead(START_PIN);

    if (currentState != lastReportedState) {
      Serial.print("D2 changed to: ");
      Serial.print(currentState == HIGH ? "HIGH" : "LOW");

      Serial.print(" | Time: ");
      Serial.print(now);
      Serial.println(" ms");

      lastReportedState = currentState;
    }
  }
}
