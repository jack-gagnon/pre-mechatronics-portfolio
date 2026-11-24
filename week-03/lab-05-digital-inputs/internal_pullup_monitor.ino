
const int buttonPin = 2;

void setup() {
  Serial.begin(9600);

  // Enable Arduino's internal pull-up resistor
  pinMode(buttonPin, INPUT_PULLUP);

  Serial.println("Week 3 - Digital Input Laboratory");
  Serial.println("Configuration: Internal pull-up");
}

void loop() {
  int buttonState = digitalRead(buttonPin);

  if (buttonState == LOW) {
    Serial.println("LOW - Button pressed");
  } else {
    Serial.println("HIGH - Button released");
  }

  delay(250);
}
