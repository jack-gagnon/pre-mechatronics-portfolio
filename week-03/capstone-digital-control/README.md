
# Week 3 — Integrated Capstone: Digital Machine Control and Interlocks

## Overview

This capstone develops and validates a simplified machine-enable controller using an ELEGOO Arduino Uno, two normally-open pushbuttons, and a red LED.

The controller models an automated conveyor that may operate only when:

1. An operator requests RUN.
2. The simulated machine guard is closed.
3. No fault is present.

Two physical pushbuttons represent RUN and GUARD. A third logical input, FAULT, is controlled through the Arduino Serial Monitor.

The red LED represents the machine-enable command. No conveyor motor or hazardous actuator is connected.

The project integrates Boolean algebra, active-LOW digital inputs, Arduino programming, electrical verification, and systematic troubleshooting.

**Final result:** All eight truth-table combinations passed. Normal operation, fault inhibition, and automatic re-enablement were verified across three repeated trials.

---

## 1. Learning Objectives

- Translate machine operating requirements into Boolean expressions.
- Construct and verify a complete three-input truth table.
- Normalize active-LOW electrical inputs into logical variables.
- Implement a three-condition machine-enable controller.
- Verify normal operation and fault inhibition.
- Investigate automatic restart following fault clearing.
- Diagnose discrepancies using systematic continuity measurements.
- Measure physical output voltages with a digital multimeter.
- Document the design, experiments, and results in an engineering portfolio.

---

## 2. Equipment

| Component | Specification |
|---|---|
| Microcontroller | ELEGOO Arduino Uno |
| Breadboard | Solderless breadboard |
| RUN input | Normally-open pushbutton |
| GUARD input | Normally-open pushbutton |
| FAULT input | Software simulation |
| Output indicator | Red LED |
| Current-limiting resistor | 328.5 Ω, measured |
| Measurement instrument | Digital multimeter |
| Power source | Arduino USB |
| Programming environment | Arduino IDE |
| Serial Monitor | 9600 baud |

The physical circuit reused the verified wiring from Week 3, Lab 6.

---

## 3. Engineering Requirements

The simulated conveyor controller must satisfy the following requirements.

| ID | Requirement |
|---|---|
| REQ-01 | The machine must not enable unless RUN is requested. |
| REQ-02 | The machine must not enable unless the simulated guard is closed. |
| REQ-03 | An active fault must inhibit the machine-enable output. |
| REQ-04 | Releasing RUN must disable the output at the next logic evaluation. |
| REQ-05 | Opening the simulated guard must disable the output. |
| REQ-06 | Clearing a fault must permit operation only when RUN and GUARD are asserted. |
| REQ-07 | The controller must correctly evaluate all eight possible input combinations. |
| REQ-08 | The physical output voltage must correspond to the computed Boolean output. |

The controller uses combinational logic without a latched RUN state or restart interlock.

Consequently, if RUN and GUARD remain asserted while a fault clears, the machine-enable output automatically returns to ON.

This behavior is intentional for the educational exercise and is not an appropriate substitute for a validated industrial restart-prevention function.

---

## 4. Boolean Control Design

### Logical Variables

| Variable | Meaning when TRUE |
|---|---|
| R | Operator requests RUN |
| G | Simulated guard is closed |
| F | Fault is active |
| M | Machine-enable output is ON |

### Boolean Expression

The machine-enable condition is:

`M = R · G · NOT F`

Equivalent Arduino C++ expression:

```cpp
bool machineEnabled =
    runRequested && guardClosed && !faultActive;
```

This expression ensures that the output is enabled only when all required conditions are satisfied.

### Complete Truth Table

| R | G | F | Predicted M | Observed M | Result |
|---|---|---|---|---|---|
| 0 | 0 | 0 | 0 | 0 | Pass |
| 0 | 0 | 1 | 0 | 0 | Pass |
| 0 | 1 | 0 | 0 | 0 | Pass |
| 0 | 1 | 1 | 0 | 0 | Pass |
| 1 | 0 | 0 | 0 | 0 | Pass |
| 1 | 0 | 1 | 0 | 0 | Pass |
| 1 | 1 | 0 | 1 | 1 | Pass |
| 1 | 1 | 1 | 0 | 0 | Pass |

