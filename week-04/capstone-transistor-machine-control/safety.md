# Week 4 Integrated Capstone — Safety Assessment

## Project

**Title:** Transistor Drivers and Safe Machine Control
**Hardware:** Arduino Uno, S8050 NPN transistor, physical START button, red LED, resistors, breadboard
**Supply:** USB-powered Arduino
**Application:** Educational low-voltage control prototype

## 1. Safety scope

This project demonstrates machine-control concepts using a low-voltage LED-based output.

The prototype is not safety-rated and must not be used to control hazardous machinery, industrial actuators, or equipment requiring a safety-certified control system.

No real relay coil, motor, external power supply, or mains-voltage load was connected during the capstone.

## 2. Pre-power inspection

Before energizing the completed circuit, the following checks were performed:

- START pushbutton contact arrangement verified by DMM continuity testing.
- Pushbutton securely installed across the breadboard center trench.
- START input connected to Arduino D2 and GND for INPUT_PULLUP operation.
- S8050 transistor placement and connections visually inspected.
- Base resistor and LED series resistor connections checked.
- Arduino 5 V and GND connections visually verified.
- Breadboard checked for loose jumpers and unintended connections.
- DMM probes removed before initial power application.
- Bare relay, motor, and external supply confirmed disconnected.
- Pre-power circuit photograph saved.

No concerns were reported during the final pre-power inspection.

## 3. Powered-test precautions

- Used the Arduino USB supply only.
- Kept the bare relay and motor disconnected.
- Verified STOPPED and LED OFF before initial operation.
- Monitored for unexpected illumination, resets, heating, or USB disconnections.
- Used DMM voltage mode when probing energized circuits.
- Removed DMM probes before changing controller states.
- Avoided placing DMM probes across adjacent breadboard connections.
- Returned the controller to STOPPED after electrical measurements.
- Preserved the original demonstration recording.

No unexpected heating, resets, or electrical abnormalities were reported during functional and electrical verification.

## 4. Control-state safeguards

### Default startup behavior

The controller initializes into STOPPED and commands D8 LOW.

Observed testing confirmed the output remained OFF during normal startup.

### START input validation

The START button uses an internal pull-up and a 50 ms debounce interval.

The controller requires a released button before accepting a fresh press that initiates RUNNING.

### Fault handling

An asserted FAULT commands the output OFF and blocks START requests.

Clearing the simulated fault condition does not automatically clear the fault latch.

RESET is rejected while the simulated fault remains active.

Following CLEAR and RESET, the controller returns to STOPPED, not RUNNING.

### Power-restoration behavior

The controller was tested with START held continuously during USB power restoration.

It remained STOPPED with the LED OFF.

After START was released, the controller became armed without energizing the output.

A subsequent deliberate press initiated RUNNING.

These observations verify the intended software behavior under the tested conditions, not safety-rated restart prevention.

## 5. Residual hazards and limitations

| Hazard or limitation | Potential consequence | Required precaution |
|---|---|---|
| Breadboard wiring short | Excess current, heating, or USB power interruption | Disconnect power and correct wiring |
| Incorrect DMM mode | Unintended short circuit | Verify voltage mode and lead sockets before powered probing |
| Shorted S8050 collector-emitter junction | LED or connected load could remain energized despite STOP | Remove physical power; do not depend on firmware |
| Arduino firmware hang or failure | Control state may not respond to commands | Disconnect power; use independent protection in real systems |
| Floating or uncontrolled output during some startup conditions | Possible unintended transistor operation | Evaluate external hardware biasing and power-up behavior |
| No independent emergency stop | Software faults cannot be independently interrupted | Never apply the prototype to hazardous equipment |
| No physical relay-driver validation | Inductive switching behavior remains unverified | Do not claim relay-coil or motor-control performance |
| Bare relay connection incompatibility | Unreliable or unsafe electrical connection | Leave bare relay disconnected until suitable mounting hardware is available |

## 6. Shutdown procedure

1. Issue the `S` command when the controller is responsive.
2. Verify STOPPED is reported and the LED is OFF.
3. Disconnect Arduino USB power.
4. Confirm the Arduino power indicator is OFF.
5. Remove or adjust wiring only after disconnecting power.
6. Store the circuit where exposed conductors cannot contact other electrical equipment.

If the LED remains ON unexpectedly or the controller is unresponsive, disconnect USB power directly rather than relying on software STOP.

## 7. Requirements before operating a real machine

Before adapting these concepts to industrial machinery, the system would require a separate engineering safety assessment, including:

- Applicable machinery safety standards and regulatory requirements.
- Risk assessment of hazardous motion, stored energy, and foreseeable faults.
- Properly rated components and protective devices.
- Independent emergency-stop and protective-interlock functions where required.
- Suitable safety architecture, diagnostics, and fault tolerance.
- Verified prevention of unintended restart.
- Qualified design review, installation, commissioning, and validation.

A software-controlled Arduino output alone is not sufficient for these purposes.

## 8. Completion status

- Pre-power inspection: PASS
- START input verification: PASS
- Startup OFF-state verification: PASS
- STOP and FAULT functional tests: PASS
- Fault clearance and RESET tests: PASS
- Held-START power-restoration test: PASS
- Electrical voltage measurements: PASS
- LED-based demonstration: PASS
- Physical relay or motor validation: NOT PERFORMED

## Conclusion

The capstone followed appropriate precautions for its educational low-voltage configuration and completed its planned functional and electrical tests without reported abnormalities.

The results demonstrate the tested prototype's behavior but do not qualify it as a safety-rated machine-control system.