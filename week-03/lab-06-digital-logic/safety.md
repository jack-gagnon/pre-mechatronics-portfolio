
# Week 3 — Lab 6: Digital Logic Implementation
## Electrical Safety Record

### 1. Purpose

This document records the safety procedures, hazard assessments, and electrical verification practices used during Week 3, Lab 6.

The experiment involved:

1. Constructing two digital-input circuits using normally-open pushbuttons.
2. Configuring Arduino internal pull-up resistors.
3. Constructing an LED output circuit with a current-limiting resistor.
4. Implementing Boolean AND and OR logic.
5. Measuring electrical resistance, diode forward voltage, and digital output voltage.
6. Recording experimental demonstrations.
7. Safely shutting down the circuit.

All experiments were performed using low-voltage DC circuitry powered by an Arduino Uno through USB.

No motors, relays, mains-voltage equipment, or hazardous actuators were connected.

---

## 2. Equipment and Operating Conditions

| Component | Specification |
|---|---|
| Microcontroller | ELEGOO Arduino Uno |
| Power supply | Arduino USB |
| Reference supply voltage | Approximately 4.46 V |
| Breadboard | Solderless |
| Pushbutton A | Normally open |
| Pushbutton B | Normally open |
| Digital input A | Arduino D2 |
| Digital input B | Arduino D3 |
| Digital output | Arduino D8 |
| LED | Red |
| Series resistor | 328.5 Ω, measured |
| Measurement equipment | Digital multimeter |
| Serial Monitor | 9600 baud |

The reference voltage was obtained during earlier laboratory work.

The supply voltage was not independently measured during every Lab 6 test.

---

## 3. Hazard Assessment

| Hazard | Potential consequence | Preventive control |
|---|---|---|
| Direct short between supply and ground | Excessive current or equipment damage | Inspect connections before power-up |
| Incorrect breadboard jumper placement | Unintended electrical connections | Trace nodes and verify continuity |
| Shorted Arduino output | Excessive pin current or component damage | Check output circuit before power-up |
| LED installed without current limiting | Excessive LED and output-pin current | Install and verify series resistor |
| Reversed LED polarity | LED fails to illuminate | Verify polarity using diode-test mode |
| Resistance testing on energized circuitry | Incorrect readings or instrument damage | Disconnect USB before resistance testing |
| Incorrect DMM socket or mode | Unintended short or invalid measurement | Use appropriate sockets and measurement settings |
| Loose jumper contacting another conductor | Short circuit or incorrect input state | Inspect and secure all jumpers |
| Rewiring while powered | Unexpected circuit conditions | Disconnect USB before modifying hardware |
| Incorrect active-LOW interpretation | Unintended output activation | Normalize input states and verify truth tables |
| Treating logic demonstration as a safety device | Inadequate protection from hazardous motion | Do not use this circuit as a safety-rated controller |

---

## 4. Initial Bench Safety Inspection

Before beginning construction:

- Arduino USB was disconnected.
- Two pushbuttons were available.
- The red LED was visually undamaged.
- The current-limiting resistor was available.
- The DMM was available.
- No visible equipment damage or unexpected concerns were reported.

The previous Lab 5 jumper wiring was removed.

The existing pushbutton at rows 20–22 was retained as Pushbutton A.

---

## 5. Power Isolation

The Arduino USB connection was disconnected before:

- Installing the second pushbutton.
- Adding input and ground jumpers.
- Correcting the unintended H26–H32 jumper.
- Installing the LED and series resistor.
- Performing passive resistance and continuity measurements.
- Reconnecting isolated Arduino jumper ends.

### Power Isolation Procedure

1. Disconnect Arduino USB.
2. Confirm the circuit is unpowered.
3. Identify the intended wiring changes.
4. Perform the changes.
5. Inspect the circuit.
6. Conduct appropriate unpowered verification.
7. Restore power only after checks pass.

This procedure reduced the likelihood of accidental shorts during assembly.

---

## 6. Pushbutton and Input Circuit Safety

Both pushbuttons were configured as normally-open switches connected between their respective Arduino inputs and ground.

The Arduino's internal pull-up resistors established the released-state HIGH voltages.

### Electrical Configuration

| Input | Arduino pin | Released | Pressed |
|---|---|---|---|
| A | D2 | HIGH | LOW |
| B | D3 | HIGH | LOW |

Neither switch was intended to directly connect the Arduino's positive supply pin to ground.

When a button was pressed, current was limited by the corresponding internal pull-up resistor.

