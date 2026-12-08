# Week 4 Integrated Capstone — Engineering Predictions

## Project

**Title:** Transistor Drivers and Safe Machine Control
**Controller:** Arduino Uno
**Switching device:** S8050 NPN transistor
**Physical output:** Red LED, representing a simulated machine-control load

## 1. Design objectives

The controller should satisfy the following requirements:

- Initialize with the output OFF.
- Enter RUNNING only after a valid physical START press.
- Remain RUNNING after START is released.
- Return to STOPPED when STOP is commanded.
- Immediately command the output OFF when FAULT is asserted.
- Prevent START from overriding a latched fault.
- Reject RESET until the active fault condition is cleared.
- Require an explicit RESET after fault clearance.
- Prevent automatic restart when power returns while START is held.
- Require a released START button followed by a fresh press to restart.

These are design requirements and expected behaviors, not experimental results.

## 2. Predicted controller behavior

| Initial condition | Input or event | Expected result |
|---|---|---|
| Startup | Power applied | STOPPED, output OFF |
| STOPPED, START armed | START pressed | RUNNING, output ON |
| RUNNING | START released | Remain RUNNING |
| RUNNING | STOP (`S`) | STOPPED, output OFF |
| RUNNING | FAULT (`F`) | FAULT, output OFF |
| FAULT active | START pressed | Remain FAULT, output OFF |
| FAULT active | RESET (`R`) | RESET rejected |
| FAULT active | CLEAR (`C`) | Condition cleared, latch retained |
| FAULT, condition cleared | RESET (`R`) | STOPPED, output OFF |
| Power restored, START held | No release event | STOPPED, output OFF |
| STOPPED, START held | START released | START armed, output OFF |
| STOPPED, START armed | Fresh press | RUNNING, output ON |

## 3. Hypothetical relay-coil driver analysis

The original analytical design considered a hypothetical 5 V relay coil with a nominal resistance of 70 Ω.

The bare relay was not connected or energized in the physical capstone.

### Ideal coil current

Icoil = V / R

Icoil = 5 V / 70 Ω

**Icoil = 71.43 mA**

### Ideal coil power

Pcoil = V × I

Pcoil = 5 V × 0.07143 A

**Pcoil = 357.14 mW**

### Accounting for transistor saturation voltage

Assume VCE(sat) = 0.20 V.

Vcoil = 5.00 − 0.20 = 4.80 V

Icoil = 4.80 V / 70 Ω

**Icoil = 68.57 mA**

Pcoil = (4.80 V)² / 70 Ω

**Pcoil = 329.14 mW**

### Required base current

Using a conservative forced current gain of 10:

Ib(required) = 68.57 mA / 10

**Ib(required) = 6.857 mA**

### Base-resistor selection

Assume Arduino output HIGH voltage = 4.50 V and transistor base-emitter voltage = 0.80 V.

Rb(max) = (4.50 − 0.80) V / 0.006857 A

**Rb(max) ≈ 539.6 Ω**

An illustrative 470 Ω base resistor gives:

Ib = (4.50 − 0.80) V / 470 Ω

**Ib ≈ 7.872 mA**

Forced current gain:

βforced = 68.57 mA / 7.872 mA

**βforced ≈ 8.71**

This is a theoretical driver calculation, not a verified physical relay-driver implementation. Actual component ratings, available drive voltage, pin current limits, temperature, and inductive behavior would require additional verification before constructing such a circuit.

## 4. Hypothetical relay-driver power calculations

With collector current approximately 68.57 mA and VCE(sat) = 0.20 V:

PCE = VCE × Ic

**PCE ≈ 13.714 mW**

Base-resistor power:

PRb = Ib² × Rb

**PRb ≈ 29.13 mW**

Base-emitter input power:

PBE = VBE × Ib

**PBE ≈ 6.298 mW**

Estimated transistor dissipation:

Ptransistor ≈ PCE + PBE

**Ptransistor ≈ 20.012 mW**

The base resistor's power is dissipated outside the transistor and must not be included twice.

## 5. Inductive-load protection prediction

A physical relay coil stores energy in its magnetic field.

If a properly rated flyback diode were connected across a DC coil, its cathode would connect to the positive coil supply and its anode to the transistor collector.

During normal coil energization, the diode would be reverse biased.

When the transistor turns OFF, the diode would provide a path for the coil current, limiting the inductive voltage excursion.

For an illustrative 5 V supply and approximately 0.7 V forward diode drop, the collector could rise to approximately 5.7 V relative to ground during clamping.

The coil's positive terminal would be approximately −0.7 V relative to its collector terminal during that event.

This behavior was analyzed theoretically; no inductive-load experiment was performed.

## 6. Predictions for the physical LED-based prototype

The actual breadboard circuit uses:

- S8050 NPN low-side switch
- 9.95 kΩ measured base resistor
- 328.4 Ω measured LED resistor
- Arduino D8 transistor-drive command
- Arduino D2 START input with internal pull-up

### STOPPED

Expected:

- D8 commands LOW.
- Base current is negligible.
- Transistor does not conduct significant collector current.
- LED is OFF.
- Collector-emitter voltage is determined by the unenergized load path and measurement conditions.

### RUNNING

Expected:

- D8 commands HIGH.
- Base-emitter junction is forward biased.
- Base current flows through the 9.95 kΩ resistor.
- The transistor conducts LED current.
- Collector-emitter voltage falls to a small value consistent with saturation.
- LED illuminates.

### FAULT

Expected:

- Controller commands D8 LOW.
- LED turns OFF.
- START cannot restore RUNNING until fault clearance, RESET, and a new valid START sequence.

## 7. Prior experimental reference — Lab 8

The following values are historical measurements from the preceding optimized transistor-driver laboratory exercise, not new capstone predictions derived independently.

| Parameter | Lab 8 reference |
|---|---:|
| Collector current | 7.515 mA |
| Base current | 0.3744 mA |
| Forced current gain | 20.07 |
| VCE — ON | 0.0269 V |
| VCE — OFF | 3.017 V |
| VBE — ON | 0.704 V |
| Base-resistor voltage — ON | 3.725 V |
| LED-resistor voltage — ON | 2.468 V |

These values provide a useful comparison for the capstone's measured operating point.

The actual capstone measurements and test outcomes are maintained separately in `measurements.md`.

## 8. Engineering boundaries

The analytical relay-driver circuit and physical LED prototype represent different load conditions.

The LED-based experiment cannot establish correct operation of the hypothetical relay coil, its flyback protection, or a motor-control system.

Likewise, software STOP and FAULT functions do not replace independent safety-rated machine protection.

## Conclusion

The analytical design establishes expected machine-control behavior and illustrative transistor-driver requirements.

Physical verification should compare these expectations with measured electrical values and observed controller state transitions, while clearly distinguishing demonstrated performance from theoretical predictions.