**Truth-table verification: 8/8 passed.**

---

## 5. Circuit Design

### Arduino Pin Assignments

| Pin | Function | Configuration |
|---|---|---|
| D2 | RUN request | `INPUT_PULLUP` |
| D3 | GUARD simulation | `INPUT_PULLUP` |
| D8 | Machine-enable LED | `OUTPUT` |
| GND | Common ground | Ground reference |

### Active-LOW Input Operation

Each pushbutton connects its Arduino input to ground when pressed.

The internal pull-up resistor holds the input HIGH when released.

| Pushbutton state | Arduino reading | Logical value |
|---|---|---|
| Released | HIGH | 0 |
| Pressed | LOW | 1 |

The sketch normalizes the input readings:

```cpp
bool runRequested =
    (digitalRead(RUN_PIN) == LOW);

bool guardClosed =
    (digitalRead(GUARD_PIN) == LOW);
```

The GUARD pushbutton represents a closed guard only while held.

It is not a physical machine-guard sensor.

### Physical Breadboard Connections

| Component | Connection |
|---|---|
| RUN pushbutton | E20, F20, E22, F22 |
| GUARD pushbutton | E30, F30, E32, F32 |
| Arduino D2 | J22 |
| Arduino D3 | J32 |
| Input GND | J26 |
| RUN ground jumper | D20 → I26 |
| GUARD ground jumper | D30 → C20 |
| Arduino D8 | J40 |
| Series resistor | H40 → J42 |
| LED anode | H42 |
| LED cathode | H44 |
| Output GND | J44 |

No external Arduino 5V jumper was required because the inputs used internal pull-up resistors.

### Circuit Schematic

![Digital Machine Control Circuit](schematics/digital-control-circuit.png)

### Pre-Power Photograph

[View the pre-power circuit photograph](photos/pre-power-circuit.HEIC)

The photograph preserves the assembled hardware configuration before powered testing.

---

## 6. Software Implementation

The Arduino sketch implements the machine-enable expression and prints the current logical states.

### Program

[View machine_enable_controller.ino](machine_enable_controller.ino)

### Simulated Fault Commands

The Serial Monitor provides two commands:

| Command | Action |
|---|---|
| `F` | Activate the simulated fault |
| `C` | Clear the simulated fault |

The commands are case-insensitive.

When a fault is activated:

```cpp
faultActive = true;
```

When cleared:

```cpp
faultActive = false;
```

The program repeatedly evaluates the current RUN, GUARD, and FAULT conditions.

The software uses a 250 ms delay between evaluations.

This is an educational polling implementation, not a deterministic or safety-rated control system.

### Example Serial Output

Normal operation:

```text
R=1 G=1 F=0 M=1
```

Fault inhibition:

```text
FAULT ACTIVATED
R=1 G=1 F=1 M=0
```

Fault clearing:

```text
FAULT CLEARED
R=1 G=1 F=0 M=1
```

---

## 7. Pre-Power Electrical Verification

All resistance, continuity, and diode-test measurements were performed with the Arduino unpowered and relevant connections isolated.

### RUN Input

| State | Measured resistance |
|---|---|
| Released | OL |
| Pressed | 0.6 Ω |

### GUARD Input

An initial GUARD input-to-ground continuity measurement returned OL while the button was pressed.

A systematic diagnostic sequence was performed.

| Test | Measured result |
|---|---|
| GUARD switch C30 → H32, released | OL |
| GUARD switch C30 → H32, pressed | 0.4 Ω |
| D30 → C20 jumper | 0.2 Ω |
| D20 → I26 jumper | 0.2 Ω |
| I32 → H32 | 0.2 Ω |
| I26 → H26 | 0.0 Ω |
| C30 → D30 | 0.0 Ω |
| C20 → D20 | 0.1 Ω |
| I32 → C20, GUARD pressed | 0.4 Ω |
| I32 → I26, GUARD pressed | 0.8 Ω |
| Final I32 → H26, released | OL |
| Final I32 → H26, pressed | 0.6 Ω |

