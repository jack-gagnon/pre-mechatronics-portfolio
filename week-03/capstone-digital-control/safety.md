
# Week 3 — Integrated Capstone: Digital Machine Control and Interlocks
## Electrical Safety Record

### 1. Purpose

This document records the electrical safety practices and control-system limitations associated with the Week 3 Integrated Capstone.

The experiment implemented a simplified machine-enable controller using an Arduino Uno, two normally-open pushbuttons, a software-simulated fault, and a red LED.

The control expression was:

`M = R · G · NOT F`

The LED represented a machine-enable command. No conveyor motor or hazardous actuator was connected.

All physical experimentation used low-voltage Arduino circuitry powered through USB.

---

## 2. Equipment and Operating Conditions

| Component | Specification |
|---|---|
| Microcontroller | ELEGOO Arduino Uno |
| RUN input | Normally-open pushbutton |
| GUARD input | Normally-open pushbutton |
| FAULT input | Software simulation |
| Machine-enable output | Red LED |
| Series resistor | 328.5 Ω, measured |
| Power source | Arduino USB |
| Measurement instrument | Digital multimeter |
| RUN input pin | D2 |
| GUARD input pin | D3 |
| Output pin | D8 |
| Serial communication | 9600 baud |

The circuit reused the physical configuration verified during Week 3, Lab 6.

---

## 3. Hazard Assessment

| Hazard | Potential consequence | Preventive measure |
|---|---|---|
| Incorrect wiring | Unintended electrical connections | Visual inspection and continuity testing |
| Direct supply short | Excessive current or component damage | Unpowered inspection before USB connection |
| Arduino output short | Excessive output-pin current | Verify LED series circuit |
| LED without current limiting | Damage to LED or Arduino output | Use measured 328.5 Ω resistor |
| Reversed LED | Incorrect operation | Verify using diode-test mode |
| Resistance measurement on powered circuit | Invalid readings or instrument damage | Disconnect USB before passive testing |
| Incorrect DMM mode/socket | Short circuit or measurement error | Verify meter settings and leads |
| Unintended RUN input assertion | Unexpected enable command | Verify input polarity and logic |
| Unintended GUARD input assertion | Permissive bypass | Verify wiring and physical input states |
| Software fault-state reset | Loss of simulated fault inhibition | Document reset behavior and avoid real machine connection |
| Automatic re-enable after fault clearing | Unexpected restart in a real machine | Use LED-only educational setup |
| Misinterpretation as safety-rated control | Inadequate protection from hazardous machinery | Explicitly prohibit real machinery use |

---

## 4. Initial Bench Safety Inspection

Before beginning the capstone:

- Arduino USB was disconnected.
- The previous Lab 6 circuit remained assembled.
- Both normally-open pushbuttons were available.
- The red LED and series resistor were present.
- No unexpected equipment concerns were reported.
- Portfolio directories were created before testing.

The existing circuit was inspected before power was applied.

A pre-power photograph was captured:

`photos/pre-power-circuit.HEIC`

This preserved the initial wiring configuration for later review.

---

## 5. Power Isolation Procedure

USB power was disconnected during all passive electrical measurements.

The Arduino input jumper ends were isolated during resistance testing to avoid unintended measurement paths through connected electronics.

### Procedure

1. Disconnect Arduino USB.
2. Confirm that the circuit is unpowered.
3. Isolate relevant Arduino signal and ground connections.
4. Select the appropriate DMM measurement mode.
5. Perform continuity, resistance, or diode tests.
6. Restore connections after testing.
7. Perform a final visual inspection.
8. Reconnect USB only after the circuit passes verification.

No wiring changes were made while the Arduino was powered.

---

## 6. RUN Input Safety Verification

The RUN pushbutton was connected between Arduino D2 and ground.

Its input was configured using `INPUT_PULLUP`.

### Recorded Measurements

| RUN state | Measured resistance |
|---|---|
| Released | OL |
| Pressed | 0.6 Ω |

The input circuit passed its continuity tests.

### Electrical Interpretation

With the switch released, the internal pull-up holds D2 HIGH.

With the switch pressed, D2 is pulled LOW.

The software interprets LOW as an active RUN request.

A disconnected RUN signal wire will generally produce the same logical result as a released button.

This is a limitation of the simple input circuit.

---

## 7. GUARD Input Safety Investigation

The GUARD pushbutton was connected between Arduino D3 and ground.

It was also configured using `INPUT_PULLUP`.

### Initial Discrepancy

The initial complete-path resistance test returned:

| GUARD state | Measured resistance |
|---|---|
| Released | OL |
| Pressed | OL |

The pressed-state result was not acceptable for proceeding to powered testing.

### Corrective Procedure

Rather than applying power, the input network was investigated using isolated resistance measurements.

The pushbutton, jumpers, terminal strips, and progressive input-to-ground paths were tested.

### Representative Diagnostic Results

