
# Week 3 — Integrated Capstone: Digital Machine Control and Interlocks
## Troubleshooting and Diagnostic Record

### 1. Purpose

This document records the troubleshooting procedures and diagnostic findings from the Week 3 Integrated Capstone.

The capstone implemented a simplified machine-enable controller using:

- Arduino digital input D2 for RUN.
- Arduino digital input D3 for a simulated guard-closed permissive.
- A software-controlled FAULT variable.
- Arduino digital output D8 driving a red LED.

The control expression was:

`M = R · G · NOT F`

The principal troubleshooting activity involved investigating an unexpected open-circuit reading in the GUARD input path before applying power.

The investigation used systematic resistance and continuity measurements.

No powered-circuit failures were observed.

---

## 2. Diagnostic Summary

| Investigation | Outcome |
|---|---|
| RUN input continuity | Passed |
| GUARD input, initial complete-path test | Unexpected OL |
| GUARD pushbutton alone | Passed |
| GUARD ground jumper | Passed |
| Common-ground jumper | Passed |
| Breadboard terminal-strip continuity | Passed |
| Progressive GUARD path verification | Passed |
| Final GUARD complete-path test | Passed |
| LED resistor verification | Passed |
| LED diode-test verification | Passed |
| Arduino compilation and upload | Passed |
| Complete Boolean truth table | 8/8 passed |
| Fault inhibition | Passed |
| Automatic fault recovery | Passed |
| D8 output voltage verification | Passed |
| Unexpected powered failures | None |

---

## 3. Initial GUARD Continuity Discrepancy

### Expected Operation

The GUARD pushbutton was configured as a normally-open switch connecting Arduino D3 to ground when pressed.

With the Arduino disconnected and the input network isolated, a resistance measurement between the GUARD input node and ground should produce:

- Released: OL.
- Pressed: approximately 0 Ω.

### Actual Observation

Measurement points:

- Red probe: I32.
- Black probe: H26.

Initial results:

| GUARD state | Expected | Measured |
|---|---|---|
| Released | OL | OL |
| Pressed | Near 0 Ω | OL |

The pressed-state reading indicated an open circuit under the test conditions.

### Initial Hypotheses

Possible explanations included:

1. A defective pushbutton.
2. Incorrect switch placement.
3. An open or misplaced ground jumper.
4. A poor breadboard contact.
5. A discontinuity within a terminal strip.
6. Intermittent DMM probe contact.

The circuit remained unpowered throughout the investigation.

---

## 4. Diagnostic Test 1 — Direct Pushbutton Verification

### Objective

Determine whether the GUARD pushbutton itself was functioning.

### Measurement Points

`C30 → H32`

### Results

| State | Measured resistance |
|---|---|
| Released | OL |
| Pressed | 0.4 Ω |

### Interpretation

The switch successfully opened and closed its contacts.

This reduced the likelihood that the pushbutton itself was defective.

The measurement did not yet establish that its complete connection to the common ground node was intact.

---

## 5. Diagnostic Test 2 — GUARD Ground Jumper

### Objective

Verify the jumper connecting the GUARD switch's ground-side terminal to the shared ground network.

### Measurement Points

`D30 → C20`

### Result

**0.2 Ω**

### Interpretation

The jumper provided a low-resistance connection between the tested locations.

No wiring correction was required.

---

## 6. Diagnostic Test 3 — Common-Ground Jumper

### Objective

Verify the connection between the shared ground-side breadboard strip and the common ground node.

### Measurement Points

`D20 → I26`

### Result

**0.2 Ω**

### Interpretation

The common-ground jumper passed continuity testing.

The investigation continued because the complete GUARD input-to-ground measurement had not yet passed.

---

## 7. Diagnostic Test 4 — Repeated Complete-Path Verification

### Objective

Determine whether the original unexpected reading could be reproduced.

### Measurement Points

`I32 → H26`

### Results

| GUARD state | Measured resistance |
|---|---|
| Released | OL |
| Pressed | OL |

### Interpretation

The original discrepancy was reproduced.

This confirmed that the failed reading was not merely a one-time displayed value.

However, it did not establish a permanent wiring fault, because the individual components had passed testing.

---

## 8. Diagnostic Test 5 — GUARD Input Terminal Strip

### Objective

Verify the connection between I32 and H32.

Both holes belong to the same F–J breadboard terminal strip on row 32.

### Measurement Points

`I32 → H32`

### Result

**0.2 Ω**

### Interpretation

The GUARD input strip showed continuity.

This reduced the likelihood that the problem was caused by an open connection between the tested locations on row 32.

---

## 9. Diagnostic Test 6 — Common-Ground Terminal Strip

### Objective

Verify continuity between two holes belonging to the same ground strip.

### Measurement Points