The final complete-path test passed without requiring a wiring modification.

The earlier inconsistent OL measurements may have involved intermittent meter-probe contact, but the cause was not conclusively established.

### LED Circuit

| Measurement | Result |
|---|---|
| Series resistor | 328.5 Ω |
| LED forward diode-test voltage | 2.023 V |
| LED reverse diode-test result | OL |

The LED's diode-test voltage was measured under the multimeter's test conditions, not during normal powered operation.

---

## 8. Powered Functional Verification

### Initial State

The controller compiled and uploaded successfully.

With both pushbuttons released and the simulated fault cleared:

```text
R=0 G=0 F=0 M=0
```

The LED remained OFF.

### Normal Operation — F = 0

| R | G | M | LED |
|---|---|---|---|
| 0 | 0 | 0 | OFF |
| 0 | 1 | 0 | OFF |
| 1 | 0 | 0 | OFF |
| 1 | 1 | 1 | ON |

All four conditions passed.

The test was repeated three times successfully.

Releasing RUN or GUARD independently disabled the output.

### Fault Inhibition — F = 1

| R | G | M | LED |
|---|---|---|---|
| 0 | 0 | 0 | OFF |
| 0 | 1 | 0 | OFF |
| 1 | 0 | 0 | OFF |
| 1 | 1 | 0 | OFF |

All four conditions passed.

The test was repeated three times successfully.

An active fault inhibited the machine-enable command, even with both physical permissives asserted.

---

## 9. Fault Recovery and Automatic Restart

The controller's recovery behavior was evaluated by:

1. Activating the simulated fault.
2. Pressing and holding RUN and GUARD.
3. Confirming that the LED remained OFF.
4. Clearing the fault without releasing either button.
5. Observing the LED automatically turn ON.
6. Releasing RUN and confirming the LED returned to OFF.

### Observed Transition

Before clearing the fault:

```text
R=1 G=1 F=1 M=0
```

After clearing the fault:

```text
R=1 G=1 F=0 M=1
```

**Three successful trials were completed.**

### Engineering Interpretation

The output automatically re-enabled because the controller contains no restart memory or latch.

Once the fault was cleared, all three Boolean conditions were satisfied.

This demonstrates a limitation of purely combinational machine-enable logic.

Real machinery may require a deliberate reset and fresh start request, depending on its risk assessment and applicable safety requirements.

---

## 10. Physical Output Voltage Measurements

Arduino D8 was measured relative to the LED ground node.

DMM connections:

- Positive probe: I40.
- Negative probe: I44.
- Measurement mode: DC voltage.

| Operating condition | Measured D8 voltage | LED |
|---|---:|---|
| R=0, G=0, F=0 | 0.0028 V | OFF |
| R=1, G=1, F=0 | 4.25 V | ON |
| R=1, G=1, F=1 | 0.0028 V | OFF |

All three readings agreed with the logical machine-enable state.

### Comparison With Lab 6

The HIGH output measured during Lab 6 was approximately 4.24 V.

The capstone HIGH output was 4.25 V.

Difference:

`4.25 V - 4.24 V = 0.01 V`

The measurements were closely consistent under the respective test conditions.

The Arduino supply voltage was not simultaneously measured, so the readings do not independently establish the output driver's voltage drop.

---

## 11. Requirements Verification Matrix

| Requirement | Verification method | Result |
|---|---|---|
| REQ-01: RUN required | Normal-operation truth table | Pass |
| REQ-02: GUARD required | Normal-operation truth table | Pass |
| REQ-03: Fault inhibits output | Fault-active truth table | Pass |
| REQ-04: Releasing RUN disables output | RUN release test | Pass |
| REQ-05: Opening GUARD disables output | GUARD release test | Pass |
| REQ-06: Fault clearing respects current conditions | Fault recovery sequence | Pass |
| REQ-07: All input combinations correct | Eight-state truth table | 8/8 |
| REQ-08: Physical output follows logic | DMM output voltage measurements | Pass |

