# Lab 8 — Measurements and Calculations

**Course:** Mechatronics Preparatory Course
**Week:** 4
**Lab:** 8 — Transistor Base-Drive Optimization
**Date:** December 7, 2026
**Circuit:** Arduino Uno-controlled S8050 NPN low-side LED switch

## 1. Experimental Objective

Quantitatively evaluate the effects of increasing the transistor base resistor from 992 Ω to 9.95 kΩ.

The experiment investigates:

- Base current reduction
- Collector-current stability
- Forced beta
- Collector-emitter saturation voltage
- Base-emitter voltage
- Base-drive and collector-emitter power dissipation
- Agreement between predictions and measured behavior

All current values in this document are calculated from measured voltages and resistances unless explicitly identified otherwise.

## 2. Instrumentation and Test Conditions

**Supply:** Arduino Uno powered through USB
**Instrument:** Digital multimeter
**Control pin:** Arduino D8
**Control sequence:** HIGH/LOW switching every three seconds
**Load:** Red LED in series with a 328.4 Ω resistor
**Transistor:** S8050 NPN, marked S8050 D331

The same transistor, LED, load resistor, and Arduino sketch were used for both configurations.

The base resistor was the sole intentionally modified circuit component.

### Measurement Methods

| Quantity | Method |
|---|---|
| Base resistance | DMM resistance mode, USB disconnected |
| Supply-to-ground resistance | DMM resistance mode, USB disconnected |
| Collector-emitter voltage | DC voltmeter, collector relative to emitter |
| Base-emitter voltage | DC voltmeter, base relative to emitter |
| Base-resistor voltage | DC voltmeter across base resistor |
| LED-resistor voltage | DC voltmeter across LED resistor |
| Base current | Ohm's law, base-resistor voltage divided by resistance |
| Collector current | Ohm's law, LED-resistor voltage divided by resistance |

No direct series-ammeter measurements were required.

## 3. Measured Component Resistances

| Component | Measured resistance |
|---|---:|
| Configuration A base resistor | 992 Ω |
| Configuration B base resistor | 9,950 Ω |
| LED current-limiting resistor | 328.4 Ω |

The configuration change increased base resistance by:

\[
\frac{9950}{992}=10.0302
\]

**Base resistance increased by approximately a factor of 10.03.**

## 4. Unpowered Verification

### Configuration A

| Verification | Measured result |
|---|---|
| End-to-end base path, J40 to D36 | 993 Ω |
| Supply-to-ground resistance, J28 to J45 | OL |
| Visual wiring inspection | Passed |
| USB disconnected during resistance measurements | Confirmed |

### Configuration B

| Verification | Measured result |
|---|---|
| End-to-end base path, J40 to D36 | 9.95 kΩ |
| Supply-to-ground resistance, J28 to J45 | OL, stable |
| Visual wiring inspection | Passed |
| USB disconnected during resistance measurements | Confirmed |

No direct supply-to-ground short was indicated by the unpowered measurements.

## 5. Configuration A — Raw Voltage Measurements

**Base resistor:** 992 Ω

| Quantity | D8 LOW / LED OFF | D8 HIGH / LED ON |
|---|---:|---:|
| Collector-emitter voltage | 3.017 V | 0.0086 V |
| Base-resistor voltage | 0.000 V | 3.574 V |
| LED-resistor voltage | 0.000 V | 2.477 V |
| Base-emitter voltage | 0.0028 V | 0.759 V |

### Functional Observations

- Arduino powered normally.
- Serial Monitor alternated HIGH/LOW.
- LED alternated OFF/ON.
- At least three complete switching cycles were observed.
- No abnormal heating, repeated resets, or USB problems were reported.

## 6. Configuration B — Raw Voltage Measurements

**Base resistor:** 9.95 kΩ

| Quantity | D8 LOW / LED OFF | D8 HIGH / LED ON |
|---|---:|---:|
| Collector-emitter voltage | 3.017 V | 0.0269 V |
| Base-resistor voltage | 0.000 V | 3.725 V |
| LED-resistor voltage | 0.000 V | 2.468 V |
| Base-emitter voltage | 0.003 V | 0.704 V |

### Functional Observations

