
# Week 3 — Lab 6: Digital Logic Implementation
## Troubleshooting and Diagnostic Record

### 1. Purpose

This document records the diagnostic procedures, wiring corrections, and troubleshooting lessons from Week 3, Lab 6.

The laboratory involved:

- Two independent digital inputs.
- Internal pull-up resistors.
- A red LED controlled by Arduino D8.
- Software implementations of Boolean AND and OR logic.
- Unpowered continuity and component testing.
- Powered truth-table verification.

One unintended jumper connection was identified and corrected before the circuit was powered.

No unexpected powered-circuit failures were observed.

---

## 2. Diagnostic Summary

| Investigation | Outcome |
|---|---|
| Pushbutton A continuity | Passed |
| Pushbutton B continuity | Passed |
| Initial input wiring inspection | Correction required |
| Dual-input continuity verification | Passed |
| LED resistor verification | Passed |
| LED diode-test verification | Passed |
| Output short-circuit inspection | Passed |
| AND software verification | Passed |
| AND truth-table testing | Passed |
| OR software verification | Passed |
| OR truth-table testing | Passed |
| Unexpected powered failures | None reported |

---

## 3. Pushbutton A Verification

### Objective

Confirm that Pushbutton A operated correctly before connecting it to Arduino D2.

### Physical Installation

Pushbutton A was installed at:

- E20
- F20
- E22
- F22

### Diagnostic Procedure

With Arduino USB disconnected, resistance was measured between C20 and H22.

### Observations

| Button state | Measured resistance |
|---|---|
| Released | OL |
| Pressed | 0.2 Ω |

### Conclusion

The pushbutton correctly opened and closed the intended electrical path.

No correction was necessary.

### Engineering Lesson

Continuity testing confirms the electrical relationship between switch terminals.

This is especially important for four-terminal pushbuttons, where the internally connected terminal pairs may not be obvious from appearance.

---

## 4. Pushbutton B Verification

### Objective

Confirm that Pushbutton B operated correctly before connecting it to Arduino D3.

### Physical Installation

Pushbutton B was installed at:

- E30
- F30
- E32
- F32

### Diagnostic Procedure

With Arduino USB disconnected, resistance was measured between C30 and H32.

### Observations

| Button state | Measured resistance |
|---|---|
| Released | OL |
| Pressed | 0.0 Ω |

### Conclusion

Pushbutton B operated as expected.

No correction was necessary.

---

## 5. Unintended D3-to-Ground Connection

### Initial Observation

During dual-input circuit assembly, an additional jumper was installed between:

`H26 → H32`

The intended input connections were:

- Arduino D2 → J22
- Arduino D3 → J32
- Arduino GND → J26
- D20 → I26
- D30 → C20

### Electrical Analysis

On the solderless breadboard:

- H26 and J26 are part of the same connected terminal strip.
- H32 and J32 are part of another connected terminal strip.
- J26 was connected to Arduino GND.
- J32 was connected to Arduino D3.

Therefore, the additional jumper would have created the path:

`Arduino D3 → J32 → H32 → H26 → J26 → Arduino GND`

This would bypass Pushbutton B.

### Predicted Symptom

With the internal pull-up enabled, Arduino D3 would have been held LOW regardless of Pushbutton B's physical state.

The software would therefore have interpreted Input B as continuously pressed.

Potential consequences include:

- Incorrect Boolean input values.
- Unexpected AND or OR results.
- A misleading Serial Monitor indication.
- Difficulty distinguishing wiring faults from software logic errors.

### Corrective Action

The H26–H32 jumper was removed while Arduino USB was disconnected.

The remaining connections were left unchanged.

### Verification

Following the correction, Input B was measured between I32 and H26:

| Pushbutton B | Measured resistance |
|---|---|
| Released | OL |
| Pressed | 0.2 Ω |

The results confirmed that D3 was no longer permanently connected to ground.

### Outcome

**The unintended jumper was corrected before power was applied.**

No powered malfunction occurred from this wiring error.

### Engineering Lesson

An additional jumper can bypass a correctly installed component.

A circuit may appear physically complete while containing an unintended electrical connection.

Checking the actual electrical nodes before power-up can prevent such errors from becoming operational faults.

---

## 6. Breadboard Node Substitution

### Observation

The ground connection for Pushbutton B was installed as:

`D30 → C20`

rather than:

`D30 → D20`

### Electrical Analysis

On the breadboard, holes C20 and D20 belong to the same connected terminal strip.

Therefore:

`C20 ≡ D20`

under the normal breadboard connection model.

### Verification

