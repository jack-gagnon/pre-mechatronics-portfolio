# Lab 7 — Theoretical Predictions

**Course:** Mechatronics Preparatory Course  
**Week:** 4 — Transistors, Relays, and Actuator Control  
**Experiment:** Arduino-Controlled S8050 NPN Transistor Switching  
**Date:** December 3, 2026  
**Document:** Pre-Power Theoretical Analysis

---

## 1. Purpose

This document records the theoretical predictions for an Arduino-controlled S8050 NPN transistor operating as a low-side electronic switch.

The predictions were established before powering the completed circuit.

The primary objectives were to estimate:

1. Transistor base current.
2. LED load current and collector current.
3. Forced transistor current gain.
4. Base-emitter voltage.
5. Collector-emitter voltage in cutoff and saturation.
6. Voltage drops across the load components.
7. Power dissipation.
8. Expected behavior during Arduino-controlled switching.

Predictions are based on simplified semiconductor models, assumed operating voltages, and independently measured resistor values.

Experimental results are recorded separately in `measurements.md`.

## 2. Circuit Description

The circuit consists of an Arduino Uno, an S8050 NPN transistor, a red LED, and two resistors.

Arduino D8 controls the transistor base through a current-limiting resistor.

The LED and its current-limiting resistor connect the Arduino 5 V supply to the transistor collector.

The emitter connects to Arduino ground.

When D8 is LOW, the transistor should enter cutoff and the LED should remain OFF.

When D8 is HIGH, sufficient base drive should switch the transistor into saturation and illuminate the LED.

### Circuit Topology

```text
               Arduino 5 V
                    |
                    |
             R_L = 328.4 Ω
                    |
                    |
                Red LED
                    |
                    |
                    C
               S8050 NPN
                    E
                    |
                   GND

Arduino D8 --- R_B = 992 Ω --- B
```

The base-control and load circuits share the Arduino ground reference.

The transistor is positioned between the LED load and ground, forming a low-side switch.

## 3. Component Values

### 3.1 Measured Resistors

The resistors were measured with a digital multimeter before construction.

| Component | Nominal value | Measured value |
|---|---:|---:|
| Base resistor, R_B | 1,000 Ω | 992 Ω |
| LED resistor, R_L | 330 Ω | 328.4 Ω |

The measured values were used for refined current and power predictions.

### 3.2 Assumed Operating Parameters

| Parameter | Symbol | Assumed value |
|---|---|---:|
| Supply voltage | V_CC | 4.46 V |
| Arduino D8 HIGH output | V_OH | 4.24 V |
| Arduino D8 LOW output | V_OL | 0 V |
| Base-emitter voltage, ON | V_BE | 0.70 V |
| Red LED forward voltage | V_LED | 2.00 V |
| Collector-emitter saturation voltage | V_CE(sat) | 0.20 V |

The supply and output-voltage assumptions were informed by earlier Arduino experiments.

These values were not measured on the completed Lab 7 circuit when the predictions were made.

## 4. Prediction 1 — Transistor Base Current

The transistor's base-emitter junction is approximated as a forward-biased silicon diode.

When D8 is HIGH, the voltage across the base resistor is:

V_RB = V_OH − V_BE

Substituting:

V_RB = 4.24 − 0.70

**Predicted base-resistor voltage: 3.54 V**

Applying Ohm's Law:

I_B = V_RB / R_B

I_B = 3.54 / 992

I_B = 0.0035685 A

**Predicted base current: 3.57 mA**

This current is supplied by Arduino D8 through the base resistor.

The predicted current is within the intended low-current operating range for this educational experiment, although actual device ratings and output limits must always be respected.

## 5. Prediction 2 — LED and Collector Current

When the transistor is saturated, the LED resistor, LED, and transistor collector-emitter path form a series circuit.

Kirchhoff's Voltage Law gives:

V_CC = V_RL + V_LED + V_CE(sat)

Therefore:

V_RL = V_CC − V_LED − V_CE(sat)

Substituting:

V_RL = 4.46 − 2.00 − 0.20

**Predicted LED-resistor voltage: 2.26 V**

Applying Ohm's Law:

I_LED = V_RL / R_L

I_LED = 2.26 / 328.4

