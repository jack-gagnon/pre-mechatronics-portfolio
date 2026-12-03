
const int TRANSISTOR_BASE_PIN = 8;

const unsigned long SWITCH_INTERVAL_MS = 3000;

bool outputHigh = false;
unsigned long lastSwitchTime = 0;

void setup() {
  // Establish LOW before enabling the output.
  digitalWrite(TRANSISTOR_BASE_PIN, LOW);
  pinMode(TRANSISTOR_BASE_PIN, OUTPUT);

  Serial.begin(9600);

  Serial.println("Week 4 - Lab 7");
  Serial.println("S8050 Transistor Switching");
  Serial.println("D8 LOW: Transistor OFF");
  Serial.println("D8 HIGH: Transistor ON");

  lastSwitchTime = millis();
}

void loop() {
  unsigned long currentTime = millis();

  if (currentTime - lastSwitchTime >= SWITCH_INTERVAL_MS) {
    lastSwitchTime = currentTime;

    outputHigh = !outputHigh;

    digitalWrite(
      TRANSISTOR_BASE_PIN,
      outputHigh ? HIGH : LOW
    );

    Serial.print("D8=");
    Serial.print(outputHigh ? "HIGH" : "LOW");

    Serial.print(" | Expected LED=");
    Serial.println(outputHigh ? "ON" : "OFF");
  }
}
