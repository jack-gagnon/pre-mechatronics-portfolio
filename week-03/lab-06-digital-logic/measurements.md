
# Week 3 — Lab 6: Digital Logic Implementation
## Experimental Measurements

### 1. Purpose

This document records the experimental measurements and observations collected during Week 3, Lab 6.

The laboratory implemented Boolean AND and OR logic using:

- Two normally-open pushbuttons.
- Arduino digital inputs D2 and D3.
- Internal pull-up resistors.
- Arduino digital output D8.
- A red LED and 328.5 Ω series resistor.

The experiment verified all four input combinations for each Boolean operation and measured the digital output voltage.

No motor, relay, or hazardous actuator was connected.

---

## 2. Equipment and Measurement Conditions

| Equipment or parameter | Description |
|---|---|
| Microcontroller | ELEGOO Arduino Uno |
| Breadboard | Solderless breadboard |
| Pushbuttons | Two normally-open, four-terminal switches |
| LED | Red |
| Current-limiting resistor | 328.5 Ω, measured |
| Digital multimeter | Handheld DMM |
| Arduino input A | D2 |
| Arduino input B | D3 |
| Arduino output | D8 |
| Power source | USB |
| Reference supply voltage | Approximately 4.46 V |
| Serial Monitor | 9600 baud |
| Software sampling interval | 250 ms |

The 4.46 V reference supply was established during previous laboratory work.

It was not independently measured during each Lab 6 test.

---

## 3. Initial Bench Inspection

Before construction:

| Verification | Recorded result |
|---|---|
| Arduino USB disconnected | Yes |
| Previous Lab 5 circuit present | Yes |
| Available pushbuttons | 2 |
| Red LED available | Yes |
| 328 Ω nominal resistor available | Yes |
| Digital multimeter available | Yes |
| Visible damage or unexpected concerns | None |

The Lab 5 jumper connections were removed.

The existing pushbutton at rows 20–22 was retained and reused as Pushbutton A.

---

## 4. Individual Pushbutton Verification

### 4.1 Pushbutton A

Pushbutton A occupied:

- E20
- F20
- E22
- F22

Unpowered continuity measurements were performed between C20 and H22.

| Physical state | Expected | Measured | Result |
|---|---|---|---|
| Released | OL | OL | Pass |
| Pressed | Approximately 0 Ω | 0.2 Ω | Pass |

The switch correctly opened and closed the intended path.

### 4.2 Pushbutton B

Pushbutton B occupied:

- E30
- F30
- E32
- F32

Unpowered continuity measurements were performed between C30 and H32.

| Physical state | Expected | Measured | Result |
|---|---|---|---|
| Released | OL | OL | Pass |
| Pressed | Approximately 0 Ω | 0.0 Ω | Pass |

Both pushbuttons passed their individual continuity tests.

---

## 5. Dual-Input Circuit Assembly

### 5.1 Final Connections

| Connection | Purpose |
|---|---|
| Arduino D2 → J22 | Input A |
| Arduino D3 → J32 | Input B |
| Arduino GND → J26 | Ground reference |
| D20 → I26 | Ground connection for A |
| D30 → C20 | Ground connection for B |

The D30–C20 connection was used instead of the initially proposed D30–D20 connection.

Because C20 and D20 are electrically common on the same breadboard row, this substitution preserved the intended node connection.

### 5.2 Wiring Correction

An H26–H32 jumper was initially installed in addition to the intended connections.

That jumper would have connected Arduino D3 directly to ground, bypassing Pushbutton B.

The extra jumper was removed while the circuit was unpowered.

The corrected wiring was then tested.

No powered failure occurred from the temporary connection.

---

## 6. Dual-Input Continuity Measurements

The Arduino D2, D3, and GND jumper ends were disconnected from the Arduino during resistance testing.

### Input A

DMM probes:

- Red: I22.
- Black: H26.

Pushbutton B remained released.

| Pushbutton A | Expected | Measured |
|---|---|---|
| Released | OL | OL |
| Pressed | Approximately 0 Ω | 0.3 Ω |

### Input B

DMM probes:

