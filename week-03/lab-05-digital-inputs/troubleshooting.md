
# Week 3 — Lab 5: Digital Inputs and Pull Resistors
## Troubleshooting and Diagnostic Record

### 1. Purpose

This document records the verification methods, diagnostic procedures, and engineering lessons from the digital-input laboratory.

The experiment examined:

1. An external pull-down circuit.
2. An internal pull-up circuit.
3. A controlled disconnected-wire fault.
4. Functional recovery after restoring the signal connection.

No unexpected powered-circuit failures were observed.

The principal diagnostic exercise was an intentionally introduced wiring fault designed to demonstrate the limitations of single-channel digital-input monitoring.

---

## 2. Initial Circuit Verification

### Objective

Confirm that the pushbutton and external pull-down resistor were connected correctly before powering the Arduino.

### Verification Procedure

With USB disconnected, the Arduino supply, input, and ground jumper ends were temporarily isolated from the microcontroller.

Resistance and continuity measurements were performed across the passive breadboard circuit.

### Recorded Results

| Test | Measured result | Interpretation |
|---|---|---|
| C20–I22, button released | OL | Switch path open |
| C20–I22, button pressed | 0.0 Ω | Switch path closed |
| I22–I26, button released | 9.95 kΩ | Pull-down path present |

### Diagnostic Conclusion

The external pull-down circuit provided the intended electrical connections.

No wiring correction was required following these measurements.

### Engineering Lesson

A four-terminal pushbutton should not be wired solely on the assumption that its visible pins have a particular internal arrangement.

Continuity testing provides direct evidence of which terminals are electrically connected in each switch state.

---

## 3. Breadboard Connection Verification

### Objective

Ensure that jumper wires, the resistor, and the pushbutton formed the intended electrical nodes.

### Diagnostic Method

The laboratory used known breadboard terminal-strip connections and continuity measurements to verify the switching path.

The pushbutton was installed across the breadboard center trench.

### Important Considerations

A standard solderless breadboard typically connects:

- Holes A–E within each numbered row.
- Holes F–J within each numbered row.

The center trench separates these two groups.

A jumper crossing the trench can connect otherwise isolated nodes.

### Diagnostic Conclusion

The assembled external pull-down circuit passed its unpowered continuity and resistance checks.

The internal pull-up circuit was also independently verified after reconfiguration.

### Engineering Lesson

Physical proximity does not guarantee electrical continuity.

Breadboard wiring should be verified by electrical node, not just by appearance.

---

## 4. Arduino Isolation During Resistance Measurements

### Objective

Prevent the Arduino's internal circuitry from affecting passive resistance and continuity measurements.

### Procedure

Before measuring resistance:

1. Arduino USB was disconnected.
2. The relevant jumper ends were temporarily removed from the Arduino pins.
3. The passive circuit was measured using the DMM.
4. Jumper connections were restored after verification.

### Diagnostic Conclusion

The measurements successfully confirmed the intended switching and resistor paths.

No unexpected resistance readings were reported.

### Engineering Lesson

Resistance measurements should not be performed on energized circuits.

Connected semiconductor devices and alternative current paths can also affect resistance readings, even when the external supply is disconnected.

Isolating the passive network helps make the results easier to interpret.

---

## 5. External Pull-Down Functional Verification

### Objective

Confirm that the circuit produced active-HIGH behavior.

### Expected Operation

| Button state | Expected D2 reading |
|---|---|
| Released | LOW |
| Pressed | HIGH |

### Results

The Arduino reported:

- `LOW - Button released`
- `HIGH - Button pressed`
- `LOW - Button released`

The behavior was consistent across three switching trials.

DMM measurements confirmed:

- Released: 0.00 V.
- Pressed: 4.46 V.
- Released again: 0.00 V.

### Diagnostic Conclusion

The software readings agreed with the measured input voltages.

No unexpected behavior was observed.

---

## 6. Internal Pull-Up Reconfiguration

### Objective

Convert the digital input from active-HIGH operation to active-LOW operation.

### Changes Performed

With Arduino USB disconnected:

1. Removed the external 9.95 kΩ resistor.
2. Removed the D22–G22 cross-trench jumper.
3. Removed the Arduino 5V jumper.
4. Installed the D20–I26 ground jumper.
5. Retained the D2 connection at J22.
6. Retained the GND connection at J26.
7. Updated the Arduino sketch to use `INPUT_PULLUP`.

### Unpowered Verification

| Test | Measured result |
|---|---|
| I22–H26, button released | OL |
| I22–H26, button pressed | 0.3 Ω, continuity beep |

### Diagnostic Conclusion

The pushbutton correctly connected the input node to ground when pressed.

The resistance reading of 0.3 Ω was consistent with a closed-contact path, including possible lead and contact resistance.

No wiring fault was identified.

### Engineering Lesson

Changing the software input mode is not sufficient by itself.

The physical circuit must support the intended logic polarity.

---

## 7. Internal Pull-Up Functional Verification

### Objective

Confirm active-LOW behavior after the circuit modification.

### Expected Operation

| Button state | Expected D2 reading |
|---|---|
| Released | HIGH |
| Pressed | LOW |

### Results

The Arduino reported:

- `HIGH - Button released`
- `LOW - Button pressed`
- `HIGH - Button released`

The behavior was consistent across three switching trials.

DMM measurements confirmed:

- Released: 4.43 V.
- Pressed: 0.00 V.
- Released again: 4.43 V.

### Diagnostic Conclusion

The internal pull-up circuit functioned as intended.

No unexpected behavior was reported.

---

## 8. Internal Pull-Up Voltage Difference

### Observation

The previously measured Arduino supply voltage was approximately 4.46 V.

The internal pull-up HIGH voltage measured during this laboratory was 4.43 V.

