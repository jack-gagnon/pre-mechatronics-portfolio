
# Week 3 — Lab 6: Digital Logic Implementation
## Analytical Predictions

### 1. Purpose

This document establishes the theoretical predictions for implementing Boolean AND and OR logic using an Arduino Uno, two normally-open pushbuttons, and a red LED.

The experiment uses:

- Two independent active-LOW digital inputs.
- Arduino internal pull-up resistors.
- Software-based Boolean operations.
- A digital output driving an LED through a series resistor.

The predictions are based on Boolean algebra, Ohm's Law, and the previously established electrical characteristics of the Arduino circuit.

Experimental measurements are documented separately in `measurements.md`.

---

## 2. Circuit Parameters

| Parameter | Symbol | Value |
|---|---|---|
| Reference Arduino supply voltage | VCC | 4.46 V |
| Input A | — | Arduino D2 |
| Input B | — | Arduino D3 |
| Output | — | Arduino D8 |
| LED series resistance | R | 328.5 Ω |
| Illustrative LED forward voltage | VF | 1.81 V |
| Internal pull-up resistance | RPU | Approximately 20–50 kΩ |
| Maximum guaranteed LOW threshold | VIL,max | 0.3 × VCC |
| Minimum guaranteed HIGH threshold | VIH,min | 0.6 × VCC |

The 4.46 V reference supply was obtained during earlier laboratory work.

The 328.5 Ω resistor value and 1.81 V diode-test voltage were established during unpowered Lab 6 verification.

The LED forward voltage is treated as an illustrative estimate because its value changes with operating current and temperature.

---

## 3. Digital Input Configuration

### 3.1 Internal Pull-Up Operation

Both pushbuttons are normally open.

Each button connects its Arduino input to ground when pressed.

The Arduino enables its internal pull-up resistors using:

```cpp
pinMode(buttonAPin, INPUT_PULLUP);
pinMode(buttonBPin, INPUT_PULLUP);
```

### 3.2 Released-State Prediction

When a pushbutton is released, its contacts remain open.

The internal pull-up resistor establishes a voltage near VCC at the input pin.

Therefore:

`VINPUT,released ≈ VCC`

**Predicted input voltage: approximately 4.46 V**

**Predicted digital reading: HIGH**

### 3.3 Pressed-State Prediction

When a pushbutton is pressed, its contacts close, connecting the input to ground.

Assuming negligible switch-contact resistance:

`VINPUT,pressed ≈ 0 V`

**Predicted digital reading: LOW**

### 3.4 Physical-to-Logical Conversion

The Arduino input is active LOW, but the Boolean variables represent physical button presses.

Define:

`A = NOT D2`

`B = NOT D3`

Here, D2 and D3 represent the Boolean readings obtained from the corresponding Arduino pins.

Therefore:

| Physical condition | Pin reading | Boolean variable |
|---|---|---|
| Button A released | HIGH | A = 0 |
| Button A pressed | LOW | A = 1 |
| Button B released | HIGH | B = 0 |
| Button B pressed | LOW | B = 1 |

This conversion allows the software to work with meaningful logical conditions rather than raw electrical polarity.

---

## 4. Digital Input Threshold Predictions

Using the simplified ATmega328P threshold model established during Week 3 theory:

`VIL,max = 0.3 × VCC`

`VIH,min = 0.6 × VCC`

With VCC = 4.46 V:

`VIL,max = 0.3 × 4.46`

**VIL,max = 1.338 V**

`VIH,min = 0.6 × 4.46`

**VIH,min = 2.676 V**

### Input Recognition Regions

| Input voltage | Expected classification |
|---|---|
| 0–1.338 V | Guaranteed LOW |
| Above 1.338 V and below 2.676 V | Undefined |
| 2.676–4.46 V | Guaranteed HIGH |

These limits represent guaranteed input-recognition regions under the assumed operating conditions, rather than exact switching thresholds.

### Predicted Noise Margins

For an ideal LOW input of 0 V:

`NML = 1.338 - 0`

**LOW noise margin: 1.338 V**

For an ideal HIGH input of 4.46 V:

`NMH = 4.46 - 2.676`

**HIGH noise margin: 1.784 V**

These values represent idealized steady-state voltage margins.

They do not characterize actual electrical noise, interference, switching hysteresis, or transient behavior.

---