I_LED = 0.0068819 A

**Predicted LED current: 6.88 mA**

Because the LED, its resistor, and transistor collector are in series:

I_C ≈ I_LED

**Predicted collector current: 6.88 mA**

The LED should illuminate at this current.

## 6. Prediction 3 — Forced Current Gain

For a saturated transistor switch, forced beta is defined as:

β_forced = I_C / I_B

Using the predicted currents:

β_forced = 6.8819 / 3.5685

**Predicted forced beta: approximately 1.93**

This is much lower than the forward-active current gain commonly associated with small-signal NPN transistors.

A low forced beta indicates strong base drive relative to collector load current.

The proposed circuit should therefore provide substantial base overdrive and is expected to drive the transistor into saturation.

However, saturation behavior must be established through measurement or an appropriate manufacturer specification; it cannot be guaranteed solely by nominal current gain.

## 7. Prediction 4 — Transistor OFF State

When Arduino D8 is LOW, the base-emitter junction is not appreciably forward-biased.

The transistor should enter cutoff.

### Expected Electrical Behavior

| Quantity | Idealized prediction |
|---|---:|
| Arduino D8 output | 0 V |
| Base-emitter voltage | Approximately 0 V |
| Base-resistor voltage | Approximately 0 V |
| Base current | Approximately 0 mA |
| Collector current | Approximately 0 mA |
| LED current | Approximately 0 mA |
| LED resistor voltage | Approximately 0 V |
| LED brightness | OFF |

### Collector-Emitter Voltage

For a simple resistive pull-up connected to a transistor collector, cutoff normally produces a collector voltage close to the supply voltage.

An initial simplified estimate for this experiment was:

V_CE(OFF) ≈ V_CC

**Initial predicted OFF-state collector-emitter voltage: approximately 4.46 V**

However, the actual load path contains a nonlinear LED rather than a simple resistor-only pull-up.

The collector may not reach the full supply voltage when measured through a finite-impedance instrument.

The initial 4.46 V estimate is therefore an idealized reference rather than a guaranteed measured result.

## 8. Prediction 5 — Transistor ON State

When D8 is HIGH, the base-emitter junction becomes forward-biased and base current flows.

With sufficient base drive, the transistor should operate in saturation.

### Expected Electrical Behavior

| Quantity | Prediction |
|---|---:|
| Arduino D8 output | 4.24 V |
| Base-emitter voltage | 0.70 V |
| Base-resistor voltage | 3.54 V |
| Base current | 3.57 mA |
| Collector current | 6.88 mA |
| Collector-emitter voltage | 0.20 V |
| LED voltage | 2.00 V |
| LED resistor voltage | 2.26 V |
| LED brightness | ON |

The transistor's collector-emitter voltage should be small compared with the supply voltage.

Most of the supply voltage should appear across the LED and its series resistor.

## 9. Prediction 6 — Base-Resistor Power

The base resistor dissipates power when D8 is HIGH.

Using:

P_RB = V_RB² / R_B

Substituting:

P_RB = 3.54² / 992

P_RB = 0.01263 W

**Predicted base-resistor dissipation: 12.63 mW**

If the installed resistor is rated for 0.25 W, the predicted dissipation corresponds to approximately 5.05% of that rating.

The resistor's actual power rating must be confirmed before treating this comparison as a component-specific safety margin.

## 10. Prediction 7 — LED-Resistor Power

Using:

P_RL = V_RL² / R_L

Substituting:

P_RL = 2.26² / 328.4

P_RL = 0.01555 W

**Predicted LED-resistor dissipation: 15.55 mW**

For a hypothetical 0.25 W resistor, this represents approximately 6.22% of its rated power.

The predicted thermal load is small for a typical quarter-watt resistor.

## 11. Prediction 8 — Transistor Power Dissipation

The transistor dissipates power through both its collector-emitter and base-emitter conduction paths.

### Collector-Emitter Contribution

P_CE = V_CE(sat) × I_C

P_CE = 0.20 × 0.0068819

P_CE = 0.001376 W

**Predicted collector-emitter contribution: 1.38 mW**

### Base-Emitter Contribution

P_BE = V_BE × I_B

P_BE = 0.70 × 0.0035685

