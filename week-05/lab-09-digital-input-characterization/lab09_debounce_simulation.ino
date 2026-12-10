
const unsigned long DEBOUNCE_MS = 50;

bool lastRawState = HIGH;
bool debouncedState = HIGH;
unsigned long lastRawChangeAt = 0;

// Simulated physical button:
// HIGH initially, LOW from 100 to 130 ms,
// then HIGH again.
bool simulatedInput(unsigned long now) {
  return (now >= 100 && now < 130) ? LOW : HIGH;
}

void setup() {
  Serial.begin(9600);

  // Keep D8 inactive if the sketch is uploaded.
  digitalWrite(8, LOW);
  pinMode(8, OUTPUT);

  Serial.println("LAB 9 - SHORT PULSE SIMULATION");
  Serial.println("Pulse duration: 30 ms");
  Serial.println("Debounce interval: 50 ms");
}

void loop() {
  // Simulated time advances independently of
  // real-world delays or button presses.
  static unsigned long simulatedTime = 0;

  if (simulatedTime > 200) {
    return;
  }

  bool rawState = simulatedInput(simulatedTime);

  if (rawState != lastRawState) {
    lastRawChangeAt = simulatedTime;

    Serial.print("RAW changed to: ");
    Serial.print(rawState == HIGH ? "HIGH" : "LOW");
    Serial.print(" | Time: ");
    Serial.println(simulatedTime);
  }

  lastRawState = rawState;

  if ((simulatedTime - lastRawChangeAt >= DEBOUNCE_MS)
      && (rawState != debouncedState)) {

    debouncedState = rawState;

    Serial.print("DEBOUNCED changed to: ");
    Serial.print(debouncedState == HIGH ? "HIGH" : "LOW");
    Serial.print(" | Time: ");
    Serial.println(simulatedTime);
  }

  simulatedTime++;
}
