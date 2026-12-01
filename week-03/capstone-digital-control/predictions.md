
# Week 3 — Integrated Capstone: Digital Machine Control and Interlocks
## Analytical Predictions

### 1. Purpose

This document establishes the theoretical predictions for a simplified Arduino-based machine-enable controller.

The controller models a conveyor that may operate only when:

1. The operator requests RUN.
2. The simulated guard is closed.
3. No fault is present.

Two normally-open pushbuttons represent RUN and GUARD. A software-controlled variable represents FAULT.

The physical output is a red LED connected to Arduino D8 through a current-limiting resistor.

The predictions are derived from Boolean algebra, digital input behavior, and elementary DC circuit analysis.

Actual experimental results are recorded separately in `measurements.md`.

---

## 2. System Requirements

| ID | Requirement | Expected behavior |
|---|---|---|
| REQ-01 | RUN permissive | Output disabled unless RUN is requested |
| REQ-02 | GUARD permissive | Output disabled unless guard is closed |
| REQ-03 | Fault inhibition | Active fault always disables output |
| REQ-04 | RUN release | Releasing RUN disables output |
| REQ-05 | Guard opening | Opening guard disables output |
| REQ-06 | Fault recovery | Output follows current input conditions after fault clears |
| REQ-07 | Truth-table completeness | All eight combinations produce expected outputs |
| REQ-08 | Electrical output | D8 voltage follows the computed Boolean result |

The design is combinational.

It contains no maintained RUN command, restart latch, or safety-rated interlock.

---

## 3. Logical Variables

| Symbol | Meaning | TRUE condition |
|---|---|---|
| R | RUN request | RUN button pressed |
| G | Guard status | GUARD button pressed |
| F | Fault status | Simulated fault active |
| M | Machine enable | LED commanded ON |

The GUARD pushbutton represents a closed guard while held.

It is a simulated input, not a physical machine-guard sensor.

---

## 4. Boolean Expression

The machine-enable requirement is:

`M = R · G · NOT F`

Equivalent notation:

`M = R AND G AND (NOT F)`

Arduino implementation:

```cpp
bool machineEnabled =
    runRequested && guardClosed && !faultActive;
```

### Interpretation

The output is TRUE only if:

- RUN is requested.
- The simulated guard is closed.
- The simulated fault is inactive.

Each condition is necessary.

If any required permissive becomes FALSE, the output must become FALSE at the next software evaluation.

---

## 5. Complete Predicted Truth Table

Three Boolean inputs produce:

`2^3 = 8`

possible combinations.

| R | G | F | Predicted M | LED |
|---|---|---|---|---|
| 0 | 0 | 0 | 0 | OFF |
| 0 | 0 | 1 | 0 | OFF |
| 0 | 1 | 0 | 0 | OFF |
| 0 | 1 | 1 | 0 | OFF |
| 1 | 0 | 0 | 0 | OFF |
| 1 | 0 | 1 | 0 | OFF |
| 1 | 1 | 0 | 1 | ON |
| 1 | 1 | 1 | 0 | OFF |

Only one of the eight combinations produces an enabled output.

### Interpretation

The machine-enable command must remain OFF whenever:

- RUN is not requested.
- GUARD is not asserted.
- FAULT is active.

The controller must enable the LED only when:

`R = 1, G = 1, F = 0`

---

## 6. Physical Input Configuration

### 6.1 Arduino Pin Assignments

| Arduino pin | Function | Mode |
|---|---|---|
| D2 | RUN | INPUT_PULLUP |
| D3 | GUARD | INPUT_PULLUP |
| D8 | Machine-enable LED | OUTPUT |

The FAULT input is simulated through the Serial Monitor.

### 6.2 Active-LOW Inputs

Both normally-open pushbuttons connect their respective digital inputs to ground when pressed.

With `INPUT_PULLUP` enabled:

| Physical condition | Electrical input | Digital reading |
|---|---|---|
| Released | Near VCC | HIGH |
| Pressed | Near 0 V | LOW |

