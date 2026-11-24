
# Week 3 — Lab 5: Digital Inputs and Pull Resistors
## Analytical Predictions

### 1. Purpose

This document records the theoretical predictions for two Arduino digital-input configurations:

1. External pull-down resistor with active-HIGH switching.
2. Internal pull-up resistor with active-LOW switching.

It also establishes the expected behavior of a disconnected signal wire.

The predictions are based on circuit analysis, the previously measured Arduino supply voltage, and a simplified model of the ATmega328P digital-input thresholds.

Experimental observations are documented separately in `measurements.md`.

---

## 2. Circuit Parameters

| Parameter | Symbol | Value |
|---|---|---:|
| Arduino supply voltage | VCC | 4.46 V |
| External pull-down resistor | RPD | 9.95 kΩ |
| Internal pull-up resistance | RPU | 20–50 kΩ |
| Digital input | — | D2 |
| Maximum guaranteed LOW threshold | VIL,max | 0.3 × VCC |
| Minimum guaranteed HIGH threshold | VIH,min | 0.6 × VCC |
| Assumed resistor power rating | PRATED | 0.25 W |

The internal pull-up resistance range is treated as a nominal design assumption based on the ATmega328P's specified characteristics.

The calculations assume ideal switch contacts, negligible digital-input leakage, and a stable 4.46 V supply.

---

## 3. Digital Input Threshold Predictions

### 3.1 Maximum Guaranteed LOW Voltage

The LOW threshold is:

`VIL,max = 0.3 × VCC`

Substituting:

`VIL,max = 0.3 × 4.46 V`

**Predicted maximum guaranteed LOW voltage: 1.338 V**

### 3.2 Minimum Guaranteed HIGH Voltage

The HIGH threshold is:

`VIH,min = 0.6 × VCC`

Substituting:

`VIH,min = 0.6 × 4.46 V`

**Predicted minimum guaranteed HIGH voltage: 2.676 V**

### 3.3 Input Voltage Regions

| Input voltage | Predicted classification |
|---|---|
| 0–1.338 V | Guaranteed LOW |
| Above 1.338 V and below 2.676 V | Undefined |
| 2.676–4.46 V | Guaranteed HIGH |

The undefined region does not imply that the input always produces random logic values.

It means that the digital interpretation is not guaranteed by the assumed input-level specifications.

Actual switching behavior can vary with electrical characteristics and operating conditions.

---

## 4. Configuration A — External Pull-Down

### 4.1 Circuit Description

The normally-open pushbutton connects Arduino D2 to the positive supply when pressed.

An external 9.95 kΩ resistor connects D2 to ground.

The circuit establishes:

- LOW when the pushbutton is released.
- HIGH when the pushbutton is pressed.

### 4.2 Released-State Prediction

With the pushbutton open, the supply path is interrupted.

The resistor holds D2 at ground potential.

Under the ideal model:

`VD2,released = 0 V`

**Predicted digital reading: LOW**

Negligible steady-state current flows through the pull-down resistor when the button is released.

### 4.3 Pressed-State Prediction

Closing the switch connects D2 directly to the supply.

Assuming an ideal switch:

`VD2,pressed = VCC`

**Predicted input voltage: 4.46 V**

**Predicted digital reading: HIGH**

The resistor remains connected between the input node and ground, providing a path for current.

### 4.4 Pull-Down Current

Using Ohm's Law:

`I = V/R`

Substituting:

`I = 4.46 V / 9,950 Ω`

`I = 0.00044824 A`

**Predicted current: 0.448 mA = 448 µA**

This current flows while the pushbutton is pressed.

### 4.5 Resistor Power Dissipation

Power dissipation is:

`P = V²/R`

Substituting:

`P = 4.46² / 9,950`

`P = 0.001999 W`

**Predicted power dissipation: 2.00 mW**

Assuming a 250 mW rating:

`Rating utilization = (2.00/250) × 100`

**Predicted utilization: approximately 0.80%**

This is comfortably below the assumed resistor power rating.

### 4.6 External Pull-Down Truth Table

| Pushbutton | Input voltage | Digital state | Interpretation |
|---|---:|---|---|
| Released | 0 V | LOW | Not pressed |
| Pressed | 4.46 V | HIGH | Pressed |

---

## 5. Configuration B — Internal Pull-Up

### 5.1 Circuit Description

The Arduino's internal pull-up resistor connects D2 weakly to VCC.

The normally-open pushbutton connects D2 to ground when pressed.

The Arduino enables this resistor using:

`pinMode(2, INPUT_PULLUP);`

The circuit establishes:

- HIGH when the pushbutton is released.
- LOW when the pushbutton is pressed.

### 5.2 Released-State Prediction

With the switch open, no intentional path from D2 to ground exists.

The internal pull-up resistor holds the high-impedance input near VCC.

Under the ideal model:

`VD2,released ≈ 4.46 V`

**Predicted digital reading: HIGH**

With negligible input leakage, the steady-state pull-up current is approximately zero.

### 5.3 Pressed-State Prediction

When the pushbutton closes, D2 is connected to ground.

Under the ideal switch assumption:

`VD2,pressed ≈ 0 V`

**Predicted digital reading: LOW**

The full supply voltage appears across the internal pull-up resistor.