All specified educational requirements passed the performed verification tests.

---

## 12. Demonstration Video

The final demonstration captures seven operating states:

1. Both pushbuttons released, no fault — LED OFF.
2. RUN pressed, GUARD released — LED OFF.
3. RUN and GUARD pressed — LED ON.
4. Fault activated with both buttons pressed — LED OFF.
5. Fault cleared with both buttons held — LED ON.
6. RUN released — LED OFF.
7. GUARD released — LED OFF.

The demonstration includes the Arduino Serial Monitor and physical LED response.

[Watch the machine-control demonstration](demo/machine-control-demo.mp4)

The original MOV recording is retained locally and excluded from Git.

---

## 13. Safety and Limitations

This experiment used low-voltage Arduino circuitry and a current-limited LED output.

Safety practices included:

- Disconnecting USB during wiring inspection and resistance measurements.
- Isolating Arduino connections for passive circuit testing.
- Verifying both input paths before power-up.
- Checking LED polarity and series resistance.
- Using the DMM's DC voltage mode for powered output measurements.
- Disconnecting USB following the final demonstration.

### Important Limitations

This is not a safety-rated industrial controller.

The GUARD input is a manually operated pushbutton rather than a monitored guard sensor.

The FAULT input is simulated in software and resets to `false` when the Arduino restarts.

The controller has no dedicated STOP circuit, restart interlock, fault-memory retention, redundancy, or diagnostic supervision.

The 250 ms polling delay does not establish a guaranteed safety response time.

The LED represents a machine-enable command; no motor is connected.

The experiment does not demonstrate compliance with machinery safety standards.

---

## 14. Portfolio Files

### Arduino Program

- [Machine Enable Controller](machine_enable_controller.ino)

### Documentation

- [Analytical Predictions](predictions.md)
- [Experimental Measurements](measurements.md)
- [Troubleshooting Record](troubleshooting.md)
- [Electrical Safety Record](safety.md)

### Circuit Evidence

- [Electrical Schematic](schematics/digital-control-circuit.png)
- [Pre-Power Circuit Photograph](photos/pre-power-circuit.HEIC)

### Demonstration

- [Machine Control Demonstration](demo/machine-control-demo.mp4)

---

## 15. Engineering Conclusions

### Boolean Logic and Control Requirements

The operating requirements were successfully translated into a three-input Boolean expression.

All eight possible combinations were tested, and every observed output matched the predicted result.

### Electrical Input Interpretation

The Arduino's internal pull-up resistors enabled the use of normally-open pushbuttons as active-LOW digital inputs.

Software normalization converted the electrical input states into meaningful logical variables.

### Fault Inhibition

The controller prevented activation whenever the simulated fault was active.

This behavior was verified independently of RUN and GUARD states.

### Automatic Re-Enable Behavior

Clearing the simulated fault while RUN and GUARD remained asserted caused the machine-enable command to return automatically.

This result demonstrated the distinction between combinational Boolean correctness and more advanced restart-protection requirements.

### Troubleshooting

The GUARD continuity discrepancy was investigated using progressively longer resistance measurements.

The final circuit passed complete-path verification without any wiring changes.

### Electrical Verification

The measured D8 output voltage was approximately 4.25 V when enabled and 0.0028 V when disabled.

These physical measurements supported the Serial Monitor and LED observations.

---

## 16. Final Result

**The Week 3 Integrated Capstone successfully demonstrated the design, implementation, testing, and verification of a simplified digital machine-enable controller.**

The project connected theoretical Boolean algebra to real electrical inputs and a measurable physical output.

It also highlighted an essential controls-engineering principle:

**A control system can satisfy its Boolean specification while still requiring additional design measures for safe operation in a real industrial environment.**