### 6.3 Logical Normalization

The software must invert the raw electrical interpretation:

```cpp
bool runRequested =
    (digitalRead(RUN_PIN) == LOW);

bool guardClosed =
    (digitalRead(GUARD_PIN) == LOW);
```

Therefore:

- Released RUN produces `R = 0`.
- Pressed RUN produces `R = 1`.
- Released GUARD produces `G = 0`.
- Pressed GUARD produces `G = 1`.

This prevents confusion between an electrically LOW input and a logically FALSE condition.

---

## 7. Predicted Input Voltages

Previous Arduino laboratory measurements established a supply reference of approximately:

`VCC ≈ 4.46 V`

This is a historical reference measurement, not a new capstone supply measurement.

### RUN Released

The switch is open.

The internal pull-up resistor holds D2 near VCC.

Predicted voltage:

`VD2 ≈ 4.46 V`

Predicted digital reading:

`HIGH`

Logical result:

`R = 0`

### RUN Pressed

The switch closes the input-to-ground path.

Predicted voltage:

`VD2 ≈ 0 V`

Predicted digital reading:

`LOW`

Logical result:

`R = 1`

### GUARD Released

Predicted voltage:

`VD3 ≈ 4.46 V`

Predicted reading:

`HIGH`

Logical result:

`G = 0`

### GUARD Pressed

Predicted voltage:

`VD3 ≈ 0 V`

Predicted reading:

`LOW`

Logical result:

`G = 1`

The actual powered D2 and D3 voltages were not separately measured during the capstone.

Their electrical interpretation was subsequently evaluated using software observations and continuity tests.

---

## 8. Simulated Fault Input

The third variable, F, is not wired to a physical Arduino pin.

It is controlled by Serial Monitor commands.

### Fault Activation

Command:

`F`

Expected program response:

```text
FAULT ACTIVATED
```

Logical result:

`F = 1`

### Fault Clearing

Command:

`C`

Expected program response:

```text
FAULT CLEARED
```

Logical result:

`F = 0`

The input commands are case-insensitive.

### Startup Condition

The program initializes:

```cpp
bool faultActive = false;
```

Therefore, after a normal sketch initialization:

`F = 0`

This creates a limitation: the software fault state is not retained across Arduino resets.

An actual machine controller would require a separate assessment of fault persistence and restart behavior.

---

## 9. Predicted Normal Operation

When no fault is present:

`F = 0`

Therefore:

`NOT F = 1`

The machine-enable equation simplifies to:

`M = R · G`

### Predicted Normal-Operation Table

| R | G | F | M | LED |
|---|---|---|---|---|
| 0 | 0 | 0 | 0 | OFF |
| 0 | 1 | 0 | 0 | OFF |
| 1 | 0 | 0 | 0 | OFF |
| 1 | 1 | 0 | 1 | ON |

The LED should illuminate only when both physical buttons are pressed.

### Predicted RUN Release

Starting from:

`R = 1, G = 1, F = 0, M = 1`

If RUN is released:

`R = 0`

Then:

`M = 0 · 1 · 1 = 0`

The LED should turn OFF after the program detects the change.

### Predicted GUARD Release

Starting from the enabled state:

`R = 1, G = 1, F = 0, M = 1`

If GUARD is released:

`G = 0`

Then:

`M = 1 · 0 · 1 = 0`

The LED should turn OFF.

These are logical predictions rather than measured response-time guarantees.

---

## 10. Predicted Fault Inhibition

When the simulated fault becomes active:

`F = 1`

Therefore:

`NOT F = 0`

The expression becomes:

`M = R · G · 0`

Thus:

`M = 0`

for every combination of RUN and GUARD.

### Predicted Fault-Active Table

| R | G | F | M | LED |
|---|---|---|---|---|
| 0 | 0 | 1 | 0 | OFF |
| 0 | 1 | 1 | 0 | OFF |
| 1 | 0 | 1 | 0 | OFF |
| 1 | 1 | 1 | 0 | OFF |

An active fault must override both permissive inputs.