- Red: I32.
- Black: H26.

Pushbutton A remained released.

| Pushbutton B | Expected | Measured |
|---|---|---|
| Released | OL | OL |
| Pressed | Approximately 0 Ω | 0.2 Ω |

### Interpretation

Both inputs passed their respective continuity checks.

Each switch provided a low-resistance connection between its digital-input node and ground when pressed.

With its corresponding switch released, the input-to-ground path was open under the test conditions.

The resistance tests were performed with Arduino USB disconnected and the relevant jumper ends isolated.

---

## 7. LED Circuit Assembly

### 7.1 Final Connections

| Component | Connection |
|---|---|
| LED anode | H42 |
| LED cathode | H44 |
| Series resistor | H40–J42 |
| Arduino D8 | J40 |
| Arduino GND | J44 |

The LED and resistor were connected in series.

The circuit was intended to illuminate the LED when Arduino D8 was driven HIGH.

### 7.2 Unpowered Electrical Verification

The Arduino D8 and ground connections were isolated during passive measurements.

| Test | Expected | Measured | Result |
|---|---|---|---|
| I40–I42 resistance | Approximately 328 Ω | 328.5 Ω | Pass |
| I42–I44 forward diode test | Forward conduction | 1.81 V | Pass |
| I44–I42 reverse diode test | OL | OL | Pass |
| I40–I44 resistance test | No direct short | OL | Pass |

### Interpretation

The resistor measurement verified the intended series resistance.

The forward diode-test result was consistent with a functioning red LED.

The reverse test indicated no conduction under the meter's test conditions.

The output-to-ground resistance check did not identify a direct short.

The 1.81 V diode-test result was not a direct measurement of LED forward voltage during normal powered operation.

---

## 8. Final Pre-Power Inspection

Before applying USB power:

| Verification | Recorded result |
|---|---|
| Arduino D2 connected | Yes |
| Arduino D3 connected | Yes |
| Input ground connected | Yes |
| Arduino D8 connected | Yes |
| LED ground connected | Yes |
| Both pushbuttons released | Yes |
| LED polarity verified | Yes |
| Series resistor verified | Yes |
| Arduino USB disconnected during inspection | Yes |
| Unexpected concerns | None |

The circuit passed the pre-power inspection.

---

## 9. Experiment A — AND Logic

### 9.1 Objective

Verify that the LED illuminates only when both pushbuttons are pressed.

Boolean expression:

`Y = A · B`

Arduino implementation:

```cpp id="hbkldf"
bool ledState = buttonA && buttonB;
```

### 9.2 Initial Software Verification

Sketch:

`and_logic_monitor.ino`

The sketch compiled and uploaded successfully.

Serial Monitor baud rate:

**9600**

With both pushbuttons released, the Arduino reported:

```text id="82cnim"
A=0 B=0 AND=0
```

The LED remained OFF.

No unexpected behavior was observed.

### 9.3 Complete AND Truth Table

| A | B | Expected AND | Observed Serial output | LED |
|---|---|---|---|---|
| 0 | 0 | 0 | `A=0 B=0 AND=0` | OFF |
| 0 | 1 | 0 | `A=0 B=1 AND=0` | OFF |
| 1 | 0 | 0 | `A=1 B=0 AND=0` | OFF |
| 1 | 1 | 1 | `A=1 B=1 AND=1` | ON |

All four input combinations matched the expected truth table.

The LED returned to OFF after both buttons were released.

**Repeated switching trials: 3 of 3 successful.**

No unexpected behavior was reported.

### 9.4 AND Output Voltage Measurements

DMM configuration:

- DC voltage mode.
- Red probe: I40.
- Black probe: I44.

| Input condition | Measured D8 voltage | LED |
|---|---:|---|
| Both released | 0.0000 V | OFF |
| Both pressed | 4.2400 V | ON |
| Both released again | 0.0028 V | OFF |

### 9.5 AND Experimental Conclusion

The physical LED behavior and Serial Monitor readings agreed with the AND truth table.

The measured D8 voltage transitioned from approximately 0 V to 4.24 V when both inputs became logically TRUE.

