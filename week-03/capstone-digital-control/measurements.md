
# Week 3 — Integrated Capstone: Digital Machine Control and Interlocks
## Experimental Measurements

### 1. Purpose

This document records the experimental measurements and observations obtained during the Week 3 Integrated Capstone.

The experiment implemented a simplified conveyor machine-enable controller using an Arduino Uno, two normally-open pushbuttons, a red LED, and a software-simulated fault.

The control expression was:

`M = R · G · NOT F`

Where:

- `R` = RUN requested.
- `G` = Simulated guard closed.
- `F` = Simulated fault active.
- `M` = Machine enable.

The laboratory verified the complete eight-state truth table, normal operation, fault inhibition, fault recovery, and physical output voltage.

---

## 2. Equipment and Test Configuration

| Equipment or parameter | Specification |
|---|---|
| Microcontroller | ELEGOO Arduino Uno |
| RUN input | Normally-open pushbutton |
| GUARD input | Normally-open pushbutton |
| FAULT input | Software simulation |
| Output indicator | Red LED |
| Current-limiting resistor | 328.5 Ω |
| Digital multimeter | Handheld DMM |
| Power source | Arduino USB |
| Serial communication | 9600 baud |
| Software evaluation delay | 250 ms |

### Arduino Pin Assignments

| Pin | Function |
|---|---|
| D2 | RUN |
| D3 | GUARD |
| D8 | Machine-enable LED |
| GND | Common ground |

Both physical inputs were configured using `INPUT_PULLUP`.

The FAULT condition was controlled through Serial Monitor commands.

---

## 3. Initial Bench Verification

Before testing:

| Verification | Recorded result |
|---|---|
| Portfolio directories created | Yes |
| Arduino USB disconnected | Yes |
| Previous Lab 6 wiring retained | Yes |
| Two pushbuttons available | Yes |
| LED and resistor available | Yes |
| Unexpected concerns | None |

The existing Lab 6 circuit was reused without changing the physical wiring.

A pre-power photograph was captured and saved as:

`photos/pre-power-circuit.HEIC`

---

## 4. RUN Input Continuity

The RUN circuit was tested with Arduino USB disconnected and the relevant input connections isolated.

DMM measurement points:

- Positive: I22.
- Negative: H26.

| RUN state | Expected | Measured | Result |
|---|---|---|---|
| Released | OL | OL | Pass |
| Pressed | Near 0 Ω | 0.6 Ω | Pass |

The RUN pushbutton correctly opened and closed its input-to-ground path.

---

## 5. Initial GUARD Input Measurement

The GUARD circuit was initially tested between:

- Positive: I32.
- Negative: H26.

| GUARD state | Expected | Measured |
|---|---|---|
| Released | OL | OL |
| Pressed | Near 0 Ω | OL |

The pressed-state measurement did not match the expected low-resistance path.

The circuit remained unpowered while troubleshooting continued.

---

## 6. GUARD Circuit Troubleshooting Measurements

### 6.1 Direct Pushbutton Test

Measurement points:

`C30 → H32`

| GUARD state | Measured resistance |
|---|---|
| Released | OL |
| Pressed | 0.4 Ω |

The pushbutton itself operated correctly.

### 6.2 Ground Jumper Verification

| Connection | Measured resistance |
|---|---|
| D30 → C20 | 0.2 Ω |
| D20 → I26 | 0.2 Ω |

Both ground jumpers passed continuity testing.

### 6.3 Breadboard Node Verification

| Connection | Measured resistance |
|---|---|
| I32 → H32 | 0.2 Ω |
| I26 → H26 | 0.0 Ω |
| C30 → D30 | 0.0 Ω |
| C20 → D20 | 0.1 Ω |

Each tested breadboard terminal strip showed continuity.

### 6.4 Repeat Complete-Path Test

The I32-to-H26 measurement was repeated.

| GUARD state | Measured resistance |
|---|---|
| Released | OL |
| Pressed | OL |

The discrepancy persisted during this repeated measurement.

### 6.5 Progressive Continuity Tests

The circuit was then tested across progressively longer paths.

