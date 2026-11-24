
const int buttonPin = 2;

void setup() {
  Serial.begin(9600);

  // External 9.95 kΩ pull-down resistor
  pinMode(buttonPin, INPUT);

  Serial.println("Week 3 - Digital Input Laboratory");
  Serial.println("Configuration: External pull-down");
}

void loop() {
  int buttonState = digitalRead(buttonPin);

  if (buttonState == HIGH) {
    Serial.println("HIGH - Button pressed");
  } else {
    Serial.println("LOW - Button released");
  }

  delay(250);
}
