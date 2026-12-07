# Lab 8 — Experimental Predictions

**Course:** Mechatronics Preparatory Course
**Week:** 4
**Lab:** 8 — Transistor Base-Drive Optimization
**Date:** December 7, 2026

## 1. Objective

Predict the effect of increasing the base resistance of an S8050 NPN transistor from 992 Ω to 9.95 kΩ while maintaining the same LED collector load.

The primary hypothesis is that base current can be reduced substantially without significantly reducing collector current, provided the transistor remains adequately saturated.

These predictions were developed before Configuration B was powered or measured.

## 2. Known Values

### Configuration A — Lab 7 Reference

| Parameter | Value |
|---|---:|
| Base resistance | 992 Ω |
| LED resistance | 328.4 Ω |
| Arduino D8 HIGH voltage, inferred | 4.338 V |
| Base-emitter voltage, ON | 0.759 V |
| Base current | 3.608 mA |
| Collector current | 7.552 mA |
| Forced beta | 2.09 |
| Collector-emitter voltage, ON | 0.008 V |

The Lab 7 values provided the reference operating conditions for the predictions.

### Configuration B — Proposed Modification

The base resistor would be replaced with a separately measured 9.95 kΩ resistor.

All other circuit components, connections, and Arduino control behavior would remain unchanged.

## 3. Prediction 1 — Base Current

The predicted base current is:

\[
I_B=\frac{V_{D8,\mathrm{HIGH}}-V_{BE}}{R_B}
\]

Assuming the Arduino HIGH output voltage and base-emitter voltage remain unchanged:

\[
I_B=\frac{4.338-0.759}{9950}
\]

\[
I_B=0.0003597\ \mathrm{A}
\]

\[
\boxed{I_B\approx0.3597\ \mathrm{mA}}
\]

**Prediction:** Increasing base resistance by approximately a factor of ten will reduce base current by approximately the same factor.

This is an initial approximation because changing the base current may also affect the Arduino output voltage and transistor base-emitter voltage.

## 4. Prediction 2 — Forced Beta

Assume that the collector current remains approximately equal to the Lab 7 value:

\[
I_C\approx7.552\ \mathrm{mA}
\]

Then:

\[
\beta_{\mathrm{forced}}=\frac{I_C}{I_B}
\]

\[
\beta_{\mathrm{forced}}=\frac{7.552}{0.3597}
\]

\[
\boxed{\beta_{\mathrm{forced}}\approx21.0}
\]

**Prediction:** Forced beta will increase substantially because the transistor will receive much less base current while supplying approximately the same collector current.

This does not indicate that the transistor's intrinsic current gain has increased.

## 5. Prediction 3 — Collector-Emitter Voltage

Configuration A exhibited a very low ON-state collector-emitter voltage of approximately 8 mV.

Reducing the base drive is expected to increase the collector-emitter voltage somewhat.

**Prediction:** Configuration B will exhibit a higher ON-state collector-emitter voltage while potentially remaining in saturation.

The original qualitative expectation was that the increase could be on the order of tens of millivolts, with a low saturated voltage maintained.

No exact numerical ON-state voltage was predicted.

## 6. Prediction 4 — Collector Current

The collector current is primarily constrained by the supply, LED, current-limiting resistor, and transistor collector-emitter voltage while the transistor operates in saturation.

An approximate load-loop relationship is:

\[
I_C\approx\frac{V_{CC}-V_{LED}-V_{CE}}{R_L}
\]

**Prediction:** Collector current will remain close to the original 7.55 mA, decreasing only slightly if the transistor continues to operate in saturation.

A substantial increase in collector-emitter voltage accompanied by a significant reduction in collector current would indicate that base drive is becoming insufficient for the original switching performance.

## 7. Prediction 5 — LED Brightness

Because LED current is expected to remain approximately constant, no substantial visible brightness change is anticipated.

**Prediction:** LED brightness will appear unchanged between Configurations A and B.

Human visual judgment is qualitative and is not a substitute for the electrical current measurements.

## 8. Indicators of Reduced Saturation Margin

The following measurements were identified as useful indicators:

1. An increase in ON-state collector-emitter voltage.
2. A significant decrease in collector current.
3. Reduced LED brightness.
4. A collector-base junction that is no longer forward-biased, indicated in the simplified NPN model when \(V_{CE}\) rises to or above \(V_{BE}\).
5. A forced beta approaching the device's forward-active gain, which may indicate reduced base overdrive but does not independently establish the operating region.

No single universal collector-emitter voltage threshold is sufficient to guarantee saturation across all devices and conditions.

## 9. Predicted Results Summary

| Parameter | Configuration A reference | Configuration B prediction |
|---|---:|---:|
| Base resistance | 992 Ω | 9,950 Ω |
| Base current | 3.608 mA | 0.3597 mA |
| Collector current | 7.552 mA | Approximately unchanged |
| Forced beta | 2.09 | Approximately 21.0 |
| ON-state collector-emitter voltage | 0.008 V | Expected to increase |
| LED brightness | Normal | Expected to appear unchanged |

## 10. Experimental Validation Plan

The predictions would be evaluated by:

1. Testing the original 992 Ω circuit as Configuration A.
2. Recording collector-emitter, base-resistor, LED-resistor, and base-emitter voltages.
3. Disconnecting power and replacing only the base resistor.
4. Repeating unpowered electrical verification.
5. Testing Configuration B using the same Arduino sketch.
6. Repeating all voltage measurements.
7. Calculating base current, collector current, and forced beta.
8. Comparing predictions with measured results.

The experimental measurements and conclusions are preserved separately in `measurements.md`.

## 11. Hypothesis

Increasing the base resistance from 992 Ω to 9.95 kΩ will substantially reduce Arduino base-drive current without significantly affecting LED current or visible brightness, provided the S8050 transistor retains sufficient base drive to remain saturated under the tested conditions.