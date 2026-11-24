
# Week 3 — Lab 5: Digital Inputs and Pull Resistors
## Experimental Measurements

### 1. Purpose

This document records the electrical measurements, software observations, continuity tests, and fault-simulation results collected during Week 3, Lab 5.

The laboratory investigated two Arduino digital-input configurations:

1. External 9.95 kΩ pull-down resistor (active HIGH).
2. Internal pull-up resistor (active LOW).

A controlled disconnected-wire fault was also introduced to investigate whether a valid digital reading necessarily indicates a healthy sensor connection.

All measurements and observations in this document were reported during the laboratory.

---

## 2. Equipment and Configuration

| Component | Specification |
|---|---|
| Microcontroller | ELEGOO Arduino Uno |
| Breadboard | Solderless |
| Pushbutton | Four-terminal, normally open |
| External resistor | 9.95 kΩ, measured |
| Digital input | Arduino D2 |
| Power source | Arduino USB |
| Reference supply voltage | 4.46 V |
| Measurement instrument | Handheld digital multimeter |
| Serial Monitor baud rate | 9600 |

The reference supply voltage was measured during previous experiments and used for analytical comparisons.

The supply was not independently measured during every test in this laboratory.

---

## 3. Initial Hardware Inspection

The previous RC experiment was dismantled before constructing the digital-input circuit.

### 3.1 Safety Inspection

| Verification | Recorded result |
|---|---|
| Arduino USB disconnected | Yes |
| Pushbutton released | Yes |
| Capacitor voltage | 0.0 mV |
| Arduino supply jumpers disconnected | Yes |
| Unexpected damage or overheating | None |
| Previous RC components removed | Yes |
| Previous jumpers removed | Yes |
| Breadboard cleared | Yes |

### 3.2 Pull-Down Resistor Measurement

The resistor was measured outside the circuit.

**Measured resistance: 9.95 kΩ**

This value was used for the external pull-down configuration.

---

## 4. Configuration A — External Pull-Down

### 4.1 Circuit Connections

| Component / Connection | Breadboard location |
|---|---|
| Pushbutton | E20, F20, E22, F22 |
| Pull-down resistor | H22–H26 |
| Arduino 5V | D20 |
| Arduino D2 | J22 |
| Arduino GND | J26 |
| Cross-trench jumper | D22–G22 |

The Arduino USB cable remained disconnected during construction and unpowered electrical verification.

### 4.2 Pushbutton Continuity Measurements

The Arduino's 5V, D2, and GND jumper ends were temporarily disconnected from the Arduino during resistance testing.

| Test | Expected | Measured | Result |
|---|---|---|---|
| C20–I22, switch released | Open circuit | OL | Pass |
| C20–I22, switch pressed | Approximately 0 Ω | 0.0 Ω | Pass |

The measurements confirmed that the pushbutton closed and opened the intended electrical connection.

### 4.3 Pull-Down Resistance Measurement

With the pushbutton released:

| Measurement | Expected | Measured | Result |
|---|---:|---:|---|
| I22–I26 | Approximately 9.95 kΩ | 9.95 kΩ | Pass |

The measured resistance confirmed a defined path from the digital-input node to ground.

### 4.4 Arduino Sketch Verification

Program:

`digital_input_monitor.ino`

The sketch used:

`pinMode(buttonPin, INPUT);`

and read the input using:

`digitalRead(buttonPin)`

The program compiled and uploaded successfully.

Serial Monitor baud rate:

**9600**

### 4.5 Serial Monitor Results

| Pushbutton state | Recorded output |
|---|---|
| Released | `LOW - Button released` |
| Pressed | `HIGH - Button pressed` |
| Released again | `LOW - Button released` |

The switching sequence was repeated three times.

**Consistency: 3 of 3 trials**

No unexpected behavior was reported.

### 4.6 DMM Voltage Measurements

Measurement locations:

- Positive probe: I22.
- Negative probe: I26.
- DMM mode: DC voltage.

| Pushbutton state | Predicted voltage | Measured voltage | Digital reading |
|---|---:|---:|---|
| Released | Approximately 0 V | 0.00 V | LOW |
| Pressed | Approximately 4.46 V | 4.46 V | HIGH |
| Released again | Approximately 0 V | 0.00 V | LOW |

These measurements agreed with the intended logic states to the displayed precision.

### 4.7 Engineering Interpretation

When the switch was released, the external pull-down resistor established a LOW input voltage.

When pressed, the switch connected D2 to the positive supply, producing HIGH.

The measured voltage and software interpretations were consistent.

The experiment demonstrated stable input recognition across three deliberate switching cycles.

It did not independently characterize contact bounce occurring on shorter timescales.

---

## 5. Configuration B — Internal Pull-Up

### 5.1 Circuit Reconfiguration

The Arduino USB cable was disconnected before modifying the circuit.

Changes included:

- Removing the 9.95 kΩ external resistor.
- Removing the D22–G22 cross-trench jumper.
- Removing the Arduino 5V supply jumper.
- Retaining the Arduino D2 connection to J22.
- Retaining the Arduino GND connection to J26.
- Installing a ground jumper between D20 and I26.

