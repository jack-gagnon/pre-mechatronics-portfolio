# Lab 9 — Digital Input Characterization and Software Debouncing

| Field | Value |
|---|---|
| Course | Mechatronics Preparatory Course |
| Week | 5 |
| Laboratory | 9 |
| Platform | Arduino Uno (ELEGOO) |

## Overview

This laboratory investigates how an Arduino interprets digital input signals and how pull-up resistors and software debouncing contribute to reliable pushbutton operation.

A normally open START pushbutton was connected to Arduino D2 and tested using both the ATmega328P's internal pull-up and an external 9.95 kΩ resistor.

Digital input voltages were measured using a multimeter, then compared against guaranteed LOW and HIGH input thresholds.

A nonblocking 50 ms debounce algorithm was implemented and validated through physical button testing and a deterministic short-pulse simulation.

## Learning Objectives

1. Configure active-LOW digital inputs using internal and external pull-up resistors.
2. Measure HIGH and LOW input voltages with a digital multimeter.
3. Calculate guaranteed digital input thresholds and static noise margins.
4. Compare resistor current, power dissipation, and susceptibility to leakage current.
5. Implement a nonblocking software debouncer using `millis()`.
6. Distinguish raw input transitions from accepted button-state transitions.
7. Diagnose misleading in-circuit resistance measurements.
8. Document experimental limitations and safe laboratory procedures.

## Hardware and Equipment

| Component | Description |
|---|---|
| Microcontroller | ELEGOO Arduino Uno |
| Input device | Normally open START pushbutton |
| External pull-up | 9.95 kΩ, measured |
| Measurement instrument | Digital multimeter |
| Prototyping hardware | Breadboard and jumper wires |
| Development environment | Arduino IDE and Serial Monitor |

The existing Week 4 transistor-driven LED circuit remained physically installed. Its positive supply was disconnected during external pull-up and debounce testing, and Arduino D8 remained LOW.

No motor, energized relay, or industrial actuator was used.

## Circuit Configuration

### Internal Pull-Up

Arduino D2 was configured with:

`pinMode(START_PIN, INPUT_PULLUP);`

The pushbutton connected D2 to ground when pressed.

- START released: D2 HIGH
- START pressed: D2 LOW

### External Pull-Up

The internal pull-up was disabled:

`pinMode(START_PIN, INPUT);`

The measured 9.95 kΩ resistor connected Arduino 5 V to D2.

The pushbutton remained connected between D2 and ground.

### External Pull-Up Breadboard Connections

| Connection | Location |
|---|---|
| 9.95 kΩ resistor | A50–A54 |
| Arduino 5 V | E50 |
| Resistor output to D2 node | E54 → H14 |
| Arduino D2 | J14 |
| Arduino GND | J16 |
| START pushbutton | Rows 14 and 16, straddling center trench |
| Week 4 LED positive supply | Disconnected at J28 |

All wiring modifications were performed with USB power disconnected.

## Electrical Measurements

### Internal vs. External Pull-Up

| Parameter | Internal | External |
|---|---:|---:|
| D2, START released | 4.43 V | 4.46 V |
| D2, START pressed | 0.00 V | 0.000 V |
| Input state, released | HIGH | HIGH |
| Input state, pressed | LOW | LOW |
| Three-cycle button test | Passed | Passed |

The Arduino supply voltage was measured at 4.46 V during input characterization.

### Digital Input Thresholds

Using the ATmega328P logic-level specifications:

- Maximum guaranteed LOW: 1.338 V
- Minimum guaranteed HIGH: 2.676 V
- Internal pull-up HIGH-state margin, based on measured voltage: 1.754 V
- Internal pull-up LOW-state margin, based on measured voltage: 1.338 V

### Pull-Up Current and Power

Using the measured supply voltage and an assumed internal pull-up resistance of 30 kΩ:

| Quantity | Calculated result |
|---|---:|
| External pressed-state current | 0.448 mA |
| Assumed internal pressed-state current | 0.149 mA |
| External/internal current ratio | 3.02 |
| External resistor pressed-state power | 2.00 mW |

The external pull-up requires more switch current but better maintains input voltage under a specified leakage-current disturbance.

These are analytical comparisons, not direct current measurements.

## Software Debouncing

A nonblocking 50 ms debouncer was implemented using `millis()`.

The program tracked:

- The latest sampled raw input.
- The most recently accepted input state.
- The timestamp of the most recent detected raw transition.

An accepted state change occurred only after the raw input remained unchanged for at least 50 ms.

### Physical Bench Validation

