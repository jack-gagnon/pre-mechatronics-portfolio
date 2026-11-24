
# Week 3 — Lab 5: Digital Inputs and Pull Resistors

## Overview

This laboratory investigates how digital input circuits translate physical pushbutton operation into logical signals interpreted by an Arduino Uno.

Two configurations were constructed and tested:

1. An external 9.95 kΩ pull-down resistor with an active-HIGH pushbutton.
2. The Arduino's internal pull-up resistor with an active-LOW pushbutton.

A controlled open-wire fault was also introduced to investigate the limitations of interpreting digital voltage levels as evidence of physical equipment state.

The experiment demonstrates that a digital input can produce a valid HIGH or LOW reading without necessarily confirming that the connected sensor or wiring is functioning correctly.

## Learning Objectives

- Construct a reliable digital input using an external pull-down resistor.
- Configure the Arduino's internal pull-up resistor using `INPUT_PULLUP`.
- Measure actual HIGH and LOW voltages.
- Compare measured voltages with digital input threshold requirements.
- Understand the relationship between physical switch state and software logic.
- Investigate the behavior of a disconnected digital input signal wire.
- Verify normal operation following fault correction.
- Document experimental observations and engineering conclusions.

## Equipment and Components

| Component | Specification |
|---|---|
| Microcontroller | ELEGOO Arduino Uno |
| Breadboard | Solderless breadboard |
| Pushbutton | Four-terminal, normally open |
| External pull-down resistor | 9.95 kΩ, measured |
| Digital input | Arduino D2 |
| Power supply | Arduino USB |
| Measured operating voltage | Approximately 4.46 V |
| Digital multimeter | AM-510 or DMM-8301S |
| Software | Arduino IDE and Serial Monitor |
| Serial communication | 9600 baud |

No motors, relays, or other actuators were connected during the laboratory.

---

## Circuit A — External Pull-Down

### Circuit Description

The normally-open pushbutton connects Arduino 5V to digital input D2 when pressed.

A 9.95 kΩ resistor connects D2 to ground, establishing a defined LOW voltage when the pushbutton is released.

The circuit therefore uses active-HIGH logic.

### Electrical Connections

| Connection | Breadboard location |
|---|---|
| Pushbutton terminals | E20, F20, E22, F22 |
| External pull-down resistor | H22–H26 |
| Arduino 5V | D20 |
| Arduino D2 | J22 |
| Arduino GND | J26 |
| Cross-trench jumper | D22–G22 |

The pushbutton and cross-trench jumper were verified through unpowered continuity measurements.

### Expected Behavior

| Pushbutton | D2 voltage | Digital reading |
|---|---:|---|
| Released | Approximately 0 V | LOW |
| Pressed | Approximately 4.46 V | HIGH |

When the pushbutton is pressed, the current through the pull-down resistor is approximately:

`I = V/R`

`I = 4.46 V / 9,950 Ω`

**Predicted current: 0.448 mA**

The corresponding power dissipation is:

`P = V²/R`

**Predicted power: approximately 2.00 mW**

This is approximately 0.80% of an assumed 0.25 W resistor rating.

### Unpowered Verification

Before connecting Arduino USB, the Arduino's 5V, D2, and GND jumper ends were electrically isolated for resistance measurements.

| Measurement | Recorded result |
|---|---|
| C20–I22, button released | OL |
| C20–I22, button pressed | 0.0 Ω |
| I22–I26, button released | 9.95 kΩ |

These results verified the pushbutton switching action and the intended pull-down path.

### Arduino Program

The sketch `digital_input_monitor.ino` configured D2 as an ordinary digital input:

```cpp
pinMode(buttonPin, INPUT);
```

The program sampled the input using `digitalRead()` and reported its interpretation through the Serial Monitor at 9600 baud.

Expected messages:

```text
LOW - Button released
HIGH - Button pressed
```

### Experimental Results

The Arduino successfully compiled and uploaded the sketch.