### Critical Test

With both pushbuttons pressed:

`R = 1, G = 1`

Activate the fault:

`F = 1`

The predicted output is:

`M = 1 · 1 · 0 = 0`

The LED must turn OFF.

---

## 11. Predicted Fault Recovery

The controller has no restart latch.

Its output depends only on current input values.

### Initial Condition

RUN and GUARD are asserted:

`R = 1, G = 1`

FAULT is active:

`F = 1`

Therefore:

`M = 0`

### Fault Clearing

The operator sends `C`.

FAULT changes to:

`F = 0`

Since RUN and GUARD remain asserted:

`M = 1 · 1 · 1 = 1`

The LED should automatically illuminate again.

### Engineering Interpretation

Automatic re-enablement follows directly from the specified combinational expression.

No new RUN press is necessary.

This demonstrates the distinction between Boolean functional correctness and industrial restart-prevention requirements.

A controller that must prevent unexpected restart would need additional state or appropriately designed safety functionality.

---

## 12. Predicted LED Output Voltages

The LED circuit is:

`Arduino D8 → 328.5 Ω resistor → Red LED → GND`

### Output Disabled

When:

`M = 0`

the program drives D8 LOW.

Predicted:

`VD8 ≈ 0 V`

The LED should remain OFF.

### Output Enabled

When:

`M = 1`

the program drives D8 HIGH.

Predicted:

`VD8 ≈ VCC`

The loaded output may be lower than VCC because the Arduino output driver has finite resistance.

Previous Lab 6 measurements established a loaded HIGH voltage of approximately:

`VD8 ≈ 4.24 V`

This historical value provides a useful comparison, not a guarantee of the capstone measurement.

### Output Voltage Prediction Matrix

| R | G | F | M | Expected D8 voltage |
|---|---|---|---|---|
| 0 | 0 | 0 | 0 | Near 0 V |
| 0 | 0 | 1 | 0 | Near 0 V |
| 0 | 1 | 0 | 0 | Near 0 V |
| 0 | 1 | 1 | 0 | Near 0 V |
| 1 | 0 | 0 | 0 | Near 0 V |
| 1 | 0 | 1 | 0 | Near 0 V |
| 1 | 1 | 0 | 1 | Near VCC |
| 1 | 1 | 1 | 0 | Near 0 V |

---

## 13. Estimated LED Current

The measured series resistance is:

`R = 328.5 Ω`

The capstone diode-test forward voltage is:

`VF = 2.023 V`

For an illustrative calculation, assume:

`VD8 ≈ 4.24 V`

based on the previous Lab 6 loaded output measurement.

Using Ohm's Law:

`I ≈ (VD8 - VF) / R`

Substituting:

`I ≈ (4.24 - 2.023) / 328.5`

`I ≈ 0.00675 A`

**Estimated LED current: approximately 6.75 mA**

This is an illustrative prediction based on historical voltage data and the diode-test forward voltage.

The LED's actual forward voltage under normal powered operation may differ from its diode-test result.

No direct LED-current measurement was planned for this capstone.

---

## 14. Estimated Resistor Power

Using the estimated LED current:

`I ≈ 0.00675 A`

Resistor power:

`P = I²R`

`P ≈ (0.00675)² × 328.5`

**Estimated resistor power: approximately 15.0 mW**

Assuming a nominal resistor rating of 0.25 W:

`Utilization ≈ (0.0150 / 0.25) × 100`

**Estimated utilization: approximately 6.0%**

The estimated power dissipation is substantially below the assumed rating.

The actual resistor rating was not independently verified.

---

## 15. Predicted Wiring-Fault Behavior

### 15.1 Disconnected RUN Signal Wire

RUN uses a normally-open switch with an internal pull-up.

If the signal wire becomes disconnected, D2 will generally remain HIGH because of the pull-up resistor.

The software interprets:

`R = 0`

Therefore:

`M = 0`

regardless of GUARD and FAULT.

The controller cannot distinguish a disconnected RUN signal wire from a normally released button using a single static digital reading.

