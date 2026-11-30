
const int buttonAPin = 2;
const int buttonBPin = 3;
const int ledPin = 8;

void setup() {
  // Establish a LOW output latch before enabling D8
  digitalWrite(ledPin, LOW);
  pinMode(ledPin, OUTPUT);

  // Both pushbuttons connect their inputs to GND
  pinMode(buttonAPin, INPUT_PULLUP);
  pinMode(buttonBPin, INPUT_PULLUP);

  Serial.begin(9600);

  Serial.println("Week 3 - Lab 6");
  Serial.println("Configuration: AND Logic");
  Serial.println("LED ON only when both buttons are pressed");
}

void loop() {
  // Convert active-LOW inputs into pressed-state variables
  bool buttonA = (digitalRead(buttonAPin) == LOW);
  bool buttonB = (digitalRead(buttonBPin) == LOW);

  // Boolean AND operation
  bool ledState = buttonA && buttonB;

  digitalWrite(ledPin, ledState ? HIGH : LOW);

  Serial.print("A=");
  Serial.print(buttonA);
  Serial.print(" B=");
  Serial.print(buttonB);
  Serial.print(" AND=");
  Serial.println(ledState);

  delay(250);
}