The complete Input B circuit passed its unpowered continuity test.

### Conclusion

The substitution was electrically equivalent to the intended connection.

No correction was required.

### Engineering Lesson

Breadboard hole labels matter because they identify electrical nodes.

Two physically different holes may be electrically equivalent when they share a connected terminal strip.

---

## 7. Arduino Isolation During Resistance Testing

### Objective

Prevent Arduino electronics from affecting passive continuity and resistance measurements.

### Procedure

Before testing the dual-input circuit:

1. Arduino USB was disconnected.
2. Arduino D2, D3, and GND jumper ends were disconnected from the microcontroller.
3. Passive circuit measurements were performed.
4. Connections were restored after testing.

A similar isolation procedure was followed for the LED output circuit.

### Diagnostic Conclusion

The isolated measurements confirmed the intended resistance and switching paths.

No unexpected readings were reported.

### Engineering Lesson

Resistance and continuity measurements should be performed on unpowered circuitry.

Connected electronics may create parallel paths or other effects that complicate the interpretation of meter readings.

---

## 8. Dual-Input Independence Verification

### Objective

Confirm that each pushbutton controlled its own digital-input channel.

### Input A

Measurement:

`I22 → H26`

| Button state | Measured result |
|---|---|
| Released | OL |
| Pressed | 0.3 Ω |

Pushbutton B was released during this test.

### Input B

Measurement:

`I32 → H26`

| Button state | Measured result |
|---|---|
| Released | OL |
| Pressed | 0.2 Ω |

Pushbutton A was released during this test.

### Conclusion

Each switch independently connected its corresponding input node to ground when pressed.

The unpowered results supported proceeding to powered software verification.

The simultaneous-input condition was subsequently verified during the Boolean truth-table experiments.

---

## 9. LED Circuit Verification

### Objective

Confirm the LED polarity, current-limiting resistor, and absence of an unintended direct short.

### Circuit

`Arduino D8 → Resistor → LED → GND`

### Recorded Measurements

| Test | Observed |
|---|---|
| Series resistance | 328.5 Ω |
| LED forward diode test | 1.81 V |
| LED reverse diode test | OL |
| Output-to-ground resistance | OL |

### Diagnostic Conclusion

The resistor and LED were connected in the intended series arrangement.

The LED exhibited the expected forward and reverse behavior under the DMM's test conditions.

No direct short was detected.

### Engineering Lesson

Before powering a semiconductor circuit, verify component polarity and the presence of appropriate current limiting.

A diode-test measurement provides useful polarity evidence but does not necessarily represent the component's operating voltage under load.

---

## 10. AND Logic Verification

### Objective

Determine whether Arduino software correctly implemented:

`Y = A · B`

### Arduino Implementation

```cpp id="nh5h0f"
bool ledState = buttonA && buttonB;
```

### Expected Behavior

The LED should illuminate only when both pushbuttons are pressed.

### Observations

| A | B | Observed LED |
|---|---|---|
| 0 | 0 | OFF |
| 0 | 1 | OFF |
| 1 | 0 | OFF |
| 1 | 1 | ON |

All four combinations were correct.

Three repeated trials were consistent.

### Voltage Verification

| Condition | Measured D8 voltage |
|---|---:|
| Both released | 0.0000 V |
| Both pressed | 4.2400 V |
| Both released again | 0.0028 V |

### Diagnostic Conclusion

The computed Boolean output agreed with the LED state and measured output voltage.

No software or hardware fault was identified.

---

## 11. OR Logic Verification

### Objective

Determine whether the same circuit correctly implemented:

`Y = A + B`

### Arduino Implementation

```cpp id="dg5jqe"
bool ledState = buttonA || buttonB;
```

### Expected Behavior

The LED should illuminate whenever at least one button is pressed.

### Observations

| A | B | Observed LED |
|---|---|---|
| 0 | 0 | OFF |
| 0 | 1 | ON |
| 1 | 0 | ON |
| 1 | 1 | ON |

All four combinations were correct.

Three repeated trials were consistent.

### Voltage Verification

| Input condition | Measured D8 voltage |
|---|---:|
| Neither pressed | 0.0028 V |
| Only A pressed | 4.2400 V |
| Only B pressed | 4.2400 V |
| Both pressed | 4.2400 V |
| Neither pressed again | 0.0028 V |

### Diagnostic Conclusion

The OR software produced the expected output for every tested combination.

No wiring changes were required between the AND and OR implementations.

No unexpected behavior was observed.

---

## 12. Distinguishing Hardware and Software Faults

The laboratory provides a useful framework for diagnosing incorrect Boolean output behavior.