## 5. Experiment A — Boolean AND Logic

### 5.1 Functional Requirement

The LED must illuminate only when both pushbuttons are pressed.

### 5.2 Boolean Expression

`YAND = A · B`

Arduino implementation:

```cpp
bool ledState = buttonA && buttonB;
```

### 5.3 Predicted Truth Table

| A | B | YAND | LED |
|---|---|---|---|
| 0 | 0 | 0 | OFF |
| 0 | 1 | 0 | OFF |
| 1 | 0 | 0 | OFF |
| 1 | 1 | 1 | ON |

### 5.4 Engineering Interpretation

The AND function requires all specified conditions to be true.

For this laboratory:

- Pressing only A must not activate the LED.
- Pressing only B must not activate the LED.
- Pressing both A and B must activate the LED.
- Releasing either button must deactivate the LED.

This is analogous to a simplified control permissive requiring two independent conditions.

The circuit is not intended to provide a safety-rated two-hand control function.

---

## 6. Experiment B — Boolean OR Logic

### 6.1 Functional Requirement

The LED must illuminate when either pushbutton or both pushbuttons are pressed.

### 6.2 Boolean Expression

`YOR = A + B`

Arduino implementation:

```cpp
bool ledState = buttonA || buttonB;
```

### 6.3 Predicted Truth Table

| A | B | YOR | LED |
|---|---|---|---|
| 0 | 0 | 0 | OFF |
| 0 | 1 | 1 | ON |
| 1 | 0 | 1 | ON |
| 1 | 1 | 1 | ON |

### 6.4 Engineering Interpretation

The OR function requires at least one condition to be true.

For this laboratory:

- Neither button pressed: LED OFF.
- Only A pressed: LED ON.
- Only B pressed: LED ON.
- Both pressed: LED ON.

OR logic is useful when multiple independent conditions may request the same output action.

For example, multiple alarm conditions can activate a shared warning indicator.

---

## 7. Combined Logic Comparison

| A | B | AND output | OR output |
|---|---|---|---|
| 0 | 0 | 0 | 0 |
| 0 | 1 | 0 | 1 |
| 1 | 0 | 0 | 1 |
| 1 | 1 | 1 | 1 |

Both operations use identical physical hardware.

The difference is entirely within the software's Boolean expression.

Consequently, we predict that the electrical output voltage will be similar whenever the LED is in the same ON or OFF state.

---

## 8. LED Output Circuit Predictions

### 8.1 Circuit Arrangement

The LED output path is:

`Arduino D8 → 328.5 Ω resistor → Red LED → GND`

The LED illuminates when D8 is driven HIGH.

It remains OFF when D8 is driven LOW.

### 8.2 LOW-State Prediction

When the Boolean result is FALSE:

`digitalWrite(ledPin, LOW);`

The output voltage should be close to ground potential.

**Predicted D8 voltage: approximately 0 V**

With no significant voltage across the LED and resistor series circuit, the LED should remain OFF.

### 8.3 HIGH-State Prediction

When the Boolean result is TRUE:

`digitalWrite(ledPin, HIGH);`

The D8 output should approach the Arduino supply voltage.

The exact loaded output voltage may be lower than VCC because the output driver has finite resistance.

**Predicted D8 voltage: near the 4.46 V reference supply**

The LED should illuminate.

---

## 9. Predicted LED Current

Using the idealized assumption that D8 reaches the 4.46 V reference supply:

`I = (VD8 - VF) / R`

Substituting:

`I = (4.46 - 1.81) / 328.5`

`I = 2.65 / 328.5`

`I ≈ 0.00807 A`

**Predicted LED current: approximately 8.07 mA**

This calculation assumes that the LED's normal operating forward voltage equals its 1.81 V diode-test reading.

That assumption provides an estimate, not an independently established operating-current value.

### 9.1 Internal Pull-Up Current

Each pressed pushbutton establishes a current path from VCC through the internal pull-up resistor to ground.

Using the assumed 20–50 kΩ resistance range:

Minimum current:

`Imin = 4.46 / 50,000`

**Imin = 89.2 µA**

Maximum current:

`Imax = 4.46 / 20,000`

**Imax = 223 µA**

Each pressed pushbutton is expected to draw approximately 89.2–223 µA through its internal pull-up.

With both buttons pressed, the combined pull-up current is estimated at approximately 178.4–446 µA, assuming the same supply voltage and independent pull-up resistances.