`I26 → H26`

### Result

**0.0 Ω**

### Interpretation

The common-ground node showed continuity.

No discontinuity was identified between these two measurement points.

---

## 10. Diagnostic Test 7 — GUARD Ground-Side Terminal Strip

### Objective

Verify continuity between C30 and D30.

### Measurement Points

`C30 → D30`

### Result

**0.0 Ω**

### Interpretation

The ground-side breadboard strip for the GUARD pushbutton was continuous.

---

## 11. Diagnostic Test 8 — Shared Ground Terminal Strip

### Objective

Verify the row 20 connection between the two ground jumpers.

### Measurement Points

`C20 → D20`

### Result

**0.1 Ω**

### Interpretation

The shared ground strip showed continuity.

At this point, all individually tested segments of the intended GUARD-to-ground path had passed.

However, the earlier complete-path measurements remained inconsistent with these results.

---

## 12. Diagnostic Test 9 — Progressive Continuity Verification

Instead of measuring only individual components, the next procedure tested progressively longer electrical paths.

### First Progressive Test

Measurement points:

`I32 → C20`

GUARD button pressed.

Measured resistance:

**0.4 Ω**

The reading remained stable.

### Second Progressive Test

Measurement points:

`I32 → I26`

GUARD button pressed.

Measured resistance:

**0.8 Ω**

The reading remained stable.

### Interpretation

Both progressive tests established continuity through multiple circuit connections.

These results supported the hypothesis that the intended electrical path was intact.

The difference between individual and cumulative resistance readings was small enough to be consistent with low-resistance switch and jumper connections, contact resistance, and DMM lead/probe effects.

The measurements were not sufficient to identify a specific resistance contribution from each component.

---

## 13. Diagnostic Test 10 — Final Complete-Path Verification

### Objective

Repeat the original failed measurement after the progressive continuity tests.

### Measurement Points

`I32 → H26`

### Results

| GUARD state | Measured resistance |
|---|---|
| Released | OL |
| Pressed | 0.6 Ω |

The pressed-state reading remained stable.

### Final Assessment

**The complete GUARD input-to-ground path passed verification.**

No breadboard wiring changes were required.

The actual cause of the earlier OL readings was not conclusively identified.

Intermittent probe contact or another temporary measurement issue remained possible.

The circuit was subsequently powered only after the final complete-path test passed.

---

## 14. Diagnostic Methodology

The troubleshooting sequence followed a systematic progression.

### Phase 1 — Identify the Symptom

The GUARD input remained electrically open during an initial pressed-state resistance measurement.

### Phase 2 — Isolate Individual Components

The pushbutton, jumpers, and breadboard terminal strips were tested separately.

### Phase 3 — Reproduce the Symptom

The complete-path test was repeated and again returned OL.

### Phase 4 — Test Progressively Longer Paths

Measurements were extended from the input node through multiple circuit connections.

### Phase 5 — Verify the Complete Circuit

The original test was repeated successfully.

### Phase 6 — Proceed to Powered Testing

Only after the input circuit passed was the Arduino connected to USB.

### Engineering Lesson

A failed resistance reading is evidence of an unexpected test result, not automatic proof of a defective component.

Systematic isolation helps distinguish between a genuine electrical discontinuity and possible measurement-related causes.

---

## 15. Powered Software Verification

Following unpowered verification, the Arduino program compiled and uploaded successfully.

### Initial State

```text
R=0 G=0 F=0 M=0
```

The LED remained OFF.

### Normal Operation

All four RUN/GUARD combinations passed with `F=0`.

Three repeated trials were successful.

### Fault Inhibition

All four RUN/GUARD combinations passed with `F=1`.

The LED remained OFF throughout.

Three repeated trials were successful.

### Fault Recovery

Clearing the fault while RUN and GUARD remained pressed caused the LED to turn ON automatically.

Three repeated trials were successful.

### Conclusion

No unexpected powered software behavior was observed.

---

## 16. Physical Output Diagnostics

The Arduino D8 output was measured relative to ground.

| Operating condition | Measured voltage |
|---|---:|
| Disabled, no fault | 0.0028 V |
| Enabled, no fault | 4.25 V |
| Disabled by active fault | 0.0028 V |

These readings agreed with the Serial Monitor and LED observations.

The enabled voltage was also close to the 4.24 V output measured during Lab 6.

No output wiring fault was identified.

---

## 17. Potential Wiring Faults and Expected Symptoms

The following faults were analyzed conceptually.

They were not deliberately introduced during the powered capstone.

### 17.1 RUN Signal Wire Disconnected

Because RUN uses a normally-open pushbutton with `INPUT_PULLUP`, an open signal wire generally leaves Arduino D2 HIGH.

The software interprets:

`R = 0`

