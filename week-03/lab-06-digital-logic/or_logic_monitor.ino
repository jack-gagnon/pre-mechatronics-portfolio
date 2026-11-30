
const int buttonAPin = 2;
const int buttonBPin = 3;
const int ledPin = 8;

void setup() {
  // Keep output LOW before enabling D8
  digitalWrite(ledPin, LOW);
  pinMode(ledPin, OUTPUT);

  // Both buttons use active-LOW inputs
  pinMode(buttonAPin, INPUT_PULLUP);
  pinMode(buttonBPin, INPUT_PULLUP);

  Serial.begin(9600);

  Serial.println("Week 3 - Lab 6");
  Serial.println("Configuration: OR Logic");
  Serial.println("LED ON when either button is pressed");
}

void loop() {
  // Normalize physical button states
  bool buttonA = (digitalRead(buttonAPin) == LOW);
  bool buttonB = (digitalRead(buttonBPin) == LOW);

  // Boolean OR
  bool ledState = buttonA || buttonB;

  digitalWrite(ledPin, ledState ? HIGH : LOW);

  Serial.print("A=");
  Serial.print(buttonA);
  Serial.print(" B=");
  Serial.print(buttonB);
  Serial.print(" OR=");
  Serial.println(ledState);

  delay(250);
}