### 5.4 Internal Pull-Up Current Range

The assumed resistance range is:

`20 kΩ ≤ RPU ≤ 50 kΩ`

Current is inversely proportional to resistance.

#### Minimum Current

The maximum resistance produces the minimum current.

`Imin = 4.46 V / 50,000 Ω`

`Imin = 0.0000892 A`

**Minimum predicted current: 89.2 µA**

#### Maximum Current

The minimum resistance produces the maximum current.

`Imax = 4.46 V / 20,000 Ω`

`Imax = 0.000223 A`

**Maximum predicted current: 223 µA**

These values represent the assumed range of current drawn through the internal pull-up when the pushbutton is pressed.

### 5.5 Internal Pull-Up Truth Table

| Pushbutton | Input voltage | Digital state | Interpretation |
|---|---:|---|---|
| Released | Approximately 4.46 V | HIGH | Not pressed |
| Pressed | Approximately 0 V | LOW | Pressed |

This configuration uses active-LOW logic.

---

## 6. Predicted Logic Noise Margins

Noise margins quantify the distance between an intended valid input voltage and the boundary of its guaranteed recognition region.

For the simplified model:

`VIL,max = 1.338 V`

`VIH,min = 2.676 V`

### 6.1 LOW-State Noise Margin

For an expected LOW voltage of 0 V:

`NML = VIL,max - VLOW`

`NML = 1.338 - 0`

**Predicted LOW margin: 1.338 V**

### 6.2 HIGH-State Noise Margin

For an expected HIGH voltage of 4.46 V:

`NMH = VHIGH - VIH,min`

`NMH = 4.46 - 2.676`

**Predicted HIGH margin: 1.784 V**

These are steady-state margins under the stated assumptions.

They do not measure actual noise amplitude, transient immunity, or switching hysteresis.

---

## 7. Predicted Open-Wire Fault Behavior

### 7.1 Fault Scenario

The Arduino uses the internal pull-up configuration.

The wire between Arduino D2 and the pushbutton becomes disconnected.

The internal pull-up remains enabled.

### 7.2 Predicted Response

The disconnected pushbutton can no longer connect D2 to ground.

The internal pull-up therefore holds D2 HIGH regardless of the button's physical state.

| Wire condition | Pushbutton | Predicted D2 state |
|---|---|---|
| Connected | Released | HIGH |
| Connected | Pressed | LOW |
| Disconnected | Released | HIGH |
| Disconnected | Pressed | HIGH |

### 7.3 Fault Ambiguity

The controller cannot distinguish a healthy released pushbutton from a broken signal wire using this single digital reading.

Both conditions produce HIGH.

This means that the Arduino program may report:

`HIGH - Button released`

even when the button is physically pressed but disconnected.

The message reflects the software's interpretation of the measured voltage, not independent verification of the switch's physical position.

---

## 8. Predicted Fault Recovery

After restoring the signal wire between D2 and the pushbutton:

- Released button should produce HIGH.
- Pressed button should produce LOW.
- Releasing the button should return the input to HIGH.

Successful recovery requires verifying the input transition rather than assuming that restoring a wire guarantees normal operation.

The laboratory will evaluate this through repeated switching trials.

---

## 9. Comparison of Predicted Configurations

| Parameter | External pull-down | Internal pull-up |
|---|---|---|
| Input mode | INPUT | INPUT_PULLUP |
| Resistor | External 9.95 kΩ | Internal 20–50 kΩ |
| Released voltage | 0 V | 4.46 V |
| Pressed voltage | 4.46 V | 0 V |
| Released logic | LOW | HIGH |
| Pressed logic | HIGH | LOW |
| Logic polarity | Active HIGH | Active LOW |
| Pressed current | 448 µA | 89.2–223 µA |
| Resting-state definition | External resistor to GND | Internal resistor to VCC |

Both circuits are predicted to provide stable logical states under normal operating conditions.

Their wiring arrangements and software interpretations differ.

---

## 10. Engineering Predictions and Limitations

The analytical model predicts:

1. An external pull-down resistor establishes a defined LOW state when the switch is released.
2. Pressing the external pull-down switch produces HIGH and draws approximately 448 µA through the resistor.
3. An internal pull-up establishes a defined HIGH state when the switch is released.
4. Pressing the internal pull-up switch produces LOW and draws approximately 89.2–223 µA through the internal resistor.
5. Both configurations produce nominal voltage levels comfortably inside the guaranteed recognition regions.
6. A disconnected signal wire in the internal pull-up configuration leaves D2 HIGH and prevents the controller from detecting button presses.
7. Reconnecting the signal wire should restore normal active-LOW switching.

### Limitations

These predictions do not account quantitatively for:

- Mechanical switch bounce.
- Contact resistance under powered operation.
- Electrical interference from motors or industrial machinery.
- Long-cable capacitance and resistance.
- Input leakage variation.
- Supply transients.
- DMM accuracy and calibration uncertainty.
- Actual internal pull-up resistance.

These factors may be relevant in more demanding industrial applications.

---

## 11. Related Documents

- [Lab Overview](README.md)
- [Experimental Measurements](measurements.md)
- [Troubleshooting](troubleshooting.md)
- [Electrical Safety](safety.md)
