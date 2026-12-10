
const uint8_t START_PIN = 2;
const uint8_t DRIVER_PIN = 8;

const unsigned long DEBOUNCE_INTERVAL_MS = 50;

// Last sampled electrical state.
bool lastRawState = HIGH;

// Last accepted, debounced state.
bool debouncedState = HIGH;

// Time of most recently detected raw transition.
unsigned long lastRawChangeAt = 0;

void setup() {
  // Keep the existing transistor driver inactive.
  digitalWrite(DRIVER_PIN, LOW);
  pinMode(DRIVER_PIN, OUTPUT);

  // External 9.95 kOhm pull-up supplies the HIGH state.
  pinMode(START_PIN, INPUT);

  Serial.begin(9600);

  // Initialize both states from the actual input.
  bool initialState = digitalRead(START_PIN);
  lastRawState = initialState;
  debouncedState = initialState;
  lastRawChangeAt = millis();

  Serial.println();
  Serial.println("WEEK 5 - LAB 9");
  Serial.println("SOFTWARE DEBOUNCING");
  Serial.println("Mode: INPUT (external 9.95k pull-up)");
  Serial.println("Debounce interval: 50 ms");
  Serial.println("D8 driver output: OFF");

  Serial.print("Initial accepted D2 state: ");
  Serial.println(
    debouncedState == HIGH ? "HIGH" : "LOW"
  );
}

void loop() {
  // This output must remain inactive throughout Lab 9.
  digitalWrite(DRIVER_PIN, LOW);

  unsigned long now = millis();
  bool rawState = digitalRead(START_PIN);

  // Restart the stability timer on each detected raw change.
  if (rawState != lastRawState) {
    lastRawChangeAt = now;

    Serial.print("RAW changed to: ");
    Serial.print(rawState == HIGH ? "HIGH" : "LOW");
    Serial.print(" | Time: ");
    Serial.println(now);
  }

  lastRawState = rawState;

  // Accept the new state only after 50 ms of
  // observed stability and only if it differs
  // from the previously accepted state.
  if ((now - lastRawChangeAt >= DEBOUNCE_INTERVAL_MS)
      && (rawState != debouncedState)) {

    debouncedState = rawState;

    Serial.print("DEBOUNCED changed to: ");
    Serial.print(debouncedState == HIGH ? "HIGH" : "LOW");
    Serial.print(" | Time: ");
    Serial.println(now);
  }
}