| Path | GUARD state | Measured resistance |
|---|---|---|
| I32 → C20 | Pressed | 0.4 Ω |
| I32 → I26 | Pressed | 0.8 Ω |

Both progressive tests passed.

### 6.6 Final Complete-Path Verification

Measurement points:

`I32 → H26`

| GUARD state | Measured resistance | Result |
|---|---|---|
| Released | OL | Pass |
| Pressed | 0.6 Ω | Pass |

The final pressed-state reading remained stable.

### 6.7 Diagnostic Conclusion

The complete GUARD input-to-ground circuit ultimately passed its unpowered continuity test.

No wiring modifications were required.

The cause of the earlier OL readings was not conclusively established.

Intermittent probe contact or another temporary measurement issue was possible.

The discrepancy was resolved through repeated, isolated, and progressive measurements rather than by assuming the switch was defective.

---

## 7. LED Circuit Verification

### Series Resistor

Measured resistance:

**328.5 Ω**

### LED Diode Test

| Test | Measured result |
|---|---|
| Forward diode test | 2.023 V |
| Reverse diode test | OL |

These measurements were taken with the circuit unpowered.

The forward diode-test voltage does not necessarily equal the LED voltage during normal powered operation.

---

## 8. Final Pre-Power Check

After completing the continuity investigation:

| Verification | Recorded result |
|---|---|
| RUN input continuity | Passed |
| GUARD input continuity | Passed |
| LED series resistor | Verified |
| LED polarity | Verified |
| D2 connection restored | Yes |
| D3 connection restored | Yes |
| D8 connection restored | Yes |
| Ground connections restored | Yes |
| Arduino USB disconnected during inspection | Yes |
| Pre-power photograph | Saved |
| Unexpected concerns | None |

The circuit was cleared for the initial powered software test.

---

## 9. Initial Power-Up

The Arduino sketch:

`machine_enable_controller.ino`

compiled and uploaded successfully.

With both buttons released and no simulated fault active, the Serial Monitor displayed:

```text
R=0 G=0 F=0 M=0
```

The LED remained OFF.

### Initial-State Verification

| Parameter | Expected | Observed |
|---|---|---|
| R | 0 | 0 |
| G | 0 | 0 |
| F | 0 | 0 |
| M | 0 | 0 |
| LED | OFF | OFF |

**Initial power-up verification: Passed.**

---

## 10. Normal Operation — F = 0

### Objective

Confirm that the machine-enable LED activates only when RUN and GUARD are both asserted.

### Observed Truth Table

| R | G | F | Expected M | Observed M | LED |
|---|---|---|---|---|---|
| 0 | 0 | 0 | 0 | 0 | OFF |
| 1 | 0 | 0 | 0 | 0 | OFF |
| 0 | 1 | 0 | 0 | 0 | OFF |
| 1 | 1 | 0 | 1 | 1 | ON |

After both buttons were released, the controller returned to:

```text
R=0 G=0 F=0 M=0
```

The LED returned to OFF.

### Repeated Trials

The four input combinations were tested three times.

**Result: 3/3 successful trials.**

### Independent Permissive Verification

| Test | Observed result |
|---|---|
| Release RUN while GUARD remains pressed | LED OFF |
| Release GUARD while RUN remains pressed | LED OFF |

Both tests passed.

No unexpected behavior was reported.

---

## 11. Fault Inhibition — F = 1

### Objective

Confirm that an active fault prevents machine enable regardless of RUN and GUARD states.

The simulated fault was activated by sending:

`F`

through the Serial Monitor.

The program displayed:

```text
FAULT ACTIVATED
```

### Observed Truth Table

| R | G | F | Expected M | Observed M | LED |
|---|---|---|---|---|---|
| 0 | 0 | 1 | 0 | 0 | OFF |
| 1 | 0 | 1 | 0 | 0 | OFF |
| 0 | 1 | 1 | 0 | 0 | OFF |
| 1 | 1 | 1 | 0 | 0 | OFF |

The LED remained OFF in every fault-active condition.

### Repeated Trials

All four combinations were tested three times.

**Result: 3/3 successful trials.**

No unexpected behavior was reported.

---

## 12. Complete Truth-Table Results

Combining normal-operation and fault-active testing:

| R | G | F | Predicted M | Measured/observed M | Result |
|---|---|---|---|---|---|
| 0 | 0 | 0 | 0 | 0 | Pass |
| 0 | 0 | 1 | 0 | 0 | Pass |
| 0 | 1 | 0 | 0 | 0 | Pass |
| 0 | 1 | 1 | 0 | 0 | Pass |
| 1 | 0 | 0 | 0 | 0 | Pass |
| 1 | 0 | 1 | 0 | 0 | Pass |
| 1 | 1 | 0 | 1 | 1 | Pass |
| 1 | 1 | 1 | 0 | 0 | Pass |

**Complete truth-table verification: 8/8 passed.**

The output state was confirmed through Serial Monitor readings and observed LED behavior.

Not every individual truth-table row received a separate DMM voltage measurement.

---

## 13. Fault Recovery and Automatic Re-Enable

### Test Procedure

1. Activate the simulated fault.
2. Press and hold RUN and GUARD.
3. Verify the LED remains OFF.
4. Clear the fault using `C`.
5. Keep both buttons pressed.
6. Observe the machine-enable LED.
7. Release RUN.
8. Release GUARD.

### Observed States

| Condition | Serial output | LED |
|---|---|---|
| Fault active, both pressed | `R=1 G=1 F=1 M=0` | OFF |
| Fault cleared, both pressed | `R=1 G=1 F=0 M=1` | ON |
| RUN released, GUARD pressed | `R=0 G=1 F=0 M=0` | OFF |
| Both released, fault cleared | `R=0 G=0 F=0 M=0` | OFF |

### Repeated Trials

**Result: 3/3 successful trials.**

The LED automatically illuminated after the fault cleared while both physical permissives remained asserted.

This behavior agreed with the original combinational Boolean expression.

### Interpretation

The controller has no stored restart-inhibition state.

Consequently, clearing the fault restores the output whenever the other operating conditions remain true.

This is a verified characteristic of the educational controller, not a recommendation for industrial machinery.

---

## 14. Physical Output Voltage Measurements

### Measurement Configuration

The DMM was configured for DC voltage.

Probe locations:

- Red probe: I40.
- Black probe: I44.

The meter measured Arduino D8 relative to common ground.

### Recorded Measurements

| Operating condition | Logical M | Measured D8 voltage | LED |
|---|---|---|---|
| R=0, G=0, F=0 | 0 | 0.0028 V | OFF |
| R=1, G=1, F=0 | 1 | 4.25 V | ON |
| R=1, G=1, F=1 | 0 | 0.0028 V | OFF |

The observed LED states agreed with all three DMM readings.

No unexpected behavior was reported.

### Output Voltage Difference

Between the measured HIGH and LOW conditions:

`ΔV = 4.25 - 0.0028`

**ΔV = 4.2472 V**

This difference represents the change in D8 voltage between the tested enabled and disabled states.

---

## 15. Comparison With Lab 6

During Week 3, Lab 6, the LED output HIGH voltage was measured at approximately:

`4.24 V`

During the integrated capstone:

`4.25 V`

Difference:

`4.25 - 4.24 = 0.01 V`

Relative difference, using Lab 6 as the reference:

`(0.01 / 4.24) × 100 ≈ 0.236%`

The output voltages were closely consistent across the two experiments.

However, the Arduino supply was not simultaneously measured during both tests, and instrument uncertainty was not quantified.

Therefore, the comparison demonstrates close numerical agreement, not a calibrated estimate of repeatability.

---

## 16. LED Current Estimate

Measured series resistance:

`R = 328.5 Ω`

Measured D8 HIGH voltage:

`VOH = 4.25 V`

LED diode-test voltage:

`VF = 2.023 V`

Assuming the LED's forward voltage during operation is approximately equal to the diode-test reading:

`I ≈ (VOH - VF) / R`

`I ≈ (4.25 - 2.023) / 328.5`

**Estimated LED current: approximately 6.78 mA**

This value is calculated, not directly measured.

### Estimated Resistor Power

`P = I²R`

`P ≈ (0.00678)² × 328.5`

**Estimated resistor power: approximately 15.1 mW**

Assuming a nominal 0.25 W resistor rating:

`Utilization ≈ (0.0151 / 0.25) × 100`

**Estimated utilization: approximately 6.0%**

The actual resistor rating was not independently verified.

---

## 17. Requirements Verification

| Requirement | Evidence | Result |
|---|---|---|
| RUN required | Normal-operation truth table | Pass |
| GUARD required | Normal-operation truth table | Pass |
| Active fault inhibits output | Fault-active truth table | Pass |
| RUN release disables output | Independent RUN release test | Pass |
| GUARD release disables output | Independent GUARD release test | Pass |
| Fault clearing follows current conditions | Fault recovery sequence | Pass |
| Complete three-input logic | Eight-state truth table | 8/8 |
| Physical output matches logic | DMM voltage measurements | Pass |

All specified educational requirements were verified under the tested conditions.

---

## 18. Final Demonstration Recording

The final video included seven operating states:

| Sequence | Action | Observed LED |
|---|---|---|
| 1 | Both buttons released, fault cleared | OFF |
| 2 | RUN pressed, GUARD released | OFF |
| 3 | RUN and GUARD pressed | ON |
| 4 | Fault activated with both pressed | OFF |
| 5 | Fault cleared with both pressed | ON |
| 6 | RUN released | OFF |
| 7 | GUARD released | OFF |

All seven states were recorded successfully.

The LED and Serial Monitor were visible.

### Video Files

Original:

`demo/machine-control-demo.MOV`

Compressed:

`demo/machine-control-demo.mp4`

### Recorded File Sizes

| Recording | File size |
|---|---:|
| Original MOV | 72,410,689 bytes |
| Compressed MP4 | 5,370,472 bytes |

Compression reduction:

**Approximately 92.6%.**

The MP4 was verified for correct playback and readability.

The original MOV was excluded from Git tracking.

---

## 19. Final Circuit State

After the demonstration:

| Item | Recorded final state |
|---|---|
| RUN pushbutton | Released |
| GUARD pushbutton | Released |
| Simulated fault | Cleared |
| Machine-enable variable | 0 |
| LED | OFF |
| Arduino USB | Disconnected |
| Breadboard wiring | Left assembled |
| Unexpected concerns | None |

The circuit was safely shut down.

---

## 20. Measurement Limitations

### Input Voltages

Actual powered D2 and D3 voltages were not measured during the capstone.

Input behavior was verified through unpowered continuity tests and software observations.

### LED Current

LED current was estimated rather than measured directly.

The calculation assumes that the LED's diode-test forward voltage approximates its operating forward voltage.

### Arduino Supply

The Arduino supply voltage was not measured simultaneously with the 4.25 V D8 reading.

Therefore, the exact loaded output-driver voltage drop cannot be determined.

### Timing

The sketch uses a 250 ms delay between control evaluations.

No oscilloscope or timing measurement was used to establish response latency.

### DMM Uncertainty

Instrument calibration and measurement uncertainty were not independently evaluated.

### Fault Simulation

The FAULT variable was controlled through software rather than a physical fault sensor.

The experiment did not validate industrial fault-detection coverage.

### Continuity Investigation

The source of the initial intermittent GUARD OL readings was not conclusively identified.

The final complete-path verification passed with a stable reading of 0.6 Ω.

---

## 21. Experimental Conclusions

The integrated capstone successfully demonstrated a simplified three-condition machine-enable controller.

The analytical expression:

`M = R · G · NOT F`

correctly predicted all eight observed input combinations.

Normal-operation testing established that both RUN and GUARD were required for output activation.

Fault-inhibition testing established that the active simulated fault forced the output OFF.

Fault-recovery testing showed that the controller automatically re-enabled when the fault cleared while RUN and GUARD remained asserted.

DMM measurements confirmed approximately 4.25 V at D8 when the LED was ON and 0.0028 V when it was OFF.

The GUARD continuity investigation demonstrated the value of systematic fault isolation before applying power.

**The capstone met all specified educational control and verification requirements under the tested conditions.**

---

## 22. Related Documents

- [Capstone Overview](README.md)
- [Analytical Predictions](predictions.md)
- [Troubleshooting Record](troubleshooting.md)
- [Electrical Safety Record](safety.md)