The difference was:

`4.43 V - 4.46 V = -0.03 V`

Relative to the reference supply:

`(-0.03 / 4.46) × 100 ≈ -0.67%`

### Possible Explanations

Potential contributors include:

- Variation in USB supply voltage.
- Voltage drop associated with input leakage.
- DMM loading through the internal pull-up resistance.
- Instrument measurement uncertainty.

### Diagnostic Status

The difference was recorded but not independently investigated.

No evidence established one specific cause.

### Engineering Lesson

A small difference between expected and measured voltage should be documented without automatically treating it as a fault or assigning an unsupported explanation.

---

## 9. Controlled Open-Wire Fault Investigation

### Objective

Determine whether a digital input configured with `INPUT_PULLUP` can distinguish between:

1. A healthy released pushbutton.
2. A disconnected signal wire.

### Fault Introduction

With Arduino USB disconnected:

1. The jumper connecting Arduino D2 to J22 was removed from J22.
2. The Arduino D2 end remained connected.
3. The disconnected jumper end was isolated.
4. The pushbutton and ground wiring remained unchanged.

The Arduino was then powered with the internal pull-up monitoring sketch running.

### Predicted Behavior

Because the internal pull-up remained enabled, the disconnected Arduino input was expected to remain HIGH.

The disconnected pushbutton could no longer pull D2 to ground.

### Observed Behavior

| Button position | Serial Monitor output |
|---|---|
| Released | `HIGH - Button released` |
| Pressed | `HIGH - Button released` |
| Released again | `HIGH - Button released` |

All three trials produced the same results.

### Diagnostic Conclusion

The disconnected-wire condition was successfully reproduced.

The Arduino continued detecting HIGH despite changes in the physical pushbutton position.

The digital reading alone could not distinguish the broken signal wire from a healthy released switch.

### Root Cause

The intentional removal of the D2 signal connection prevented the pushbutton from influencing the microcontroller input.

The internal pull-up resistor continued holding D2 HIGH.

The resulting behavior was caused by the deliberately introduced open-wire condition, not an unexpected hardware malfunction.

---

## 10. Fault Restoration and Recovery

### Corrective Action

With Arduino USB disconnected:

1. The D2 jumper was reconnected to J22.
2. The pushbutton wiring was preserved.
3. The external pull-down resistor remained removed.
4. The internal pull-up configuration was retained.

### Verification Procedure

The Arduino was powered and the pushbutton was operated through three complete switching cycles.

### Recorded Results

| Button state | Serial Monitor output |
|---|---|
| Released | `HIGH - Button released` |
| Pressed | `LOW - Button pressed` |
| Released again | `HIGH - Button released` |

All three trials were successful.

No unexpected behavior was reported.

Arduino USB was disconnected following the test.

### Diagnostic Conclusion

Restoring the D2 signal connection restored normal active-LOW switching.

Functional recovery was experimentally confirmed.

### Engineering Lesson

A physical repair should be followed by an operational test.

The presence of a restored wire does not, by itself, verify that the complete sensing system is functioning correctly.

---

## 11. Fault-Detection Limitations

The experiment demonstrated that a basic digital input is not inherently capable of detecting every wiring failure.

In the tested internal pull-up configuration:

| Physical condition | Digital input |
|---|---|
| Healthy switch released | HIGH |
| Signal wire disconnected | HIGH |
| Healthy switch pressed | LOW |

Because two different physical conditions produced the same reading, the controller could not distinguish them.

This is an example of **fault ambiguity**.

Potential approaches for more robust industrial sensing include:

- Monitored normally-closed contacts.
- End-of-line resistor supervision.
- Redundant sensor channels.
- Signal plausibility checks.
- Fault-aware control logic.
- Appropriate safety-rated input modules.

These alternatives were not constructed or tested in this laboratory.

A normally-closed circuit can make certain open-wire failures produce the same signal as a demanded stop, but this alone does not establish a safety-rated system.

---

## 12. Recommended Diagnostic Workflow

For future digital-input troubleshooting:

1. **Identify the expected physical state.**
   Determine whether the switch should be open or closed.

2. **Identify the expected electrical state.**
   Determine whether the input should be HIGH or LOW.

3. **Verify wiring with power removed.**
   Check continuity, resistance, and electrical node connections.

4. **Inspect the Arduino input configuration.**
   Confirm `INPUT` or `INPUT_PULLUP` matches the circuit design.

5. **Measure the actual input voltage.**
   Use a DMM to compare the voltage against the expected logic region.

6. **Observe the software reading.**
   Confirm that `digitalRead()` agrees with the measured voltage.

7. **Investigate discrepancies systematically.**
   Distinguish hardware faults, wiring faults, and software interpretation errors.

8. **Restore the circuit safely.**
   Remove power before repairing connections.

9. **Verify functional recovery.**
   Test the complete input response across multiple operating cycles.

---

## 13. Final Diagnostic Summary

| Investigation | Outcome |
|---|---|
| External pull-down continuity | Passed |
| External pull-down resistance | Passed |
| External pull-down functional test | Passed |
| Internal pull-up continuity | Passed |
| Internal pull-up functional test | Passed |
| Internal pull-up voltage measurement | Completed |
| Controlled open-wire fault | Successfully demonstrated |
| Fault recovery | Passed |
| Unexpected powered-circuit failure | None reported |

The laboratory demonstrated both successful digital-input construction and a reproducible fault-detection limitation.

The most important troubleshooting lesson is that **a correct voltage reading at the controller does not necessarily confirm the physical integrity of the connected sensor circuit**.

---

## 14. Related Documents

- [Lab Overview](README.md)
- [Analytical Predictions](predictions.md)
- [Experimental Measurements](measurements.md)
- [Electrical Safety](safety.md)
