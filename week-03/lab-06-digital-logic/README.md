
# Week 3 — Lab 6: Digital Logic Implementation

## Overview

This laboratory investigates the implementation of Boolean AND and OR logic using an ELEGOO Arduino Uno, two normally-open pushbuttons, and a red LED.

Both pushbuttons were configured as active-LOW digital inputs using the Arduino's internal pull-up resistors.

The Arduino converted these physical input states into Boolean variables and controlled the LED using two different software expressions:

- AND: `Y = A && B`
- OR: `Y = A || B`

The physical circuit remained unchanged between experiments.

Each logic function was verified against its complete four-row truth table. Electrical measurements were performed to confirm the LED output voltage in its HIGH and LOW states.

Both implementations passed all tested truth-table combinations and three repeated trials.

---

## Learning Objectives

1. Construct two independent digital-input circuits.
2. Configure Arduino inputs using `INPUT_PULLUP`.
3. Interpret active-LOW electrical signals as Boolean variables.
4. Implement AND and OR logic in Arduino C++.
5. Compare predicted and observed truth tables.
6. Measure digital output voltages using a DMM.
7. Verify the relationship between software decisions and physical output behavior.
8. Document experimental results using engineering laboratory practices.

---

## Equipment

| Component | Specification |
|---|---|
| Microcontroller | ELEGOO Arduino Uno |
| Breadboard | Solderless breadboard |
| Pushbuttons | Two normally-open, four-terminal switches |
| LED | Red |
| Current-limiting resistor | 328.5 Ω, measured |
| Digital inputs | Arduino D2 and D3 |
| Digital output | Arduino D8 |
| Power | Arduino USB |
| Digital multimeter | Handheld DMM |
| Programming environment | Arduino IDE |
| Serial communication | 9600 baud |

The previously measured Arduino supply voltage was approximately 4.46 V.

This value was used as a reference for analytical predictions, but the supply was not independently measured during every Lab 6 test.

---

## Circuit Design

### Input A

Pushbutton A was installed at:

- E20
- F20
- E22
- F22

Arduino D2 was connected to J22.

The switch's opposite terminal was connected to ground using the D20–I26 jumper.

### Input B

Pushbutton B was installed at:

- E30
- F30
- E32
- F32

Arduino D3 was connected to J32.

The switch's opposite terminal was connected to the common ground network using the D30–C20 jumper.

### Shared Ground

The input ground network included:

- Arduino GND to J26
- D20 to I26
- D30 to C20

An additional Arduino GND connection was used for the LED output circuit.

### LED Output

The red LED was installed with:

- Anode at H42
- Cathode at H44

The measured 328.5 Ω current-limiting resistor was installed between H40 and J42.

Connections:

- Arduino D8 to J40
- Arduino GND to J44

The LED and resistor formed a series circuit controlled by Arduino D8.

### Circuit Schematic

![Lab 6 Digital Logic Circuit](schematics/digital-logic-circuit.png)

The same electrical schematic applies to the AND and OR experiments.

---

## Input Logic and Polarity

Both pushbuttons were configured using:

```cpp
pinMode(buttonAPin, INPUT_PULLUP);
pinMode(buttonBPin, INPUT_PULLUP);
```

With the internal pull-ups enabled:

| Physical switch state | Input voltage | Digital reading |
|---|---|---|
| Released | Near VCC | HIGH |
| Pressed | Near 0 V | LOW |

The software converted these readings into logical pressed-state variables:

```cpp
bool buttonA = (digitalRead(buttonAPin) == LOW);
bool buttonB = (digitalRead(buttonBPin) == LOW);
```

Therefore:

- `A = 1` means Pushbutton A is pressed.
- `B = 1` means Pushbutton B is pressed.

This normalization separates physical electrical polarity from the intended Boolean meaning.

---

## Unpowered Circuit Verification

### Pushbutton A

Continuity measurements between C20 and H22:

| State | Measured result |
|---|---|
| Released | OL |
| Pressed | 0.2 Ω |

### Pushbutton B

Continuity measurements between C30 and H32:

| State | Measured result |
|---|---|
| Released | OL |
| Pressed | 0.0 Ω |

### Dual-Input Verification

After connecting the input network, the Arduino was isolated for resistance testing.