### Estimated Pull-Up Current

Using the previously established supply reference of 4.46 V and an assumed internal pull-up resistance of 20–50 kΩ:

`I = V/R`

At 50 kΩ:

**I ≈ 89.2 µA**

At 20 kΩ:

**I ≈ 223 µA**

Each pressed switch was therefore expected to draw approximately 89.2–223 µA through its internal pull-up resistor.

This current was calculated rather than directly measured.

---

## 7. Unintended Jumper Connection

### Observation

An extra jumper was initially installed between H26 and H32.

This connection would have tied the Arduino D3 input directly to ground, bypassing Pushbutton B.

### Safety Assessment

In the intended `INPUT_PULLUP` configuration, such a connection would normally hold D3 LOW through the internal pull-up resistance.

The primary consequence would have been incorrect input-state interpretation rather than a direct power-supply short.

However, unintended connections should always be corrected before applying power because their effects depend on the complete circuit configuration.

### Corrective Action

The H26–H32 jumper was removed while USB remained disconnected.

### Verification

The corrected input circuit was tested using an unpowered DMM continuity check.

Pushbutton B produced:

- Released: OL.
- Pressed: 0.2 Ω.

The correction was completed before the circuit was powered.

**No powered malfunction resulted from the unintended jumper.**

---

## 8. Resistance and Continuity Measurement Safety

Resistance and continuity tests were performed only while the Arduino was unpowered.

Where necessary, jumper ends were disconnected from Arduino pins to isolate passive components.

### Recorded Input Measurements

| Test | Measured result |
|---|---|
| Pushbutton A, released | OL |
| Pushbutton A, pressed | 0.2 Ω |
| Pushbutton B, released | OL |
| Pushbutton B, pressed | 0.0 Ω |
| D2-to-ground, A released | OL |
| D2-to-ground, A pressed | 0.3 Ω |
| D3-to-ground, B released | OL |
| D3-to-ground, B pressed | 0.2 Ω |

These results verified the intended switching paths.

### Safety Requirements

- Disconnect all external power before resistance measurements.
- Select the correct resistance or continuity mode.
- Use the appropriate DMM test sockets.
- Avoid contacting multiple adjacent nodes unintentionally.
- Restore Arduino connections only after testing is complete.

---

## 9. LED Output Safety

### 9.1 Current-Limiting Resistor

A measured 328.5 Ω resistor was installed in series with the LED.

The output path was:

`Arduino D8 → 328.5 Ω resistor → Red LED → GND`

This prevented the LED from being connected directly across the digital output and ground without current limiting.

### 9.2 LED Polarity Verification

Before power was applied, the LED was tested using the DMM's diode-test mode.

| Test | Measured result |
|---|---|
| Forward diode test | 1.81 V |
| Reverse diode test | OL |

The results were consistent with the intended LED polarity.

### 9.3 Short-Circuit Verification

The resistance measurement between the output and ground nodes returned OL.

No unintended direct short was detected under the DMM's test conditions.

---

## 10. LED Current and Resistor Power

The measured Arduino D8 HIGH voltage was:

`VOH = 4.24 V`

The measured series resistance was:

`R = 328.5 Ω`

The diode-test forward voltage was:

`VF = 1.81 V`

### Estimated LED Current

`I ≈ (VOH - VF) / R`

`I ≈ (4.24 - 1.81) / 328.5`

**I ≈ 7.40 mA**

This value was estimated, not directly measured.

The LED's actual forward voltage under normal operating current may differ from the diode-test reading.

### Estimated Resistor Power

`P = I²R`

`P ≈ (0.007397)² × 328.5`

**P ≈ 18.0 mW**

Assuming a 0.25 W resistor rating:

`Utilization ≈ (0.0180 / 0.25) × 100`

**Estimated utilization: approximately 7.2%**

This is comfortably below the assumed resistor rating.

The actual manufacturer-specified resistor rating was not independently verified.

---

## 11. Powered Voltage Measurement Safety

The Arduino output voltage was measured using the DMM in DC voltage mode.

### Measurement Points

| Probe | Breadboard hole |
|---|---|
| Positive | I40 |
| Negative | I44 |

The DMM voltage and COM sockets were used.

The current-measurement sockets were not required.

### Precautions

- Confirm DC voltage mode before connecting probes.
- Avoid bridging adjacent breadboard nodes.
- Keep probe positions stable during measurements.
- Operate pushbuttons without moving circuit jumpers.
- Remove probes before changing the Arduino program or wiring.

### Recorded Output Voltages

