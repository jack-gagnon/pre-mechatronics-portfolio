
const int RUN_PIN = 2;
const int GUARD_PIN = 3;
const int ENABLE_LED_PIN = 8;

bool faultActive = false;

void setup() {
  // Keep output OFF during initialization.
  digitalWrite(ENABLE_LED_PIN, LOW);
  pinMode(ENABLE_LED_PIN, OUTPUT);

  pinMode(RUN_PIN, INPUT_PULLUP);
  pinMode(GUARD_PIN, INPUT_PULLUP);

  Serial.begin(9600);

  Serial.println("Week 3 - Integrated Capstone");
  Serial.println("Machine Enable Controller");
  Serial.println("F = activate simulated fault");
  Serial.println("C = clear simulated fault");
  Serial.println("R and G are TRUE when buttons are pressed");
}

void loop() {
  // Process simulated fault commands.
  while (Serial.available() > 0) {
    char command = Serial.read();

    if (command == 'F' || command == 'f') {
      faultActive = true;
      Serial.println("FAULT ACTIVATED");
    }
    else if (command == 'C' || command == 'c') {
      faultActive = false;
      Serial.println("FAULT CLEARED");
    }
  }

  // Normalize active-LOW physical inputs.
  bool runRequested = (digitalRead(RUN_PIN) == LOW);
  bool guardClosed = (digitalRead(GUARD_PIN) == LOW);

  // Machine-enable Boolean expression.
  bool machineEnabled =
      runRequested && guardClosed && !faultActive;

  digitalWrite(
    ENABLE_LED_PIN,
    machineEnabled ? HIGH : LOW
  );

  // Report the controller state.
  Serial.print("R=");
  Serial.print(runRequested);

  Serial.print(" G=");
  Serial.print(guardClosed);

  Serial.print(" F=");
  Serial.print(faultActive);

  Serial.print(" M=");
  Serial.println(machineEnabled);

  delay(250);
}