| Test | Measured resistance |
|---|---|
| GUARD switch pressed | 0.4 Ω |
| Ground jumper D30 → C20 | 0.2 Ω |
| Ground jumper D20 → I26 | 0.2 Ω |
| I32 → C20, GUARD pressed | 0.4 Ω |
| I32 → I26, GUARD pressed | 0.8 Ω |
| Final I32 → H26, GUARD pressed | 0.6 Ω |

The final complete-path test passed with a stable reading.

No wiring modification was necessary.

The cause of the earlier OL readings was not conclusively determined.

Possible intermittent probe contact was considered but not independently confirmed.

### Safety Lesson

An unexpected electrical measurement should be investigated before applying power.

A successful component-level test does not automatically establish that the entire circuit path is continuous.

---

## 8. LED Output Circuit Safety

The LED output circuit was:

`Arduino D8 → 328.5 Ω resistor → Red LED → GND`

The resistor limited current through the LED and Arduino output.

### Unpowered Measurements

| Measurement | Result |
|---|---|
| Series resistor | 328.5 Ω |
| LED forward diode-test voltage | 2.023 V |
| LED reverse diode test | OL |

The measurements were consistent with the intended series circuit and LED orientation.

The diode-test voltage is not necessarily the same as the LED voltage during normal powered operation.

---

## 9. Estimated Output Current

Measured D8 HIGH voltage:

`VOH = 4.25 V`

Measured series resistor:

`R = 328.5 Ω`

Measured LED diode-test voltage:

`VF = 2.023 V`

Assuming the LED's forward voltage under load approximates its diode-test voltage:

`I ≈ (VOH - VF) / R`

`I ≈ (4.25 - 2.023) / 328.5`

**Estimated LED current: approximately 6.78 mA**

This is a calculation, not a direct current measurement.

### Estimated Resistor Power

`P = I²R`

`P ≈ (0.00678)² × 328.5`

**Estimated dissipation: approximately 15.1 mW**

Assuming a resistor rating of 0.25 W:

**Estimated utilization: approximately 6.0%.**

The actual resistor rating was not independently verified.

---

## 10. Powered Voltage Measurement Safety

The Arduino output voltage was measured using the DMM in DC voltage mode.

### Probe Placement

| DMM probe | Breadboard position |
|---|---|
| Positive | I40 |
| Negative | I44 |

### Precautions

- Use the DMM voltage input and COM sockets.
- Select DC voltage mode.
- Avoid bridging adjacent breadboard connections.
- Keep probe placement stable.
- Do not change wiring while the circuit is powered.
- Remove DMM probes before demonstration recording.

### Recorded Measurements

| Operating condition | D8 voltage |
|---|---:|
| Disabled, no fault | 0.0028 V |
| Enabled, no fault | 4.25 V |
| Disabled by active fault | 0.0028 V |

All observed LED states agreed with the voltage measurements.

---

## 11. Software Control Safety

### Active-LOW Normalization

The program interpreted the physical button states using:

```cpp
bool runRequested = (digitalRead(RUN_PIN) == LOW);
bool guardClosed = (digitalRead(GUARD_PIN) == LOW);
```

This prevented incorrect interpretation of electrical LOW as logical FALSE.

### Boolean Enable Expression

```cpp
bool machineEnabled =
    runRequested && guardClosed && !faultActive;
```

The controller enabled the LED only when all required conditions were satisfied.

### Output Initialization

The sketch established LOW on the D8 output latch before configuring the pin as an output.

This supported the intended disabled state during normal program initialization.

It did not establish guaranteed safety behavior throughout Arduino reset, bootloader execution, or hardware failures.

---

## 12. Fault-Inhibition Verification

The simulated fault was activated through the Serial Monitor using the command:

`F`

With the fault active:

`F = 1`

The Boolean expression forces:

`M = 0`

regardless of RUN and GUARD states.

### Results

| R | G | F | Observed M |
|---|---|---|---|
| 0 | 0 | 1 | 0 |
| 0 | 1 | 1 | 0 |
| 1 | 0 | 1 | 0 |
| 1 | 1 | 1 | 0 |

All four fault-active combinations passed.

Three repeated trials were successful.

No unexpected output activation was observed.

This verifies the educational software behavior, not industrial functional-safety performance.

---

## 13. Automatic Restart Hazard

The controller was intentionally implemented without a restart latch.

### Verified Behavior

When RUN and GUARD were asserted and the simulated fault was active:

`R = 1, G = 1, F = 1`

the output remained OFF.

After the fault was cleared:

`R = 1, G = 1, F = 0`

the output automatically became ON.

Three successful trials confirmed this behavior.

### Hazard in Real Machinery

If the LED were replaced with an actual machine actuator, automatic re-enablement could create an unexpected restart hazard.

Depending on the application, preventing unexpected restart may require:

- A deliberate reset action.
- A fresh RUN request.
- A restart-inhibit state.
- Appropriate safety-rated hardware.
- Fault monitoring.
- Validation against the applicable machine risk assessment and requirements.

These functions were not implemented in this educational controller.

---

## 14. Software Fault-State Retention

The program initializes:

```cpp
bool faultActive = false;
```