### Scenario A — Incorrect Input Voltage

If a pushbutton is released but the Arduino input remains LOW:

Possible causes include:

- Accidental short to ground.
- Incorrect switch-terminal connection.
- An unintended jumper.
- A damaged input circuit.

The H26–H32 wiring issue identified during assembly illustrates how an unintended jumper could produce this symptom.

### Scenario B — Correct Input Voltage, Incorrect Logical Variable

If the input voltage is correct but the software reports the wrong pressed state:

Possible causes include:

- Incorrect active-LOW interpretation.
- Using `HIGH` instead of `LOW` to identify a press.
- Incorrect input pin assignment.
- Incorrect Arduino pin mode.

### Scenario C — Correct Inputs, Incorrect Boolean Output

If A and B are reported correctly but the LED logic is incorrect:

Possible causes include:

- Using AND when OR is required.
- Incorrect Boolean grouping.
- Incorrect output conditions.
- Writing the wrong variable to D8.

### Scenario D — Correct Boolean Output, Incorrect LED Behavior

If the Serial Monitor reports the correct logical output but the LED behaves incorrectly:

Possible causes include:

- Reversed LED polarity.
- Open LED connection.
- Incorrect D8 wiring.
- Missing or incorrect ground connection.
- Damaged LED.
- Incorrect series resistance.

These are diagnostic possibilities, not failures observed during this laboratory.

---

## 13. Output Voltage Interpretation

The measured HIGH output was:

`VOH = 4.24 V`

The previously measured Arduino supply reference was approximately:

`VCC = 4.46 V`

The difference is:

`ΔV = 4.24 - 4.46`

**ΔV = -0.22 V**

This represents approximately:

`(-0.22 / 4.46) × 100 ≈ -4.93%`

The difference is consistent with the possibility of output loading and supply variation.

However, the supply was not measured simultaneously with D8 during Lab 6.

Therefore, the 0.22 V difference cannot be assigned entirely to the Arduino output driver.

The measured HIGH output was sufficient to illuminate the LED under the tested conditions.

---

## 14. Demonstration Verification

### AND Demonstration

The video included:

- Both buttons released.
- A pressed independently.
- B pressed independently.
- Both buttons pressed.
- Both buttons released again.

All five demonstrated states matched the AND truth table.

### OR Demonstration

The same sequence was repeated with OR logic.

All five demonstrated states matched the OR truth table.

The recordings were converted from MOV to MP4 using FFmpeg.

Both MP4 files were checked for correct playback and readable Serial Monitor text.

The original MOV files were excluded from the Git repository.

---

## 15. Recommended Diagnostic Workflow

For future Arduino and PLC-style digital-control circuits:

1. **Identify the physical requirement.**
   Define what should happen when each input is active.

2. **Derive the Boolean expression.**
   Construct a truth table before programming.

3. **Identify electrical polarity.**
   Determine whether an active input produces HIGH or LOW.

4. **Inspect the physical wiring.**
   Trace each input and output connection.

5. **Perform unpowered tests.**
   Verify resistance, continuity, and component polarity.

6. **Apply power only after inspection.**
   Start with a known, safe input state.

7. **Verify the input signals.**
   Confirm that the software reports the expected input states.

8. **Verify the Boolean output.**
   Compare results against the predicted truth table.

9. **Measure the physical output.**
   Use the DMM to confirm that the hardware responds appropriately.

10. **Repeat the tests.**
    Verify consistent behavior across multiple trials.

11. **Document discrepancies.**
    Record the symptoms, hypotheses, corrective actions, and recovery tests.

12. **Restore a safe final state.**
    Disconnect power when the experiment is complete.

---

## 16. Final Diagnostic Summary

| Area | Final outcome |
|---|---|
| Pushbutton A | Passed |
| Pushbutton B | Passed |
| Input wiring | Corrected and verified |
| LED circuit | Passed |
| AND logic | Passed |
| OR logic | Passed |
| Output voltage | Verified |
| Demonstrations | Completed |
| Unexpected powered failures | None |
| Final Arduino USB state | Disconnected |

The most important troubleshooting event was the discovery of an unintended D3-to-ground jumper.

Because the connection was identified and removed before power was applied, it did not create a powered malfunction.

The laboratory demonstrated that systematic inspection, passive measurements, software diagnostics, and physical voltage measurements provide complementary evidence when validating a control circuit.

---

## 17. Related Documents

- [Lab Overview](README.md)
- [Analytical Predictions](predictions.md)
- [Experimental Measurements](measurements.md)
- [Electrical Safety](safety.md)