**AND logic verification: Passed.**

---

## 10. Experiment B — OR Logic

### 10.1 Objective

Verify that the LED illuminates when at least one pushbutton is pressed.

Boolean expression:

`Y = A + B`

Arduino implementation:

```cpp id="o28av2"
bool ledState = buttonA || buttonB;
```

The physical circuit was unchanged.

Only the Arduino program was modified.

### 10.2 Initial Software Verification

Sketch:

`or_logic_monitor.ino`

The sketch compiled and uploaded successfully.

Serial Monitor baud rate:

**9600**

With both pushbuttons released, the Arduino reported:

```text id="1fadvl"
A=0 B=0 OR=0
```

The LED remained OFF.

No unexpected behavior was observed.

### 10.3 Complete OR Truth Table

| A | B | Expected OR | Observed Serial output | LED |
|---|---|---|---|---|
| 0 | 0 | 0 | `A=0 B=0 OR=0` | OFF |
| 0 | 1 | 1 | `A=0 B=1 OR=1` | ON |
| 1 | 0 | 1 | `A=1 B=0 OR=1` | ON |
| 1 | 1 | 1 | `A=1 B=1 OR=1` | ON |

All four input combinations matched the expected truth table.

The LED returned to OFF after both buttons were released.

**Repeated switching trials: 3 of 3 successful.**

No unexpected behavior was reported.

### 10.4 OR Output Voltage Measurements

DMM configuration:

- DC voltage mode.
- Red probe: I40.
- Black probe: I44.

| Input condition | Measured D8 voltage | LED |
|---|---:|---|
| Both released, initial | 0.0028 V | OFF |
| Only A pressed | 4.2400 V | ON |
| Only B pressed | 4.2400 V | ON |
| Both pressed | 4.2400 V | ON |
| Both released, final | 0.0028 V | OFF |

### 10.5 OR Experimental Conclusion

The LED activated for every input combination containing at least one TRUE Boolean variable.

The output voltage was approximately 4.24 V for all three active OR conditions.

**OR logic verification: Passed.**

---

## 11. AND and OR Comparison

### 11.1 Functional Comparison

| A | B | AND LED | OR LED |
|---|---|---|---|
| 0 | 0 | OFF | OFF |
| 0 | 1 | OFF | ON |
| 1 | 0 | OFF | ON |
| 1 | 1 | ON | ON |

### 11.2 Voltage Comparison

| Output condition | AND | OR |
|---|---:|---:|
| LED ON | 4.2400 V | 4.2400 V |
| Final LED OFF | 0.0028 V | 0.0028 V |

The measured HIGH output voltages were identical to the displayed precision.

The final measured LOW output voltages were also identical.

This supports the expectation that the physical output circuit determines the electrical operating conditions while the Boolean expression determines when the output is activated.

---

## 12. LED Current Estimate

The measured series resistor was:

`R = 328.5 Ω`

The measured forward diode-test voltage was:

`VF = 1.81 V`

The measured D8 HIGH output voltage was:

`VOH = 4.24 V`

Assuming the LED's forward voltage during normal operation is approximately equal to its diode-test reading:

`I ≈ (VOH - VF) / R`

Substituting:

`I ≈ (4.24 - 1.81) / 328.5`

`I ≈ 0.007397 A`

**Estimated LED current: approximately 7.40 mA**

This is not a direct current measurement.

### 12.1 Estimated Resistor Power

`P = I²R`

`P ≈ (0.007397)² × 328.5`

**Estimated power: approximately 0.0180 W = 18.0 mW**

Assuming a 0.25 W resistor rating:

`Utilization ≈ (0.0180 / 0.25) × 100`

**Estimated utilization: approximately 7.2%**

The estimated power dissipation is comfortably below the assumed resistor rating.

The actual resistor power rating was not independently verified.

---

## 13. Demonstration Recordings

Two demonstration recordings were captured after the electrical experiments.

### 13.1 AND Demonstration

The Arduino was loaded with `and_logic_monitor.ino`.

The following sequence was demonstrated:

| Sequence | A | B | Expected LED |
|---|---|---|---|
| 1 | 0 | 0 | OFF |
| 2 | 1 | 0 | OFF |
| 3 | 0 | 1 | OFF |
| 4 | 1 | 1 | ON |
| 5 | 0 | 0 | OFF |

All five states were observed correctly.

The original recording was saved and later converted to MP4.

### 13.2 OR Demonstration

The Arduino was loaded with `or_logic_monitor.ino`.

The demonstrated sequence was:

| Sequence | A | B | Expected LED |
|---|---|---|---|
| 1 | 0 | 0 | OFF |
| 2 | 1 | 0 | ON |
| 3 | 0 | 1 | ON |
| 4 | 1 | 1 | ON |
| 5 | 0 | 0 | OFF |

All five states were observed correctly.

The original recording was saved and later converted to MP4.

### 13.3 Video Compression

| Recording | Original size | MP4 size |
|---|---:|---:|
| AND | 58,943,972 bytes | 3,095,948 bytes |
| OR | 59,427,882 bytes | 2,856,348 bytes |

Both MP4 recordings were checked for correct playback and readable Serial Monitor text.

The original MOV recordings were excluded from Git tracking.

---

## 14. Final Laboratory State

Following the OR demonstration:

| Item | Final state |
|---|---|
| Both pushbuttons | Released |
| LED | OFF |
| Arduino USB | Disconnected |
| Breadboard wiring | Unchanged |
| Last uploaded sketch | `or_logic_monitor.ino` |
| Unexpected behavior | None reported |
| Circuit photograph | Saved |
| AND demonstration | Saved |
| OR demonstration | Saved |
| Circuit schematic | Saved |

The circuit was left unpowered.

---

## 15. Measurement Limitations

### 15.1 Input Voltage Measurements

The input-to-ground paths were verified through resistance and continuity tests.

The actual powered HIGH and LOW voltages at D2 and D3 were not independently recorded during Lab 6.

Correct input recognition was demonstrated through Serial Monitor readings and LED behavior.

### 15.2 Arduino Supply

The 4.46 V supply reference was measured during previous laboratories.

The supply was not simultaneously measured during the D8 output voltage tests.

Therefore, the measured 4.24 V HIGH output cannot be attributed to an exact output-driver voltage drop without further measurements.

### 15.3 LED Current

LED current was estimated from:

- Measured output voltage.
- Measured resistor resistance.
- Diode-test forward voltage.

No direct powered-current measurement was performed.

### 15.4 Mechanical Switch Bounce

The Arduino sketches used a 250 ms delay between software readings.

The laboratory confirmed correct steady-state switching behavior but did not quantify mechanical switch bounce.

### 15.5 Repeated Trials

Three successful trials demonstrated repeatability under the tested conditions.

They do not establish reliability over long operating periods or under industrial electrical interference.

### 15.6 Instrument Uncertainty

DMM accuracy, calibration condition, and measurement uncertainty were not independently assessed during this laboratory.

Reported values reflect the instrument's displayed readings.

---

## 16. Experimental Conclusions

The laboratory successfully demonstrated programmable Boolean logic using Arduino digital inputs and a physical output.

Both pushbuttons passed individual and combined-input continuity testing.

The LED circuit passed resistance, polarity, and short-circuit checks before power was applied.

All four combinations of the AND truth table were experimentally verified.

All four combinations of the OR truth table were experimentally verified.

Both programs produced the same measured D8 HIGH voltage of 4.24 V when the LED was illuminated.

The final measured LOW voltage for both programs was 0.0028 V.

The results support three principal conclusions:

1. Active-LOW electrical inputs can be normalized into meaningful logical variables.
2. Different Boolean functions can be implemented using unchanged physical hardware.
3. Software observations and electrical measurements provide complementary evidence of correct circuit behavior.

**Lab 6 successfully connected Boolean theory to measurable physical control-system behavior.**

---

## 17. Related Documents

- [Lab Overview](README.md)
- [Analytical Predictions](predictions.md)
- [Troubleshooting](troubleshooting.md)
- [Electrical Safety](safety.md)