This means the simulated fault variable is cleared when the sketch restarts.

### Potential Consequence

A reset during an active simulated fault could result in the output being enabled after initialization if both physical permissives remain asserted.

This behavior follows from the software design.

It was not experimentally tested as a reset-under-fault scenario.

### Safety Limitation

A software variable that defaults to no fault is not a substitute for hardware fault detection, supervised inputs, or persistent fault handling.

The capstone must not be connected to real machinery.

---

## 15. Input Wiring Fault Considerations

### Open RUN Wire

An open RUN wire generally leaves D2 HIGH through the internal pull-up.

The software interprets RUN as not requested.

This tends to inhibit the enable output under the tested design.

However, the circuit does not independently detect that the wire is disconnected.

### Open GUARD Wire

An open GUARD wire generally leaves D3 HIGH.

The software interprets the simulated guard as not closed.

The output remains disabled.

Again, the open circuit is not distinguished from an intentionally released button.

### RUN Shorted to Ground

A short to ground could force the RUN input LOW.

The software would interpret RUN as requested.

### GUARD Shorted to Ground

A short to ground could force the GUARD input LOW.

The software would interpret the simulated guard as closed.

Such a fault could bypass the intended permissive logic.

### Safety Conclusion

Correct Boolean logic does not guarantee correct physical input-state information.

Reliable machine-control systems require appropriate electrical architecture and fault diagnostics.

---

## 16. Functional Safety Limitations

The capstone uses general-purpose Arduino hardware.

It does not implement a safety-rated control system.

The following were outside the scope of the experiment:

- Safety-rated guard monitoring.
- Dual-channel input architecture.
- Emergency-stop circuitry.
- Safety-rated output switching.
- Restart prevention.
- Fault-memory retention.
- Diagnostic coverage.
- Safety validation.
- Guaranteed response time.
- Industrial environmental and electrical robustness.

The GUARD input is a manually operated pushbutton.

The FAULT input is a software-simulated variable.

The LED is a visual indicator.

No motor or actuator was connected.

The project must not be used as the sole controller or protective device for hazardous machinery.

---

## 17. Demonstration Safety

The final demonstration recorded:

1. Both buttons released.
2. RUN pressed independently.
3. RUN and GUARD pressed.
4. Simulated fault activated.
5. Simulated fault cleared.
6. RUN released.
7. GUARD released.

The demonstration showed the LED and Serial Monitor together.

After recording:

- Both pushbuttons were released.
- The simulated fault was cleared.
- The output returned to OFF.
- The Serial Monitor was closed.
- Arduino USB was disconnected.
- The breadboard remained assembled.

The final circuit was left unpowered.

---

## 18. Response to Unexpected Behavior

If an unexpected condition occurs in future labs:

1. Stop operating the circuit.
2. Release the physical controls.
3. Disconnect USB when safe to do so.
4. Inspect the wiring for unintended connections.
5. Verify component orientation.
6. Confirm DMM settings before further testing.
7. Measure resistance only with power disconnected.
8. Isolate the faulty section.
9. Apply corrections with power removed.
10. Repeat the pre-power verification.
11. Restore power only after the discrepancy is resolved.

If a component becomes unusually hot, emits smoke, or shows visible damage, disconnect power and inspect it before reuse.

---

## 19. Final Safety Checklist

| Safety requirement | Result |
|---|---|
| USB disconnected during initial inspection | Pass |
| RUN continuity verified | Pass |
| GUARD discrepancy investigated before power-up | Pass |
| GUARD final continuity verified | Pass |
| LED resistor verified | Pass |
| LED polarity verified | Pass |
| Arduino connections restored before power-up | Pass |
| Initial output OFF | Pass |
| Normal-operation truth table verified | Pass |
| Fault-inhibition truth table verified | Pass |
| Fault-recovery behavior characterized | Pass |
| Powered voltage measurements performed in DC voltage mode | Pass |
| No hazardous actuator connected | Confirmed |
| Final output OFF | Pass |
| USB disconnected after demonstration | Pass |

---

## 20. Safety Conclusions

The Week 3 Integrated Capstone was completed using low-voltage circuitry and an LED-only output.

The primary safety achievements were:

1. Performing unpowered circuit verification before USB power-up.
2. Investigating an unexpected GUARD continuity result rather than ignoring it.
3. Confirming current-limiting resistance and LED polarity.
4. Correctly interpreting active-LOW digital inputs.
5. Verifying that an active simulated fault inhibited the output.
6. Demonstrating and documenting automatic re-enablement after fault clearing.
7. Identifying the limitations of simple Arduino-based machine-control logic.
8. Returning the circuit to a safe, unpowered final state.

**The principal engineering lesson is that mathematically correct control logic must be accompanied by electrical verification, fault analysis, and appropriate machine-safety design before it can be considered suitable for real industrial use.**

---

## 21. Related Documents

- [Capstone Overview](README.md)
- [Analytical Predictions](predictions.md)
- [Experimental Measurements](measurements.md)
- [Troubleshooting Record](troubleshooting.md)