P_BE = 0.002498 W

**Predicted base-emitter contribution: 2.50 mW**

### Total Transistor Power

P_BJT ≈ P_CE + P_BE

P_BJT ≈ 1.376 + 2.498

**Predicted total ON-state transistor dissipation: 3.87 mW**

This estimate applies to the simplified steady-state model.

It does not include transient switching losses, leakage effects, or measurement uncertainty.

## 12. Prediction 9 — Kirchhoff's Voltage Law

The predicted ON-state load-loop voltage drops are:

| Element | Predicted voltage |
|---|---:|
| LED resistor | 2.26 V |
| LED | 2.00 V |
| Transistor collector-emitter | 0.20 V |
| Total | 4.46 V |

Therefore:

4.46 − 2.26 − 2.00 − 0.20 = 0 V

**Predicted KVL residual: 0 V**

The experimental residual will depend on the accuracy of the voltage measurements and variations in the circuit's operating conditions.

## 13. Prediction 10 — Arduino Switching Behavior

The control program was designed to initialize D8 LOW and toggle its output every 3,000 milliseconds.

### Expected Sequence

| Elapsed time after initialization | D8 state | Expected LED |
|---|---|---|
| 0–3 seconds | LOW | OFF |
| 3–6 seconds | HIGH | ON |
| 6–9 seconds | LOW | OFF |
| 9–12 seconds | HIGH | ON |
| 12–15 seconds | LOW | OFF |
| 15–18 seconds | HIGH | ON |

The sequence repeats while the sketch is running.

Serial Monitor messages should indicate the commanded D8 state.

The LED should follow the commanded state, assuming the wiring and transistor operation are correct.

## 14. Predicted Results Summary

| Parameter | Predicted result |
|---|---:|
| Base resistor | 992 Ω |
| LED resistor | 328.4 Ω |
| Supply voltage | 4.46 V |
| Arduino HIGH voltage | 4.24 V |
| Base-emitter voltage, ON | 0.70 V |
| Base current, ON | 3.57 mA |
| LED/collector current, ON | 6.88 mA |
| Forced beta | 1.93 |
| Collector-emitter voltage, ON | 0.20 V |
| Collector-emitter voltage, OFF | Approximately 4.46 V, idealized |
| LED forward voltage, ON | 2.00 V |
| Base-resistor voltage, ON | 3.54 V |
| LED-resistor voltage, ON | 2.26 V |
| Base-resistor power | 12.63 mW |
| LED-resistor power | 15.55 mW |
| Collector-emitter power | 1.38 mW |
| Total transistor power | 3.87 mW |
| Load-loop KVL residual | 0 V |
| Switching interval | 3 seconds |

## 15. Assumptions and Limitations

The predictions depend on the following simplifications:

1. The Arduino output voltage remains approximately constant while driving the transistor.
2. The transistor base-emitter voltage is approximated as 0.70 V.
3. The saturated collector-emitter voltage is approximated as 0.20 V.
4. The red LED forward voltage is approximated as 2.00 V.
5. Resistance values are treated as constant.
6. Breadboard and jumper resistance is neglected in the theoretical current calculations.
7. The transistor is assumed to receive enough base drive to enter saturation.
8. Switching transients are neglected because the control frequency is low.
9. Meter loading is excluded from the simplest OFF-state prediction.
10. The circuit operates under USB power with no external relay, motor, or actuator.

Real transistors and LEDs do not have perfectly fixed voltage drops.

Theoretical predictions should therefore be evaluated against measured circuit behavior rather than treated as exact operating values.

## 16. Expected Engineering Outcomes

The experiment should demonstrate that:

- Arduino D8 can control an NPN transistor through a base resistor.
- The transistor can control an LED load without routing the load current through Arduino D8.
- Base current is substantially smaller than the maximum current theoretically associated with nominal forward-active current gain.
- Collector current in saturation is predominantly constrained by the load circuit.
- Transistor saturation produces a low collector-emitter voltage.
- The LED load branch approximately obeys Kirchhoff's Voltage Law.
- Direct measurement is necessary to distinguish simplified predictions from actual circuit behavior.

These predictions provide the analytical baseline for the experimental results in `measurements.md`.