
/*
  Week 4 Integrated Capstone
  Transistor Drivers and Machine-Control Logic

  D2: START pushbutton, INPUT_PULLUP
  D8: S8050 transistor / red LED output

  Serial commands:
    S = STOP
    F = Assert simulated fault
    C = Clear simulated fault condition
    R = RESET latched fault

  Educational prototype only.
  Not a safety-rated machine controller.
*/

#include <ctype.h>

const uint8_t START_PIN = 2;
const uint8_t OUTPUT_PIN = 8;

const unsigned long DEBOUNCE_MS = 50;

enum MachineState {
  STOPPED,
  RUNNING,
  FAULT
};

MachineState state = STOPPED;

bool faultActive = false;
bool startArmed = false;

// Debounce tracking
bool lastRawStart = HIGH;
bool stableStart = HIGH;
unsigned long lastRawChangeAt = 0;

void applyOutput() {
  bool outputEnabled =
    (state == RUNNING) && !faultActive;

  digitalWrite(
    OUTPUT_PIN,
    outputEnabled ? HIGH : LOW
  );
}

void setState(MachineState nextState) {
  state = nextState;
  applyOutput();

  switch (state) {
    case STOPPED:
      Serial.println(
        "STATE: STOPPED | OUTPUT: OFF"
      );
      break;

    case RUNNING:
      Serial.println(
        "STATE: RUNNING | OUTPUT: ON"
      );
      break;

    case FAULT:
      Serial.println(
        "STATE: FAULT | OUTPUT: OFF"
      );
      break;
  }
}

void disarmStart() {
  startArmed = false;
}

void handleStartButton() {
  bool rawStart = digitalRead(START_PIN);

  // Detect raw contact changes.
  if (rawStart != lastRawStart) {
    lastRawChangeAt = millis();
    lastRawStart = rawStart;
  }

  // Wait until the raw level has been stable.
  if (millis() - lastRawChangeAt < DEBOUNCE_MS) {
    return;
  }

  // Accept a new debounced state.
  if (rawStart != stableStart) {
    stableStart = rawStart;

    if (stableStart == LOW) {
      // A fresh, debounced press.
      if (state == STOPPED &&
          !faultActive &&
          startArmed) {

        disarmStart();
        setState(RUNNING);
      }
    }
  }

  // Arm whenever START has been stably
  // released and the controller is eligible.
  //
  // This also handles startup when START
  // was already released.
  if (state == STOPPED &&
      !faultActive &&
      rawStart == HIGH &&
      stableStart == HIGH) {

    if (!startArmed) {
      startArmed = true;
      Serial.println(
        "START armed: button released"
      );
    }
  }

  // Never arm while the button is held.
  if (stableStart == LOW &&
      state != RUNNING) {
    disarmStart();
  }
}

void handleSerial() {
  while (Serial.available() > 0) {
    char command =
      toupper((unsigned char)Serial.read());

    switch (command) {

      case 'S':
        disarmStart();

        if (state != FAULT) {
          setState(STOPPED);
        } else {
          applyOutput();
          Serial.println(
            "STOP received; fault remains latched"
          );
        }
        break;

      case 'F':
        faultActive = true;
        disarmStart();
        setState(FAULT);

        Serial.println(
          "FAULT CONDITION ACTIVE"
        );
        break;

      case 'C':
        faultActive = false;
        disarmStart();
        applyOutput();

        Serial.println(
          "FAULT CONDITION CLEARED"
        );
        Serial.println(
          "Fault latch still requires RESET"
        );
        break;

      case 'R':
        if (state == FAULT && !faultActive) {
          disarmStart();
          setState(STOPPED);

          Serial.println(
            "RESET accepted"
          );
        } else {
          Serial.println(
            "RESET rejected"
          );
        }
        break;

      default:
        if (command != '\n' &&
            command != '\r') {
          Serial.println(
            "Unknown command"
          );
        }
        break;
    }
  }
}

void setup() {
  // Establish a defined OFF command
  // before configuring the output.
  digitalWrite(OUTPUT_PIN, LOW);
  pinMode(OUTPUT_PIN, OUTPUT);

  pinMode(START_PIN, INPUT_PULLUP);

  Serial.begin(9600);

  state = STOPPED;
  faultActive = false;
  startArmed = false;

  lastRawStart = digitalRead(START_PIN);
  stableStart = lastRawStart;
  lastRawChangeAt = millis();

  applyOutput();

  Serial.println();
  Serial.println(
    "WEEK 4 MACHINE CONTROL CAPSTONE"
  );
  Serial.println(
    "Startup: STOPPED, OUTPUT OFF"
  );
  Serial.println(
    "Commands: S=STOP, F=FAULT, C=CLEAR, R=RESET"
  );
  Serial.println(
    "Release START, then press to RUN"
  );
}

void loop() {
  handleSerial();
  handleStartButton();
  applyOutput();
}