The pushbutton remained installed at E20, F20, E22, and F22.

### 5.2 Unpowered Continuity Verification

The Arduino D2 and GND jumper ends were isolated from the Arduino for testing.

| Test | Expected | Measured | Result |
|---|---|---|---|
| I22–H26, switch released | Open circuit | OL | Pass |
| I22–H26, switch pressed | Approximately 0 Ω | 0.3 Ω, continuity beep | Pass |

The 0.3 Ω reading was consistent with a closed-switch path, including possible meter-lead and contact resistance.

### 5.3 Arduino Sketch Verification

Program:

`internal_pullup_monitor.ino`

The sketch enabled:

`pinMode(buttonPin, INPUT_PULLUP);`

The program compiled and uploaded successfully.

Serial Monitor baud rate:

**9600**

### 5.4 Serial Monitor Results

| Pushbutton state | Recorded output |
|---|---|
| Released | `HIGH - Button released` |
| Pressed | `LOW - Button pressed` |
| Released again | `HIGH - Button released` |

The active-LOW switching sequence was repeated three times.

**Consistency: 3 of 3 trials**

No unexpected behavior was reported.

### 5.5 DMM Voltage Measurements

Measurement locations:

- Positive probe: I22.
- Negative probe: H26.
- DMM mode: DC voltage.

| Pushbutton state | Predicted voltage | Measured voltage | Digital reading |
|---|---:|---:|---|
| Released | Approximately 4.46 V | 4.43 V | HIGH |
| Pressed | Approximately 0 V | 0.00 V | LOW |
| Released again | Approximately 4.46 V | 4.43 V | HIGH |

The released voltage was approximately 30 mV below the reference 4.46 V supply voltage.

### 5.6 Voltage Difference

`ΔV = Vmeasured - Vreference`

`ΔV = 4.43 - 4.46`

**ΔV = -0.03 V**

Relative difference:

`Error = (-0.03 / 4.46) × 100`

**Relative difference: approximately -0.67%**

This is a comparison against the previously measured supply voltage, not a formal estimate of measurement uncertainty.

Possible contributors include supply variation, meter loading, and leakage.

The cause was not independently isolated.

### 5.7 Engineering Interpretation

The internal pull-up circuit reversed the input logic polarity relative to the external pull-down configuration.

The input remained HIGH with the switch released and transitioned to LOW when the switch was pressed.

The measured voltages were within the guaranteed logic regions assumed for the ATmega328P.

---

## 6. Logic Threshold and Noise-Margin Calculations

The analytical threshold model uses:

`VIL,max = 0.3 × VCC`

`VIH,min = 0.6 × VCC`

For the reference VCC = 4.46 V:

**VIL,max = 1.338 V**

**VIH,min = 2.676 V**

### 6.1 External Pull-Down

Measured LOW:

`VLOW = 0.00 V`

Measured HIGH:

`VHIGH = 4.46 V`

LOW margin:

`NML = 1.338 - 0.00`

**NML = 1.338 V**

HIGH margin:

`NMH = 4.46 - 2.676`

**NMH = 1.784 V**

### 6.2 Internal Pull-Up

Measured LOW:

`VLOW = 0.00 V`

Measured HIGH:

`VHIGH = 4.43 V`

LOW margin:

`NML = 1.338 - 0.00`

**NML = 1.338 V**

HIGH margin:

`NMH = 4.43 - 2.676`

**NMH = 1.754 V**

These margins describe the distance between measured steady-state input voltages and the modeled guaranteed logic boundaries.

They do not constitute direct measurements of actual electrical noise or switching hysteresis.

---

## 7. Controlled Open-Wire Fault Test

### 7.1 Objective

Determine whether the internal pull-up circuit can distinguish a normally released pushbutton from a disconnected signal wire.

### 7.2 Fault Configuration

With Arduino USB disconnected:

1. The D2 signal jumper was removed from breadboard hole J22.
2. The Arduino D2 end of the jumper remained connected.
3. The loose jumper end was isolated from other conductors.
4. The pushbutton and ground connections were left unchanged.
5. The Arduino's internal pull-up remained enabled in software.

The Arduino was subsequently powered for the test.

### 7.3 Predicted Behavior

With the signal wire disconnected, the physical pushbutton cannot connect D2 to ground.

The internal pull-up holds the Arduino input HIGH.

The expected software output therefore remains:

`HIGH - Button released`

regardless of the pushbutton's physical position.

### 7.4 Experimental Results

| Physical pushbutton state | Expected digital reading | Observed Serial Monitor output |
|---|---|---|
| Released | HIGH | `HIGH - Button released` |
| Pressed | HIGH | `HIGH - Button released` |
| Released again | HIGH | `HIGH - Button released` |

The sequence was repeated three times.

**Consistency: 3 of 3 trials**

No unexpected behavior was reported.

Arduino USB was disconnected after testing.