### 15.2 Disconnected GUARD Signal Wire

If the GUARD signal wire becomes disconnected, D3 will generally remain HIGH.

The software interprets:

`G = 0`

Therefore:

`M = 0`

The controller cannot necessarily distinguish an open wire from a released GUARD pushbutton.

### 15.3 RUN Input Shorted to Ground

If D2 is unintentionally connected directly to ground, the Arduino reads LOW continuously.

The software interprets:

`R = 1`

even when the RUN button is physically released.

If GUARD is also TRUE and FAULT is FALSE, the controller may enable the LED unexpectedly.

### 15.4 GUARD Input Shorted to Ground

If D3 is unintentionally connected to ground, the Arduino reads LOW continuously.

The software interprets:

`G = 1`

even when the GUARD button is released.

The intended guard permissive would be bypassed.

### Diagnostic Significance

Open-circuit and short-circuit faults may produce different consequences.

The fault response depends on:

- Sensor contact type.
- Electrical input polarity.
- Software interpretation.
- Diagnostic architecture.
- Redundancy and monitoring.

These predictions do not establish functional-safety performance.

---

## 16. Predicted Measurement and Verification Plan

### Unpowered Verification

| Test | Expected result |
|---|---|
| RUN released | OL |
| RUN pressed | Near 0 Ω |
| GUARD released | OL |
| GUARD pressed | Near 0 Ω |
| Series resistor | Approximately 328.5 Ω |
| LED forward diode test | Forward conduction |
| LED reverse diode test | OL |

### Powered Verification

| Test | Expected result |
|---|---|
| Initial controller state | M=0, LED OFF |
| RUN only | M=0, LED OFF |
| GUARD only | M=0, LED OFF |
| RUN and GUARD, no fault | M=1, LED ON |
| Any input combination with active fault | M=0, LED OFF |
| Fault clears with RUN and GUARD held | M=1, LED ON |
| RUN released | M=0, LED OFF |
| GUARD released | M=0, LED OFF |

### Electrical Verification

Measure D8 relative to common ground in three conditions:

1. Disabled, no fault.
2. Enabled, no fault.
3. Disabled by active fault.

The measured voltages should agree with the expected logical output states.

---

## 17. Assumptions and Limitations

The analytical model assumes:

- Correctly wired normally-open pushbuttons.
- Functional Arduino internal pull-up resistors.
- A stable USB supply.
- Negligible switch resistance when closed.
- Correct software pin assignments.
- Correct LED orientation.
- A functioning series resistor.
- Accurate software command interpretation.
- No unintended shorts or open circuits.

The model does not quantify:

- Mechanical switch bounce.
- Electrical interference.
- Arduino reset and boot behavior.
- USB supply variation.
- Digital-input transition timing.
- Guaranteed fault-response latency.
- Output-driver voltage drop.
- Actual LED current.
- Instrument measurement uncertainty.
- Long-term component reliability.

The program's 250 ms delay limits how frequently the controller evaluates its inputs.

The circuit is not suitable for real machine-safety applications.

---

## 18. Expected Engineering Outcome

The capstone should demonstrate that:

1. Operating requirements can be expressed using Boolean algebra.
2. Active-LOW electrical inputs can be converted into meaningful control variables.
3. Three logical conditions can be evaluated using two physical inputs and one simulated fault.
4. An active fault overrides otherwise valid operating requests.
5. A purely combinational controller automatically re-enables after fault clearing if all permissives remain asserted.
6. Physical voltage measurements can verify software-controlled output behavior.
7. Systematic continuity testing can isolate possible wiring or measurement problems.
8. A requirements-to-verification matrix can connect design specifications to experimental evidence.

**The intended educational outcome is a controller whose behavior can be predicted mathematically, implemented in software, and verified through physical measurements.**

---

## 19. Related Documents

- [Capstone Overview](README.md)
- [Experimental Measurements](measurements.md)
- [Troubleshooting Record](troubleshooting.md)
- [Electrical Safety Record](safety.md)