An initial press-and-release cycle produced:

| Event | Timestamp |
|---|---:|
| RAW LOW | 138321 ms |
| DEBOUNCED LOW | 138371 ms |
| RAW HIGH | 138699 ms |
| DEBOUNCED HIGH | 138749 ms |

Both transitions were accepted after 50 ms.

Five additional press-and-release cycles produced five accepted LOW events and five accepted HIGH events, with no unexpected accepted events reported.

### Short-Press Investigation

Two manual quick-tap attempts were accepted by the debouncer because their detected LOW durations exceeded 50 ms.

A separate simulation then generated a 30 ms LOW pulse:

| Event | Simulated time |
|---|---:|
| RAW LOW | 100 ms |
| RAW HIGH | 130 ms |
| Accepted LOW | None |
| Accepted HIGH | None |

The debounce algorithm correctly rejected the simulated pulse.

Simulation timestamps are logical test timestamps, not physical elapsed-time measurements.

### Final Firmware Restoration

The physical-input firmware was restored and uploaded after the simulation.

The final physical test produced:

- RAW LOW: 38353 ms
- DEBOUNCED LOW: 38403 ms
- RAW HIGH: 38601 ms
- DEBOUNCED HIGH: 38651 ms

Both acceptance delays were 50 ms.

## Troubleshooting

### In-Circuit Resistance Discrepancy

The external resistor initially measured 8.94 kΩ while connected to the unpowered Arduino circuit.

After lifting one lead and measuring the resistor in isolation, the value returned to 9.95 kΩ.

This strongly indicated that connected circuitry influenced the in-circuit measurement. The precise alternate current path was not independently identified.

### Quick-Tap Test Limitations

Manual tapping did not reliably produce a pulse shorter than the debounce interval.

A separate logical-time simulation provided a reproducible test of short-pulse rejection.

See `troubleshooting.md` for both investigations.

## Safety and Limitations

- Low-voltage USB-powered circuit only.
- Breadboard changes performed with power disconnected.
- Resistance and continuity measured only while unpowered.
- Digital input voltages measured with the DMM in DC voltage mode.
- Existing transistor-driven LED load disconnected from its positive supply during later tests.
- No energized relay, motor, or industrial actuator.
- No claims of safety-rated machine-control performance.

Physical button tests demonstrate the observed behavior, not the absence of all mechanical contact bounce or noise.

The 30 ms simulation validates the algorithm's response to a defined logical input, not the physical button's actual bounce duration.

## Project Files

| File | Purpose |
|---|---|
| `README.md` | Experiment overview and results |
| `predictions.md` | Pre-experiment analytical predictions |
| `measurements.md` | Detailed experimental and calculated results |
| `troubleshooting.md` | Investigations and corrective actions |
| `safety.md` | Electrical and procedural safety record |
| `lab09_digital_input_monitor.ino` | Raw digital-input monitor using the external pull-up; reports detected input changes without software debouncing |
| `lab09_digital_input_monitor_ii.ino` | Physical-input monitor with nonblocking 50 ms software debouncing; reports RAW and DEBOUNCED transitions |
| `lab09_debounce_simulation.ino` | Logical-time simulation that tests rejection of a 30 ms LOW pulse |
| `photos/` | Bench photographs, if captured |
| `schematics/` | Circuit diagram, if provided |
| `demo/` | Demonstration recordings, if captured |

### Firmware Versions

Lab 9 preserves three firmware implementations to document the development process.

The original raw-input monitor records digital transitions without debouncing. The second monitor introduces a 50 ms stability interval using `millis()`. The simulation independently exercises the debounce algorithm with a defined 30 ms LOW pulse.

The final physical bench validation used the debouncing implementation represented by `lab09_digital_input_monitor_ii.ino`.

The raw monitor and physical debouncer use `INPUT` with the external 9.95 kΩ pull-up. The simulation uses a generated input sequence rather than the physical START switch.

## Engineering Conclusions

Both internal and external pull-up configurations established valid HIGH and LOW input levels for the tested START switch.

The external 9.95 kΩ pull-up produced greater pressed-state current than the assumed 30 kΩ internal pull-up, while reducing voltage drop under the same hypothetical leakage current.

The 50 ms software debouncer correctly accepted stable physical button states and rejected a simulated 30 ms LOW pulse.

The laboratory demonstrated the value of combining circuit analysis, electrical measurements, firmware testing, controlled simulation, and documented troubleshooting.

**Final result:** Electrical characterization and firmware verification passed under the tested conditions. Portfolio packaging and repository verification remain pending.