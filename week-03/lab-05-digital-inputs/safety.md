
# Week 3 — Lab 5: Digital Inputs and Pull Resistors
## Electrical Safety Record

### 1. Purpose

This document records the safety procedures and risk controls used during the digital-input laboratory.

The experiment involved:

1. Constructing an external pull-down circuit.
2. Configuring an Arduino internal pull-up circuit.
3. Measuring voltage, resistance, and continuity.
4. Simulating a disconnected signal wire.
5. Restoring and verifying normal circuit operation.

The laboratory used low-voltage DC circuitry powered through an Arduino Uno USB connection.

No motors, relays, mains-voltage equipment, or other actuators were connected.

---

## 2. Equipment

| Equipment | Description |
|---|---|
| Microcontroller | ELEGOO Arduino Uno |
| Power source | USB connection |
| Reference supply voltage | Approximately 4.46 V |
| Breadboard | Solderless |
| Pushbutton | Normally-open, four-terminal |
| External resistor | 9.95 kΩ |
| Measurement equipment | Digital multimeter |
| Digital input | Arduino D2 |

All testing was limited to the low-voltage digital-input circuit.

---

## 3. Hazard Assessment

| Hazard | Potential consequence | Control |
|---|---|---|
| Accidental short between 5V and GND | Excessive current, component or USB-port damage | Verify wiring before power-up |
| Incorrect pushbutton terminal selection | Unexpected switching or unintended connections | Perform unpowered continuity checks |
| Resistance measurement on energized circuit | Incorrect readings or instrument damage | Disconnect USB before resistance testing |
| Incorrect DMM configuration | Incorrect measurements or possible short circuit | Use appropriate measurement mode and sockets |
| Loose jumper contacting another node | Short circuit or unexpected logic state | Isolate disconnected conductors |
| Circuit rewiring under power | Unexpected connections or component damage | Disconnect USB before modifying wiring |
| Misinterpreting digital logic | Incorrect controller response | Verify physical and logical states independently |
| Assuming a valid logic state proves sensor health | Undetected wiring fault | Perform controlled fault analysis |
| Using a non-safety-rated input as a protective interlock | Failure to prevent hazardous operation | Do not use this laboratory circuit for safety-critical machinery |

---

## 4. Power Isolation Procedure

Before modifying the circuit:

1. Disconnect Arduino USB.
2. Confirm the circuit is no longer externally powered.
3. Identify the conductors being added, removed, or repositioned.
4. Make the intended wiring changes.
5. Verify the relevant connections.
6. Reconnect USB only after the circuit has passed the appropriate inspection.

This procedure was followed during the conversion between pull-down and pull-up configurations and during the open-wire fault simulation.

---

## 5. Resistance and Continuity Measurement Safety

Resistance and continuity measurements were performed only with Arduino USB disconnected.

Where necessary, jumper ends were also disconnected from Arduino pins to isolate the passive breadboard circuit.

This reduced the risk of:

- Applying the DMM's resistance-test current to an energized circuit.
- Measuring unintended paths through Arduino electronics.
- Misinterpreting readings caused by parallel circuit paths.

### Recorded Verification Measurements

**External pull-down configuration**

| Measurement | Result |
|---|---|
| Pushbutton released | OL |
| Pushbutton pressed | 0.0 Ω |
| Pull-down path | 9.95 kΩ |

**Internal pull-up configuration**

| Measurement | Result |
|---|---|
| Pushbutton released | OL |
| Pushbutton pressed | 0.3 Ω, continuity beep |

The measurements were consistent with the intended switch behavior.

---

## 6. Voltage Measurement Safety

Powered voltage measurements were made using the DMM in DC voltage mode.

The voltage probes were applied across the digital-input node and ground.

### External Pull-Down Measurement Points

- Positive probe: I22.
- Negative probe: I26.

### Internal Pull-Up Measurement Points

- Positive probe: I22.
- Negative probe: H26.

The DMM voltage and COM sockets were used for voltage measurements.

The current-measurement sockets were not required.

### Precautions

- Verify the DMM mode before connecting probes.
- Avoid bridging adjacent breadboard nodes with a probe tip.
- Keep probe placement controlled.
- Do not move circuit jumpers while powered.
- Disconnect USB before changing the circuit configuration.

---

## 7. External Pull-Down Resistor Safety

The measured external pull-down resistance was:

`R = 9.95 kΩ`

Using the reference Arduino supply voltage:

`V = 4.46 V`

The expected resistor current while the pushbutton is pressed is:

`I = V/R`

`I = 4.46/9950`

**I ≈ 0.448 mA**

The expected resistor power dissipation is:

`P = V²/R`

`P = 4.46²/9950`

**P ≈ 2.00 mW**

Assuming a 0.25 W resistor rating:

`Utilization = (0.00200/0.25) × 100`

**Utilization ≈ 0.80%**

The predicted dissipation is comfortably below the assumed power rating.

The actual resistor wattage marking or manufacturer specification was not independently verified during this laboratory.

---

## 8. Internal Pull-Up Circuit Safety

The external resistor was removed before using the Arduino's internal pull-up resistor.

The internal pull-up provides a relatively weak connection between D2 and the positive supply.

Pressing the pushbutton connects D2 to ground through the intended input circuit.

Using the assumed internal pull-up resistance range of 20–50 kΩ:

**Predicted pressed-state current: 89.2–223 µA**

This is a low-current connection established through the internal resistor.

The pushbutton was not wired to directly short the Arduino's 5V and GND supply pins.

The physical configuration was verified through unpowered continuity testing before USB was connected.

---

## 9. Controlled Open-Wire Fault Simulation

### Objective

Simulate a broken signal wire without creating an intentional supply short or connecting hazardous equipment.

### Fault Introduction

With Arduino USB disconnected:

1. The D2 signal jumper was removed from J22.
2. Its Arduino D2 end remained connected.
3. The loose breadboard end was kept isolated.
4. The pushbutton and ground wiring were left unchanged.
5. The existing internal pull-up sketch remained installed.

### Powered Test

The Arduino was powered through USB.

The pushbutton was operated while the signal wire remained disconnected.

The Serial Monitor continued reporting HIGH, as predicted.

No unexpected behavior was observed.

### Fault-Test Completion

After the experiment:

1. Arduino USB was disconnected.
2. The D2 signal jumper was restored to J22.
3. Wiring connections were verified.
4. Arduino USB was reconnected.
5. Normal operation was verified through three switching trials.
6. Arduino USB was disconnected again.

### Safety Result

The controlled fault demonstrated a diagnostic limitation without requiring an electrical short circuit or connection to a hazardous actuator.

---

## 10. Functional Safety Considerations

This laboratory circuit is suitable for educational digital-input experiments.

It is not a safety-rated industrial control system.

The open-wire experiment demonstrated that a disconnected sensor wire may produce the same digital reading as a valid normal operating state.

A controller could therefore misinterpret a wiring failure if it relies only on a single HIGH or LOW signal.

### Possible Industrial Design Measures

Depending on the required safety function and risk assessment, industrial systems may use:

- Normally-closed contacts.
- Redundant input channels.
- Monitored wiring circuits.
- End-of-line resistor supervision.
- Fault-detection diagnostics.
- Safety relays or safety controllers.
- Appropriate safety-rated components and validated system architectures.

A normally-closed contact may help certain open-wire faults result in a stop request, but its use alone does not guarantee adequate fault coverage or functional safety.

No industrial safety certification or compliance testing was performed during this laboratory.

---

## 11. Emergency Response

If an unexpected event occurs during future experiments:

1. Disconnect the USB power source when safe to do so.
2. Avoid touching components that may be overheated.
3. Inspect the circuit for accidental shorts, damaged insulation, or incorrect connections.
4. Do not restore power until the cause is understood and corrected.
5. Replace damaged components rather than attempting to reuse them without verification.

For any experiment involving mains power, industrial voltage levels, or hazardous motion, a separate safety procedure and suitable supervision would be required.

---

## 12. Final Safety Verification

| Verification | Recorded result |
|---|---|
| External pull-down circuit checked before powering | Yes |
| Internal pull-up circuit checked before powering | Yes |
| Resistance measurements performed unpowered | Yes |
| Arduino isolated during relevant resistance checks | Yes |
| Loose signal wire isolated during fault test | Yes |
| Open-wire fault simulated without a supply short | Yes |
| Normal operation verified following restoration | Yes |
| Unexpected overheating or damage reported | No |
| Motors or hazardous actuators connected | No |
| Arduino USB disconnected at experiment completion | Yes |

---

## 13. Safety Conclusions

The laboratory was completed using low-voltage DC circuitry, unpowered resistance verification, and controlled power application.

The external pull-down resistor's predicted power dissipation was approximately 2.00 mW, substantially below its assumed 0.25 W rating.

The internal pull-up configuration provided a low-current switching path to ground.

The open-wire fault was introduced and removed while Arduino USB was disconnected.

Normal switching functionality was verified after restoring the signal wire.

**The primary safety lesson is that electrical correctness, reliable signal interpretation, and functional safety are related but distinct requirements.**

A valid digital reading does not guarantee that a remote sensor or its wiring is intact.

---

## 14. Related Documents

- [Lab Overview](README.md)
- [Analytical Predictions](predictions.md)
- [Experimental Measurements](measurements.md)
- [Troubleshooting](troubleshooting.md)