---

## 10. Predicted Resistor Power Dissipation

Using the idealized LED-current estimate:

`I ≈ 0.00807 A`

Resistor power:

`P = I²R`

Substituting:

`P ≈ (0.00807)² × 328.5`

**Predicted resistor power: approximately 21.4 mW**

Assuming a nominal resistor rating of 0.25 W:

`Utilization = (0.0214 / 0.25) × 100`

**Predicted utilization: approximately 8.6%**

The predicted power dissipation is substantially below the assumed rating.

The resistor's actual manufacturer-specified power rating was not independently verified during this laboratory.

---

## 11. Measurement Predictions

### 11.1 AND Logic

| A | B | Predicted D8 voltage | LED |
|---|---|---|---|
| 0 | 0 | Approximately 0 V | OFF |
| 0 | 1 | Approximately 0 V | OFF |
| 1 | 0 | Approximately 0 V | OFF |
| 1 | 1 | Near VCC | ON |

### 11.2 OR Logic

| A | B | Predicted D8 voltage | LED |
|---|---|---|---|
| 0 | 0 | Approximately 0 V | OFF |
| 0 | 1 | Near VCC | ON |
| 1 | 0 | Near VCC | ON |
| 1 | 1 | Near VCC | ON |

The output voltage is expected to depend primarily on the LED circuit and output-driver characteristics, not on which Boolean expression caused the output to become HIGH.

---

## 12. Predicted Failure and Diagnostic Considerations

### 12.1 Disconnected Signal Wire

For an Arduino input configured as `INPUT_PULLUP`, a disconnected signal wire is expected to leave the pin HIGH.

After software normalization:

`buttonPressed = (digitalRead(pin) == LOW)`

a HIGH input is interpreted as FALSE.

Therefore, a disconnected button may appear permanently released.

### 12.2 Effect on AND Logic

If one input becomes disconnected:

- Its normalized Boolean value remains 0.
- The AND output cannot become 1.
- The LED is expected to remain OFF.

This prevents activation in the tested logic arrangement but does not independently establish that the system detects the fault.

### 12.3 Effect on OR Logic

If one input becomes disconnected:

- Its normalized Boolean value remains 0.
- The other functioning input may still activate the LED.
- The controller cannot necessarily distinguish the disconnected input from an intentionally released pushbutton.

### 12.4 Limitations

These predictions apply to a basic Arduino digital-input experiment.

They do not establish industrial functional-safety performance.

A complete safety-related control function requires appropriate risk assessment, architecture, monitoring, diagnostics, and suitable safety-rated hardware.

---

## 13. Predicted Experimental Outcomes

The following outcomes are expected:

1. Each pushbutton independently transitions from HIGH to LOW when pressed.
2. The AND sketch illuminates the LED only when both buttons are pressed.
3. The OR sketch illuminates the LED when at least one button is pressed.
4. All four truth-table combinations agree with the corresponding Boolean expression.
5. D8 produces approximately 0 V when the LED is OFF.
6. D8 produces a voltage near VCC when the LED is ON.
7. The loaded D8 HIGH voltage is similar for both Boolean functions.
8. The LED series resistor limits current to a low-milliampere range under the stated assumptions.
9. The same physical circuit can implement different control behavior solely through changes to the program.

---

## 14. Analytical Limitations

The calculations and predictions assume:

- Normally-open pushbuttons with negligible closed-contact resistance.
- Stable Arduino supply voltage.
- Internal pull-up resistance within the assumed range.
- Negligible digital-input leakage.
- A correctly oriented LED.
- A series resistor of 328.5 Ω.
- An LED forward-voltage estimate of 1.81 V.
- Ideal Boolean evaluation after input-state normalization.

The model does not quantify:

- Mechanical contact bounce.
- Contact oxidation or intermittent connections.
- Noise induced by nearby equipment.
- Supply transients.
- Arduino output-driver voltage-current characteristics.
- DMM measurement uncertainty.
- Actual LED operating forward voltage.
- Real-time response latency.

These limitations should be considered when comparing analytical predictions with the experimental measurements.

---

## 15. Related Documents

- [Lab Overview](README.md)
- [Experimental Measurements](measurements.md)
- [Troubleshooting](troubleshooting.md)
- [Electrical Safety](safety.md)