The Serial Monitor reported:

- Released: `LOW - Button released`
- Pressed: `HIGH - Button pressed`
- Released again: `LOW - Button released`

All three repeated switching trials were consistent.

DMM measurements across the input and ground nodes were:

| Pushbutton | Measured D2 voltage | Digital reading |
|---|---:|---|
| Released | 0.00 V | LOW |
| Pressed | 4.46 V | HIGH |
| Released again | 0.00 V | LOW |

The measured values agreed with the predicted ideal logic levels to the displayed measurement precision.

---

## Circuit B — Internal Pull-Up

### Circuit Description

The external 9.95 kΩ resistor was removed.

The Arduino's internal pull-up resistor was enabled, and the pushbutton was connected between D2 and ground.

In this configuration:

- The released pushbutton allows the internal resistor to pull D2 HIGH.
- Pressing the pushbutton connects D2 to ground, producing LOW.

This is an active-LOW input circuit.

### Electrical Connections

| Connection | Breadboard location |
|---|---|
| Pushbutton terminals | E20, F20, E22, F22 |
| Arduino D2 | J22 |
| Arduino GND | J26 |
| Ground jumper | D20–I26 |
| External pull-down resistor | Removed |
| Previous cross-trench jumper | Removed |
| Previous Arduino 5V jumper | Removed |

The internal pull-up resistor is enabled through software rather than installed as a separate breadboard component.

### Unpowered Verification

The Arduino D2 and GND jumper ends were disconnected from the Arduino during continuity testing.

| Measurement | Recorded result |
|---|---|
| I22–H26, button released | OL |
| I22–H26, button pressed | 0.3 Ω with continuity beep |

This confirmed that the pushbutton connects the digital input to ground only when pressed.

### Arduino Program

The sketch `internal_pullup_monitor.ino` enabled the internal resistor:

```cpp
pinMode(buttonPin, INPUT_PULLUP);
```

Because the switch is active LOW, the program interprets a LOW reading as a button press.

Expected messages:

```text
HIGH - Button released
LOW - Button pressed
```

### Experimental Results

The sketch compiled and uploaded successfully.

The Serial Monitor reported the expected released and pressed states.

All three repeated switching trials were consistent.

DMM measurements were:

| Pushbutton | Measured D2 voltage | Digital reading |
|---|---:|---|
| Released | 4.43 V | HIGH |
| Pressed | 0.00 V | LOW |
| Released again | 4.43 V | HIGH |

The measured HIGH voltage was approximately 30 mV below the previously measured 4.46 V supply voltage.

Possible explanations include supply variation, input leakage, and DMM loading.

The exact cause of this difference was not independently determined.

---

## Logic Threshold Analysis

For the conventional ATmega328P digital input model used in the course, the following guaranteed input-level limits were assumed:

`VIL,max = 0.3 × VCC`

`VIH,min = 0.6 × VCC`

Using the measured supply voltage of 4.46 V:

**Maximum guaranteed LOW voltage: 1.338 V**

**Minimum guaranteed HIGH voltage: 2.676 V**

These values represent simplified guaranteed recognition limits under applicable operating conditions, not the exact input switching threshold.

### External Pull-Down Noise Margins

Measured LOW voltage: 0.00 V

Measured HIGH voltage: 4.46 V

`NML = VIL,max - VOL`

**LOW noise margin: 1.338 V**

`NMH = VOH - VIH,min`

**HIGH noise margin: 1.784 V**

### Internal Pull-Up Noise Margins

Measured LOW voltage: 0.00 V

Measured HIGH voltage: 4.43 V

**LOW noise margin: 1.338 V**

**HIGH noise margin: 1.754 V**

Both configurations produced measured steady-state voltages comfortably within the guaranteed recognition regions used in this analysis.

These calculations do not characterize brief electrical noise transients or dynamic switching behavior.

---

## Controlled Open-Wire Fault Investigation

### Objective