- Arduino powered normally.
- Serial Monitor alternated HIGH/LOW.
- LED alternated OFF/ON.
- At least three complete switching cycles were observed.
- LED brightness appeared unchanged relative to Configuration A.
- No abnormal heating, repeated resets, or USB problems were reported.

## 7. Base Current Calculations

Base current is calculated from the measured base-resistor voltage:

\[
I_B=\frac{V_{R_B}}{R_B}
\]

### Configuration A

\[
I_{B,A}=\frac{3.574}{992}
\]

\[
\boxed{I_{B,A}=3.6028\ \mathrm{mA}}
\]

### Configuration B

\[
I_{B,B}=\frac{3.725}{9950}
\]

\[
\boxed{I_{B,B}=0.37437\ \mathrm{mA}}
\]

### Percentage Reduction

\[
\%\text{ reduction}
=\frac{I_{B,A}-I_{B,B}}{I_{B,A}}\times100
\]

\[
\boxed{\text{Base current reduction}\approx89.6\%}
\]

The measured reduction factor is approximately 9.62.

## 8. Collector Current Calculations

Collector current is calculated from the voltage across the LED current-limiting resistor:

\[
I_C\approx\frac{V_{R_L}}{R_L}
\]

### Configuration A

\[
I_{C,A}=\frac{2.477}{328.4}
\]

\[
\boxed{I_{C,A}=7.543\ \mathrm{mA}}
\]

### Configuration B

\[
I_{C,B}=\frac{2.468}{328.4}
\]

\[
\boxed{I_{C,B}=7.515\ \mathrm{mA}}
\]

### Percentage Change

\[
\%\Delta I_C
=\frac{I_{C,B}-I_{C,A}}{I_{C,A}}\times100
\]

\[
\boxed{\%\Delta I_C\approx-0.36\%}
\]

The collector current decreased only slightly, consistent with the observed unchanged LED brightness.

## 9. Forced Beta Calculations

Forced beta is defined as the ratio of collector current to base current under the measured switching conditions:

\[
\beta_{\mathrm{forced}}=\frac{I_C}{I_B}
\]

### Configuration A

\[
\beta_{\mathrm{forced},A}
=\frac{7.543}{3.603}
\]

\[
\boxed{\beta_{\mathrm{forced},A}\approx2.094}
\]

### Configuration B

\[
\beta_{\mathrm{forced},B}
=\frac{7.515}{0.3744}
\]

\[
\boxed{\beta_{\mathrm{forced},B}\approx20.07}
\]

The increase in forced beta reflects the reduced base current, not an increase in the transistor's intrinsic current gain.

## 10. Collector-Emitter Conduction Power

The ON-state collector-emitter conduction power is:

\[
P_{CE}=V_{CE}I_C
\]

When current is expressed in mA, voltage multiplied by current gives power in mW.

### Configuration A

\[
P_{CE,A}=0.0086\times7.543
\]

\[
\boxed{P_{CE,A}=0.06487\ \mathrm{mW}}
\]

### Configuration B

\[
P_{CE,B}=0.0269\times7.515
\]

\[
\boxed{P_{CE,B}=0.20215\ \mathrm{mW}}
\]

### Comparison

\[
\Delta P_{CE}
=0.20215-0.06487
\]

\[
\boxed{\Delta P_{CE}=+0.13728\ \mathrm{mW}}
\]

Configuration B dissipated approximately 3.12 times as much collector-emitter conduction power.

However, the absolute increase was only approximately 0.137 mW.

## 11. Base-Resistor Power Dissipation

Base-resistor power is:

\[
P_{R_B}=V_{R_B}I_B
\]

### Configuration A

\[
P_{R_B,A}=3.574\times3.603
\]

\[
\boxed{P_{R_B,A}=12.877\ \mathrm{mW}}
\]

### Configuration B

\[
P_{R_B,B}=3.725\times0.3744
\]

\[
\boxed{P_{R_B,B}=1.395\ \mathrm{mW}}
\]

### Reduction

\[
\%\text{ reduction}
=\frac{12.877-1.395}{12.877}\times100
\]

\[
\boxed{\text{Base-resistor power reduction}\approx89.17\%}
\]

The reduction in ON-state base-resistor dissipation was approximately 11.48 mW.

## 12. Base-Emitter Junction Power

The transistor's base-emitter junction also dissipates power during conduction:

\[
P_{BE}=V_{BE}I_B
\]

### Configuration A

\[
P_{BE,A}=0.759\times3.603
\]

\[
\boxed{P_{BE,A}\approx2.735\ \mathrm{mW}}
\]

### Configuration B

\[
P_{BE,B}=0.704\times0.3744
\]

\[
\boxed{P_{BE,B}\approx0.264\ \mathrm{mW}}
\]

The base-emitter dissipation also decreased substantially.

## 13. Transistor ON-State Dissipation

An approximate total transistor ON-state power, excluding switching transients, is:

\[
P_Q\approx P_{CE}+P_{BE}
\]

| Component | Configuration A | Configuration B |
|---|---:|---:|
| Collector-emitter conduction | 0.0649 mW | 0.2022 mW |
| Base-emitter conduction | 2.735 mW | 0.264 mW |
| Approximate total transistor conduction | 2.800 mW | 0.466 mW |

This comparison shows that reducing base drive decreased overall ON-state transistor dissipation despite the small increase in collector-emitter conduction power.

These figures are not complete circuit-power measurements and exclude switching transients and Arduino overhead.

## 14. Prediction Versus Experiment

| Parameter | Pre-experiment prediction | Configuration B result |
|---|---|---|
| Base current | 0.3597 mA | 0.3744 mA |
| Collector current | Approximately unchanged | 7.515 mA |
| Forced beta | Approximately 21.0 | 20.07 |
| ON-state collector-emitter voltage | Expected to increase | Increased to 26.9 mV |
| LED brightness | Expected unchanged | Appeared unchanged |
| Saturation | Expected to remain possible | Supported by low measured ON-state VCE |

The measured base current was approximately 4.1% higher than predicted. The original prediction assumed that Arduino output voltage and base-emitter voltage would remain unchanged.

The measured base-emitter voltage decreased from 0.759 V in Configuration A to 0.704 V in Configuration B, illustrating why real measurements are important.

## 15. OFF-State Interpretation

Both configurations produced an OFF-state collector-emitter voltage of 3.017 V rather than the full nominal supply voltage.

This does not necessarily indicate incorrect switching.

The collector is connected to the supply through the LED and current-limiting resistor, and the DMM introduces a finite measurement load. The LED's nonlinear current-voltage behavior can influence the resulting collector voltage.

The OFF-state LED-resistor voltage was reported as 0.000 V in both configurations.

The DMM input resistance was not independently measured, so a precise meter-loading current is not claimed.

## 16. Experimental Limitations

1. Measurements were taken with one physical S8050 transistor.
2. Ambient and device temperatures were not systematically varied.
3. Arduino supply and D8 HIGH voltages were not independently remeasured during Lab 8.
4. LED brightness was assessed visually rather than photometrically.
5. Current values were derived indirectly from voltage measurements.
6. DMM uncertainty, lead resistance, breadboard contact resistance, and supply variation may influence results.
7. Saturation under these conditions does not establish worst-case performance across all devices.
8. The experiment did not include inductive loads or relay actuation.
9. The test sketch switched every three seconds; switching transient behavior was not characterized.

## 17. Final Experimental Summary

| Parameter | Configuration A | Configuration B |
|---|---:|---:|
| Base resistor | 992 Ω | 9,950 Ω |
| Base current | 3.603 mA | 0.3744 mA |
| Collector current | 7.543 mA | 7.515 mA |
| Forced beta | 2.094 | 20.07 |
| ON-state VCE | 8.6 mV | 26.9 mV |
| ON-state VBE | 0.759 V | 0.704 V |
| Base-resistor power | 12.877 mW | 1.395 mW |
| Collector-emitter conduction power | 0.0649 mW | 0.2022 mW |
| LED operation | Normal | Normal |

## 18. Conclusion

Increasing the S8050 base resistor from 992 Ω to 9.95 kΩ reduced measured-derived base current by approximately 89.6% while decreasing collector current by only approximately 0.36%.

The measured ON-state collector-emitter voltage increased from 8.6 mV to 26.9 mV, remaining consistent with saturated switching for the tested device and load.

The larger resistor substantially reduced base-drive current and associated dissipation without visibly affecting LED brightness.

The experiment supports Configuration B as the more efficient of the two tested base-drive arrangements for this specific low-current LED application.