### 7.5 Engineering Interpretation

The Arduino continued reporting a HIGH logical state even when the disconnected button was physically pressed.

The software message suggested that the button was released, but the controller did not directly verify the physical button position.

This result demonstrates that:

**A valid electrical logic state does not necessarily prove a healthy sensor connection.**

The circuit cannot distinguish between:

- A healthy, released normally-open pushbutton.
- A disconnected input signal wire.

Both produce HIGH under the tested configuration.

This is a fault-ambiguity limitation of the single-channel digital-input design.

---

## 8. Fault Recovery Test

### 8.1 Restoration Procedure

With Arduino USB disconnected:

1. The D2 jumper was reconnected to breadboard hole J22.
2. The pushbutton and ground wiring remained unchanged.
3. The external resistor remained removed.
4. The internal pull-up monitoring sketch remained installed.

After verifying the connections, Arduino USB was reconnected for the recovery test.

### 8.2 Functional Verification

| Physical condition | Expected output | Observed output |
|---|---|---|
| Released | HIGH | `HIGH - Button released` |
| Pressed | LOW | `LOW - Button pressed` |
| Released again | HIGH | `HIGH - Button released` |

**Consistency: 3 of 3 trials**

No unexpected behavior was reported.

Arduino USB was disconnected after testing.

### 8.3 Recovery Conclusion

Normal switching functionality returned after the signal wire was restored.

The recovery was verified through actual input transitions rather than assuming that the physical reconnection was sufficient.

---

## 9. Configuration Comparison

| Parameter | External pull-down | Internal pull-up |
|---|---|---|
| Input pin | D2 | D2 |
| Arduino pin mode | INPUT | INPUT_PULLUP |
| External resistor | 9.95 kΩ | None |
| Released voltage | 0.00 V | 4.43 V |
| Pressed voltage | 4.46 V | 0.00 V |
| Released reading | LOW | HIGH |
| Pressed reading | HIGH | LOW |
| Logic polarity | Active HIGH | Active LOW |
| Software switching trials | 3/3 | 3/3 |
| Unexpected behavior | None | None |

Both configurations produced reproducible steady-state logic readings under the tested conditions.

---

## 10. Measurement Limitations

### 10.1 Voltage Measurement Precision

The measured voltages were recorded to the precision displayed by the DMM.

The instrument's accuracy specification, calibration status, and uncertainty were not independently evaluated during this laboratory.

Therefore, reported agreement with predictions should not be interpreted as exact physical equality.

### 10.2 Supply Voltage

The 4.46 V reference supply was based on earlier laboratory measurements.

The supply was not independently monitored throughout every digital-input test.

This limits conclusions about the approximately 30 mV difference measured in the internal pull-up HIGH state.

### 10.3 Internal Pull-Up Resistance

The internal pull-up resistor was modeled using a 20–50 kΩ resistance range.

Its actual resistance was not directly measured.

No experimental pull-up current measurement was performed.

### 10.4 Mechanical Switch Bounce

The sketches used a 250 ms delay between Serial Monitor updates.

This made the output readable but prevented the program from resolving rapid switch transitions.

The successful three-trial switching tests therefore demonstrate correct steady-state operation, not the absence of switch bounce.

### 10.5 Open-Wire Testing

The fault test demonstrated one controlled disconnected-wire condition.

It did not evaluate every possible electrical fault, including:

- Short to positive supply.
- Short to ground.
- Intermittent wiring.
- Excessive contact resistance.
- Electrical interference.
- Sensor failure.

Additional tests and diagnostic circuitry would be required for a broader fault-detection assessment.

---

## 11. Final Laboratory State

Following the fault-recovery experiment:

| Item | Final condition |
|---|---|
| Arduino USB | Disconnected |
| Arduino D2 | Connected to J22 |
| Arduino GND | Connected to J26 |
| Pushbutton | Installed |
| D20–I26 ground jumper | Installed |
| External pull-down resistor | Removed |
| Internal pull-up sketch | Last uploaded program |
| Unexpected hardware concerns | None reported |

The circuit was left unpowered.

---

## 12. Experimental Conclusions

The laboratory successfully verified both external pull-down and internal pull-up configurations.

The measured input voltages agreed with the intended steady-state logic behavior.

The external pull-down circuit produced:

- LOW at 0.00 V when released.
- HIGH at 4.46 V when pressed.

The internal pull-up circuit produced:

- HIGH at 4.43 V when released.
- LOW at 0.00 V when pressed.

Both configurations completed three consistent software switching trials.

The controlled open-wire test showed that a valid HIGH reading may represent either a normally released switch or a disconnected signal wire.

After restoring the wiring, normal switching functionality returned and was verified across three additional trials.

**The primary engineering conclusion is that digital-input reliability depends on both electrical signal integrity and correct interpretation of the physical system's operating state.**

---

## 13. Related Documents

- [Lab Overview](README.md)
- [Analytical Predictions](predictions.md)
- [Troubleshooting](troubleshooting.md)
- [Electrical Safety](safety.md)