Determine how the internal pull-up circuit responds when the signal wire between Arduino D2 and the remote pushbutton is disconnected.

### Fault Configuration

With Arduino USB disconnected:

1. The D2 jumper was removed from breadboard hole J22.
2. Its Arduino D2 end remained connected.
3. The loose jumper end was kept isolated.
4. The pushbutton and ground wiring remained unchanged.
5. The internal pull-up monitoring sketch remained installed.

The Arduino was subsequently powered, and the pushbutton was tested in both physical states.

### Predicted Behavior

The internal pull-up resistor continues holding D2 HIGH even though the external pushbutton is disconnected.

Therefore, the Arduino cannot detect button presses through the disconnected wire.

### Experimental Results

| Physical condition | Serial Monitor output |
|---|---|
| Wire disconnected, button released | `HIGH - Button released` |
| Wire disconnected, button pressed | `HIGH - Button released` |
| Wire disconnected, button released again | `HIGH - Button released` |

The result was consistent across three trials.

No unexpected behavior was reported.

### Engineering Interpretation

The Arduino's HIGH reading indicates that the digital input voltage is recognized as HIGH.

It does not independently establish that the physical pushbutton is actually released.

A healthy released switch and a disconnected signal wire can produce the same logical reading.

This is an example of **fault ambiguity**.

A controller that assumes every HIGH reading represents a healthy released switch may respond incorrectly when the wiring fails.

Possible improvements include:

- Monitored normally-closed contact arrangements.
- Redundant signal channels.
- Dedicated wiring-fault supervision.
- Plausibility and timeout checks.
- Appropriate safety-rated control hardware where hazardous motion is involved.

A simple Arduino input alone must not be treated as a safety-rated interlock.

---

## Fault Recovery Verification

After the open-wire experiment:

1. Arduino USB was disconnected.
2. The D2 jumper was restored to J22.
3. The internal pull-up circuit was left otherwise unchanged.
4. Arduino USB was reconnected.
5. The pushbutton was tested through three complete cycles.

### Recovery Results

| Condition | Observed output |
|---|---|
| Released | `HIGH - Button released` |
| Pressed | `LOW - Button pressed` |
| Released again | `HIGH - Button released` |

All three trials were consistent.

The Arduino USB cable was disconnected after testing.

**Functional recovery was successfully verified.**

---

## Comparative Results

| Parameter | External pull-down | Internal pull-up |
|---|---|---|
| Resistor | External 9.95 kΩ | Internal resistor |
| Arduino pin mode | `INPUT` | `INPUT_PULLUP` |
| Switch connects D2 to | 5V | GND |
| Released voltage | 0.00 V | 4.43 V |
| Pressed voltage | 4.46 V | 0.00 V |
| Released logic | LOW | HIGH |
| Pressed logic | HIGH | LOW |
| Logic polarity | Active HIGH | Active LOW |
| Three-trial switching test | Passed | Passed |

The experiment verified that both configurations can provide reliable digital input states under the tested conditions.

The physical interpretation of HIGH and LOW depends on the wiring arrangement and corresponding software logic.

---

## Troubleshooting and Measurement Limitations

The laboratory did not produce any unexpected powered-circuit failures.

Several practical considerations were addressed:

1. **Breadboard access:** Where a particular breadboard hole was occupied, an electrically equivalent hole in the same connected terminal strip was used for measurement.

2. **Arduino isolation:** The Arduino was electrically isolated during unpowered resistance measurements to avoid interference from connected electronics.

3. **Pushbutton orientation:** Continuity was verified after the wiring was reconfigured to ensure the correct switch terminals were being used.

4. **Supply variation:** The measured internal pull-up HIGH voltage was approximately 30 mV below the previously measured supply voltage. This difference was recorded without assigning an unverified cause.

5. **Open-wire behavior:** The experiment demonstrated that a valid digital input state does not necessarily indicate a healthy remote sensor connection.

The experiment did not directly measure mechanical switch bounce or characterize rapidly changing electrical signals. Those topics are reserved for subsequent work.