| Output condition | Measured voltage |
|---|---:|
| LOW | 0.0000–0.0028 V |
| HIGH | 4.2400 V |

These readings were consistent with the expected LED switching behavior.

---

## 12. Software and Output-State Safety

### 12.1 Initial Output State

Both Arduino sketches established a LOW output latch before enabling D8 as an output:

```cpp id="ywtj5q"
digitalWrite(ledPin, LOW);
pinMode(ledPin, OUTPUT);
```

This supported the intended initial OFF state.

The laboratory did not characterize all possible electrical behavior during reset or bootloader execution.

### 12.2 Input-State Normalization

Both active-LOW inputs were converted into logical pressed-state variables:

```cpp id="h3h2eg"
bool buttonA = (digitalRead(buttonAPin) == LOW);
bool buttonB = (digitalRead(buttonBPin) == LOW);
```

This helped prevent confusion between electrical LOW and logical FALSE.

### 12.3 Boolean Output Verification

The AND program required both buttons pressed to illuminate the LED.

The OR program required at least one button pressed.

All four truth-table combinations were verified for each program.

No unexpected output behavior was reported.

---

## 13. Demonstration Recording Safety

Two demonstrations were recorded:

1. AND logic.
2. OR logic.

For each demonstration:

- The wiring remained unchanged.
- The Arduino was powered through USB.
- The corresponding sketch was uploaded.
- The input states were demonstrated.
- The LED returned to OFF after both buttons were released.
- Arduino USB was disconnected after recording.

Both recordings were converted to MP4 for GitHub documentation.

Original MOV recordings were retained locally and excluded from Git.

---

## 14. Functional Safety Limitations

This laboratory demonstrates elementary digital control logic.

It is not a safety-rated system.

The AND circuit must not be treated as a certified two-hand safety controller.

The OR circuit must not be used as an industrial emergency-stop function without an appropriate safety architecture.

An Arduino input configured with an internal pull-up may interpret a disconnected signal wire as a released normally-open pushbutton.

A valid logical reading therefore does not necessarily confirm sensor or wiring integrity.

Industrial safety-related control functions may require:

- Risk assessment.
- Safety-rated input devices.
- Redundant channels.
- Fault monitoring.
- Safety controllers or relays.
- Defined safe states.
- Appropriate hardware architecture.
- Validation against applicable safety requirements.

These measures were outside the scope of Lab 6.

---

## 15. Response to Unexpected Electrical Behavior

If unexpected behavior occurs during future experiments:

1. Stop operating the circuit.
2. Disconnect USB when safe to do so.
3. Inspect wiring and component polarity.
4. Check for direct shorts using an unpowered DMM.
5. Verify that the Arduino sketch matches the intended circuit.
6. Correct any identified faults with power removed.
7. Perform the pre-power inspection again.
8. Restore power and verify normal operation.

If components become unusually hot, emit smoke, or show visible damage, disconnect power and do not reuse them until their condition has been assessed.

---

## 16. Final Safety Verification

| Verification | Recorded result |
|---|---|
| Bench inspection completed | Yes |
| Pushbuttons verified before power-up | Yes |
| Unintended jumper corrected while unpowered | Yes |
| Arduino isolated during passive measurements | Yes |
| LED polarity verified | Yes |
| Current-limiting resistor verified | Yes |
| Output short check completed | Yes |
| AND logic function verified | Yes |
| OR logic function verified | Yes |
| Output voltage measured | Yes |
| Unexpected powered failures | None reported |
| Hazardous actuators connected | No |
| USB disconnected after final recording | Yes |

---

## 17. Safety Conclusions

Week 3, Lab 6 was completed using low-voltage digital-input and LED-output circuitry.

The principal safety achievements were:

1. Identifying and correcting an unintended electrical connection before applying power.
2. Verifying individual switch operation through unpowered continuity measurements.
3. Confirming LED polarity and series resistance.
4. Estimating output current and resistor dissipation.
5. Comparing software logic with physical output behavior.
6. Maintaining power isolation during wiring changes.
7. Returning the circuit to an unpowered state after testing.

**The central safety lesson is that reliable control-system development requires both correct Boolean logic and verified electrical wiring.**

Software correctness does not compensate for unintended physical connections, and basic Arduino logic is not a substitute for safety-rated industrial control hardware.

---

## 18. Related Documents

- [Lab Overview](README.md)
- [Analytical Predictions](predictions.md)
- [Experimental Measurements](measurements.md)
- [Troubleshooting](troubleshooting.md)