The output remains disabled.

The controller cannot reliably distinguish this from a released button using a single static digital reading.

### 17.2 GUARD Signal Wire Disconnected

An open D3 signal wire generally causes:

`G = 0`

The machine-enable output remains disabled.

However, a released GUARD button and an open signal wire can appear identical to the software.

### 17.3 RUN Signal Shorted to Ground

A direct short to ground could cause Arduino D2 to remain LOW.

The software would interpret:

`R = 1`

even when the RUN button was released.

If GUARD was asserted and no simulated fault was active, the output could become enabled without an intentional RUN press.

### 17.4 GUARD Signal Shorted to Ground

A short to ground on D3 could cause:

`G = 1`

even when the GUARD button was released.

This would bypass the intended guard permissive.

### 17.5 Incorrect Active-LOW Interpretation

If the software treated electrical HIGH as a pressed-state TRUE value, the controller could evaluate the physical inputs incorrectly.

The correct normalization was:

```cpp
bool runRequested = (digitalRead(RUN_PIN) == LOW);
bool guardClosed = (digitalRead(GUARD_PIN) == LOW);
```

### 17.6 LED Output Circuit Fault

If the Serial Monitor reports `M=1` but the LED remains OFF, possible causes include:

- Reversed LED polarity.
- An open LED circuit.
- Incorrect output pin wiring.
- Missing ground.
- A damaged LED.
- Incorrect series-resistor connection.

These are possible diagnostic causes, not failures observed during the capstone.

---

## 18. Software Fault Simulation Limitations

The FAULT condition was controlled using Serial Monitor commands:

- `F` activates the simulated fault.
- `C` clears the simulated fault.

The sketch initialized:

```cpp
bool faultActive = false;
```

This means the simulated fault state is lost when the Arduino resets.

### Potential Diagnostic Concern

If the Arduino resets while a simulated fault is active, the program initializes with `F=0`.

If RUN and GUARD remain asserted, the output can become enabled again after initialization.

This is a design limitation of the educational software model.

It was not experimentally characterized as a reset-under-fault test during this capstone.

### Engineering Lesson

Software fault variables do not automatically provide fault-memory retention, diagnostic supervision, or safe restart behavior.

Real control-system requirements must explicitly define how faults behave through resets and power interruptions.

---

## 19. Automatic Restart Analysis

### Observed Behavior

With both physical inputs asserted:

```text
R=1 G=1 F=1 M=0
```

Clearing the fault produced:

```text
R=1 G=1 F=0 M=1
```

The LED turned ON without a new RUN press.

### Cause

The controller implements combinational logic:

`M = R · G · NOT F`

It has no stored restart-inhibit condition.

### Corrective Design Concept

A more advanced controller could require a deliberate reset and a fresh RUN request after a fault.

Possible design improvements include:

- Restart-inhibit state.
- Edge detection for a new RUN request.
- Fault-state retention.
- Explicit reset logic.
- Supervised input wiring.

These improvements were not implemented in the current capstone.

The experiment intentionally retained the original combinational behavior for verification.

---

## 20. Recommended Diagnostic Workflow

For future Arduino or industrial-control training projects:

1. Define the expected behavior before testing.
2. Identify the specific discrepancy.
3. Disconnect power before passive electrical measurements.
4. Verify the meter's mode, sockets, and probe contact.
5. Test individual components when necessary.
6. Verify breadboard terminal-strip connections.
7. Verify jumpers and common-ground paths.
8. Perform progressive continuity measurements.
9. Repeat the original failed measurement.
10. Restore power only after electrical checks pass.
11. Compare software input states with physical switch states.
12. Validate the complete truth table.
13. Measure the output electrically.
14. Record any unresolved uncertainties.
15. Save relevant photographs and demonstrations for the portfolio.

---

## 21. Final Troubleshooting Assessment

| Category | Final result |
|---|---|
| RUN input | Passed |
| GUARD input | Passed after investigation |
| Ground network | Passed |
| LED circuit | Passed |
| Arduino program | Passed |
| Normal-operation truth table | Passed |
| Fault inhibition | Passed |
| Fault recovery | Passed |
| D8 voltage | Verified |
| Unexpected powered failures | None |
| Final circuit state | Unpowered |

The most important diagnostic result was the successful resolution of the GUARD continuity discrepancy through systematic testing.

The investigation demonstrated that circuit troubleshooting should proceed from measurable evidence rather than assumptions.

**The central engineering lesson is to verify electrical connectivity, input interpretation, software behavior, and physical output independently before concluding that a control system operates correctly.**

---

## 22. Related Documents

- [Capstone Overview](README.md)
- [Analytical Predictions](predictions.md)
- [Experimental Measurements](measurements.md)
- [Electrical Safety Record](safety.md)