| Measurement | Measured result |
|---|---|
| D2 input to GND, A released | OL |
| D2 input to GND, A pressed | 0.3 Ω |
| D3 input to GND, B released | OL |
| D3 input to GND, B pressed | 0.2 Ω |

These measurements confirmed the intended individual switching paths.

### LED Circuit Verification

| Measurement | Result |
|---|---|
| Series resistor | 328.5 Ω |
| LED forward diode-test voltage | 1.81 V |
| LED reverse diode test | OL |
| Output-to-ground resistance test | OL |

No direct short was detected during the unpowered LED circuit inspection.

---

## Experiment A — Boolean AND Logic

### Objective

Illuminate the LED only when both pushbuttons are pressed.

### Boolean Expression

`Y = A · B`

Arduino implementation:

```cpp
bool ledState = buttonA && buttonB;
```

### Predicted and Observed Truth Table

| A | B | Expected Y | Observed Y | LED |
|---|---|---|---|---|
| 0 | 0 | 0 | 0 | OFF |
| 0 | 1 | 0 | 0 | OFF |
| 1 | 0 | 0 | 0 | OFF |
| 1 | 1 | 1 | 1 | ON |

All four combinations matched the predictions.

The switching sequence was repeated three times with consistent behavior.

### Serial Monitor Verification

Representative output:

```text
A=0 B=0 AND=0
A=0 B=1 AND=0
A=1 B=0 AND=0
A=1 B=1 AND=1
```

Serial Monitor baud rate: **9600**

### Output Voltage Measurements

The DMM measured Arduino D8 relative to ground.

| Input condition | Measured voltage | LED |
|---|---:|---|
| Both released | 0.0000 V | OFF |
| Both pressed | 4.2400 V | ON |
| Both released again | 0.0028 V | OFF |

The output voltage changed between the expected LOW and HIGH states.

### Result

**AND logic successfully implemented and verified.**

---

## Experiment B — Boolean OR Logic

### Objective

Illuminate the LED whenever either pushbutton, or both pushbuttons, are pressed.

### Boolean Expression

`Y = A + B`

Arduino implementation:

```cpp
bool ledState = buttonA || buttonB;
```

### Predicted and Observed Truth Table

| A | B | Expected Y | Observed Y | LED |
|---|---|---|---|---|
| 0 | 0 | 0 | 0 | OFF |
| 0 | 1 | 1 | 1 | ON |
| 1 | 0 | 1 | 1 | ON |
| 1 | 1 | 1 | 1 | ON |

All four combinations matched the predictions.

The switching sequence was repeated three times with consistent behavior.

### Serial Monitor Verification

Representative output:

```text
A=0 B=0 OR=0
A=0 B=1 OR=1
A=1 B=0 OR=1
A=1 B=1 OR=1
```

Serial Monitor baud rate: **9600**

### Output Voltage Measurements

| Input condition | Measured D8 voltage | LED |
|---|---:|---|
| Both released, initial | 0.0028 V | OFF |
| Only A pressed | 4.24 V | ON |
| Only B pressed | 4.24 V | ON |
| Both pressed | 4.24 V | ON |
| Both released, final | 0.0028 V | OFF |

The measured voltage was consistent across all three active OR conditions.

### Result

**OR logic successfully implemented and verified.**

---

## Experimental Comparison

| Parameter | AND | OR |
|---|---|---|
| Boolean expression | `A && B` | `A \|\| B` |
| LED ON when A only | No | Yes |
| LED ON when B only | No | Yes |
| LED ON when both | Yes | Yes |
| LED OFF when neither | Yes | Yes |
| Truth-table verification | 4/4 | 4/4 |
| Repeated trials | 3 successful | 3 successful |
| Measured D8 HIGH | 4.24 V | 4.24 V |
| Final measured D8 LOW | 0.0028 V | 0.0028 V |
| Hardware modification required | No | No |

The experiment demonstrates that different Boolean functions can be implemented using identical physical input/output hardware.

Only the software logic changed.

---

## LED Current and Power Estimates

The measured series resistor was:

`R = 328.5 Ω`

The LED forward voltage measured using the DMM diode-test mode was:

`VF = 1.81 V`

The loaded Arduino D8 HIGH voltage was:

`VOH = 4.24 V`

An approximate LED current can be calculated:

`I ≈ (VOH - VF) / R`

`I ≈ (4.24 - 1.81) / 328.5`

**Estimated LED current: approximately 7.40 mA**

Estimated resistor power:

`P ≈ I²R`

**Estimated resistor power: approximately 18.0 mW**

These are estimates, not direct current or resistor-power measurements.

The LED's forward voltage during normal powered operation may differ from the diode-test reading.

Assuming a 0.25 W resistor rating, the estimated resistor dissipation is well below its nominal limit.

---

## Troubleshooting Observations

### Unintended Ground Connection

During construction, an additional jumper was initially installed between H26 and H32.

This would have connected Arduino D3 directly to ground, bypassing Pushbutton B.

The jumper was identified and removed before powering the circuit.

The corrected circuit passed its unpowered continuity tests.

### Input Independence

Each pushbutton was tested individually before power was applied.

The measurements confirmed that each input connected to ground only when its corresponding button was pressed.

### LED Polarity

The LED's forward and reverse conduction behavior was verified using the DMM's diode-test mode.

The LED's forward diode-test voltage was 1.81 V.

### Software Logic

The AND and OR sketches were compiled and uploaded separately.

No unexpected runtime behavior was observed.

---

## Safety Procedures

The following safety practices were followed:

1. Arduino USB was disconnected before constructing or modifying wiring.
2. The input circuits were tested using unpowered continuity measurements.
3. The Arduino was isolated during resistance testing.
4. The LED polarity was checked before applying power.
5. A 328.5 Ω series resistor was installed to limit LED current.
6. The unintended D3-to-ground jumper was removed before power-up.
7. Digital input and output operation was verified before further testing.
8. No motors, relays, or hazardous actuators were connected.
9. Arduino USB was disconnected after the final demonstrations.

The circuit is an educational logic demonstration, not a safety-rated industrial controller.

See [safety.md](safety.md) for the full safety record.

---

## Measurement Limitations

- The Arduino supply voltage was not independently monitored during every test.
- D8 output current was estimated rather than directly measured.
- LED forward voltage was measured in diode-test mode, not during normal powered operation.
- The 250 ms sampling delay does not characterize or eliminate mechanical switch bounce.
- Logic testing confirmed steady-state behavior under the tested conditions.
- Electrical interference, long-cable effects, and industrial fault conditions were not characterized.

---

## Project Files

### Arduino Programs

- [AND Logic Monitor](and_logic_monitor.ino)
- [OR Logic Monitor](or_logic_monitor.ino)

### Laboratory Documentation

- [Predictions](predictions.md)
- [Measurements](measurements.md)
- [Troubleshooting](troubleshooting.md)
- [Safety](safety.md)

### Circuit Schematic

- [Digital Logic Circuit](schematics/digital-logic-circuit.png)

### Photographs

- [Completed Circuit](photos/and-or-circuit.jpeg)

### Demonstration Videos

- [AND Logic Demonstration](demo/and-logic-demo.mp4)
- [OR Logic Demonstration](demo/or-logic-demo.mp4)

The demonstration videos document all four input combinations for each Boolean function.

---

## Engineering Conclusions

### 1. Boolean Logic Can Be Implemented Using Digital Inputs

Two active-LOW pushbuttons were interpreted as normalized Boolean variables.

The Arduino successfully implemented AND and OR operations.

### 2. Identical Hardware Can Implement Different Control Requirements

The physical circuit remained unchanged between experiments.

Changing the Boolean operator in software altered the conditions required to activate the LED.

### 3. Truth Tables Provide a Reliable Verification Method

All four possible input combinations were tested for each logic function.

Every tested combination matched the expected output.

### 4. Electrical Measurements Complement Software Observations

The Serial Monitor verified the computed logical states, while DMM measurements confirmed the physical output voltage.

Both types of evidence supported the experimental conclusions.

### 5. Pre-Power Verification Prevents Wiring Errors

The unintended jumper connecting D3 to ground was discovered and removed before the circuit was powered.

This demonstrated the value of systematic circuit inspection and continuity testing.

**The principal engineering result is that Boolean control logic can be translated into physical input/output behavior and validated through both truth-table testing and electrical measurements.**

---

## Future Work

The Week 3 integrated capstone will extend the laboratory into a simplified machine-control scenario involving:

- Multiple run-permissive conditions.
- Start and stop requests.
- Fault inhibition.
- Boolean control decisions.
- Physical LED output verification.
- Wiring-fault analysis.

The capstone will distinguish logical control functionality from actual functional-safety requirements.