---

## Electrical Safety

- Arduino USB was disconnected before installing or removing jumpers.
- Resistance and continuity measurements were made on unpowered circuitry.
- The Arduino was isolated from the passive network for resistance checks.
- No external resistor was connected directly across the supply without appropriate current limiting.
- The external pull-down resistor was checked for acceptable power dissipation.
- The loose signal wire was isolated during the fault test.
- No motors, relays, or hazardous moving equipment were connected.
- Normal operation was verified after restoring the signal wire.
- Arduino USB was disconnected at the end of the experiment.

See [safety.md](safety.md) for the full safety record.

---

## Engineering Conclusions

This laboratory established four important principles.

### 1. Pull Resistors Establish Defined Input States

The external pull-down and internal pull-up configurations both prevented the digital input from floating during normal operation.

### 2. Logic Polarity Depends on Circuit Architecture

An active-HIGH circuit interprets a HIGH reading as a switch activation.

An active-LOW circuit interprets a LOW reading as a switch activation.

The physical wiring and software must be designed together.

### 3. Digital Voltage Recognition Is Not Physical-State Verification

The Arduino successfully recognized HIGH and LOW voltages, but the open-wire experiment demonstrated that a valid logic state can coexist with a disconnected sensor.

### 4. Fault Recovery Requires Functional Verification

After correcting the simulated wiring fault, the input was tested again through multiple switching cycles.

Restoring a connection was not considered sufficient until normal software behavior was confirmed.

**The principal engineering finding is that reliable digital-input design requires defined voltage levels, correct logic interpretation, and consideration of wiring and sensor failures.**

---


## Project Files

### Arduino Sketches

- [External Pull-Down Monitor](digital_input_monitor.ino)
- [Internal Pull-Up Monitor](internal_pullup_monitor.ino)

### Documentation

- [Analytical Predictions](predictions.md)
- [Experimental Measurements](measurements.md)
- [Troubleshooting](troubleshooting.md)
- [Electrical Safety](safety.md)

### Circuit Schematics

- [Circuit A — External Pull-Down](schematics/external-pulldown.png)
- [Circuit B — Internal Pull-Up](schematics/internal-pullup.png)

### Bench Photographs

- [External Pull-Down Circuit](photos/external-pulldown.jpeg)
- [Internal Pull-Up Circuit](photos/internal-pullup.jpeg)

### Demonstration Videos

- [External Pull-Down — Active-HIGH Switching](demo/external-pulldown-demo.mp4)
- [Internal Pull-Up — Active-LOW Switching](demo/internal-pullup-demo.mp4)

### Experimental Evidence Summary

| Experiment | Photograph | Schematic | Video | Result |
|---|---|---|---|---|
| External pull-down | Included | Included | Included | Passed |
| Internal pull-up | Included | Included | Included | Passed |
| Open-wire fault | Not recorded | Circuit B | Not recorded | Fault behavior verified |
| Fault recovery | Not recorded | Circuit B | Not recorded | Normal operation restored |

The photographs and demonstrations of the two normal circuit configurations were captured during a subsequent reconstruction and verification session.

The open-wire fault and recovery results were recorded during the original experimental session.

No photographic or video evidence of the fault itself was captured.


### Evidence

Circuit photographs, schematics, and demonstration recordings will be stored in the following directories:

- `schematics/`
- `photos/`
- `demo/`

Links to individual evidence files will be added once the final filenames are established.

---

## Future Work

The next laboratory will expand these ideas into Boolean logic, input transitions, and switch-debouncing techniques.

Potential extensions include:

- Measuring mechanical switch bounce with suitable instrumentation.
- Implementing software debouncing using elapsed time.
- Comparing polling and interrupt-based input handling.
- Testing multiple digital inputs using Boolean logic.
- Evaluating wiring-fault supervision and signal plausibility.
- Designing a fault-aware control input for the Week 3 integrated capstone.
