# Lab 7 — Experimental Measurements and Verification

**Course:** Mechatronics Preparatory Course  
**Week:** 4 — Transistors, Relays, and Actuator Control  
**Experiment:** Arduino-Controlled S8050 NPN Transistor Switching  
**Date:** December 3, 2026  
**Document:** Experimental Measurements and Quantitative Analysis  
**Status:** Experiment completed; results recorded

---

## 1. Purpose

This document records the experimental measurements collected during Lab 7, in which an Arduino Uno controlled a red LED through an S8050 NPN bipolar junction transistor (BJT).

The experiment investigated the transistor's operation as a low-side switch in two states:

- **Cutoff:** Arduino D8 LOW, transistor nominally OFF, LED OFF.
- **Saturation:** Arduino D8 HIGH, transistor ON, LED illuminated.

Measurements were collected using a digital multimeter (DMM) to evaluate component integrity, circuit continuity, voltage drops, base current, collector current, transistor power dissipation, and Kirchhoff's Voltage Law (KVL).

The document distinguishes directly measured values from calculated quantities and theoretical predictions.

The theoretical baseline is recorded separately in `predictions.md`.

---

## 2. Experimental Apparatus

### 2.1 Components

| Component | Description |
|---|---|
| Microcontroller | ELEGOO Arduino Uno |
| Transistor | S8050 D331 NPN BJT |
| Load | Red LED |
| Base resistor | 992 Ω, measured |
| LED resistor | 328.4 Ω, measured |
| Power source | Arduino USB |
| Measurement instrument | Digital multimeter |
| Construction | Solderless breadboard and jumper wires |
| Software | Arduino IDE, `transistor_switching.ino` |

The bare SRD-05VDC-SL-C relay was excluded because its terminals were not compatible with the available solderless breadboard and jumper wires.

No motor, relay coil, or other inductive load was connected.

### 2.2 Circuit Configuration

The transistor was arranged as a low-side switch.

The load-current path was:

```text
Arduino 5 V
    |
328.4 Ω LED resistor
    |
Red LED
    |
S8050 collector
    |
S8050 emitter
    |
Arduino GND
```

The control-current path was:

```text
Arduino D8
    |
992 Ω base resistor
    |
S8050 base-emitter junction
    |
Arduino GND
```

### 2.3 Actual Breadboard Connections

| Component or connection | Breadboard locations |
|---|---|
| Transistor emitter | E35 |
| Transistor base | E36 |
| Transistor collector | E37 |
| Base resistor | A36–A40 |
| D8 bridge across trench | E40–F40 |
| Arduino D8 jumper | D8–J40 |
| Emitter return jumper | A35–A45 |
| Ground bridge across trench | E45–F45 |
| Arduino ground jumper | GND–J45 |
| LED series resistor | H28–H31 |
| Red LED anode | J31 |
| Red LED cathode | J33 |
| LED cathode-to-collector connection | F33–F37 |
| Collector bridge across trench | D37–J37 |
| Arduino supply jumper | 5V–J28 |

The collector bridge was physically installed at **D37–J37**, rather than E37–J37. Both configurations would connect the same corresponding breadboard row groups; D37–J37 was the actual tested arrangement.

---

## 3. Measurement Methodology

### 3.1 Unpowered Measurements

Before the Arduino was connected to USB, the DMM was used to verify:

1. Transistor junction conduction and reverse blocking.
2. Individual resistor values.
3. Emitter-to-ground continuity.
4. Collector-to-LED cathode continuity.
5. Base-control path continuity.
6. Absence of an indicated direct supply-to-ground short.

Resistance and diode-test measurements were performed with USB power disconnected.

### 3.2 Powered Measurements

After the circuit passed its unpowered inspection, Arduino USB power was connected and the control sketch was uploaded.

The program alternated D8 HIGH and LOW approximately every three seconds.

For each measurement, the DMM was set to DC voltage mode and the readings were observed over multiple switching cycles.

Measurements were taken sequentially, rather than simultaneously.

Accordingly, the numerical results may reflect small changes in the supply, switching timing, component temperature, meter update intervals, and probe contact.

### 3.3 Derived Quantities

Currents were determined indirectly using voltage measurements across known resistors.

Base current:

I_B = V_RB / R_B

Collector current:

I_C ≈ I_LED = V_RL / R_L

Power was derived from measured voltages and these calculated currents.

The DMM was not inserted in series as an ammeter during the powered experiment.

---

## 4. Component Resistance Measurements

The base and LED resistors were measured before construction.

| Component | Nominal resistance | Measured resistance |
|---|---:|---:|
| Base resistor, R_B | 1,000 Ω | 992 Ω |
| LED resistor, R_L | 330 Ω | 328.4 Ω |

The measured values were used throughout the experimental calculations.

### 4.1 Base Resistor Deviation

Deviation from nominal:

(992 − 1000) / 1000 × 100

**Base resistor deviation: −0.80%**

### 4.2 LED Resistor Deviation

Deviation from nominal:

(328.4 − 330) / 330 × 100

**LED resistor deviation: approximately −0.485%**

Neither deviation represents an unexpected result for an ordinary fixed resistor.

---

## 5. S8050 Junction Verification

The transistor was tested outside the breadboard before installation.

The flat marked face was oriented toward the observer with the three leads pointing downward.

### 5.1 Diode-Test Results

| Red probe | Black probe | Measured |
|---|---|---:|
| Middle lead | Left lead | 0.634 V |
| Middle lead | Right lead | 0.634 V |
| Left lead | Middle lead | OL |
| Right lead | Middle lead | OL |

These readings are consistent with two forward-biased silicon junctions sharing a common middle base terminal.

The reverse tests showed blocking behavior at the DMM's test conditions.

### 5.2 Interpretation

The diode tests supported the following conclusions:

- The device behaves consistently with an NPN BJT.
- The middle lead is the base.
- Both base junctions conduct in the expected forward direction.
- Both junctions block under the tested reverse polarity.

The diode-test readings alone did **not** establish which outer lead was the emitter and which was the collector.

The working outer-terminal assignment was based on the referenced S8050 package orientation and was supported by successful low-current switching behavior.

---

## 6. Unpowered Continuity Verification

### 6.1 Emitter and Collector Connections

| Test | Probe locations | Reading |
|---|---|---:|
| Emitter-to-ground path | A35–J45 | 0.4 Ω |
| Collector-to-LED cathode path | D37–J33 | 0.6 Ω |

Both readings were consistent with low-resistance jumper and breadboard connections.

### 6.2 Base-Control Path Troubleshooting Measurements

The initial end-to-end base-control resistance was unexpectedly high.

| Measurement | Probe locations | Reading |
|---|---|---:|
| Initial complete control path | J40–D36 | 19.34 kΩ |
| Resistor directly | Exposed resistor leads at A36 and A40 | 992 Ω |
| Center-trench bridge | E40–F40 | 0.2 Ω |
| Resistor input-side connection | J40–A40 | 0.0 Ω |
| Resistor base-side connection | A36–D36 | 0.2 Ω |
| Repeated complete control path | J40–D36 | 993 Ω |

The final 993 Ω reading agreed closely with the independently measured 992 Ω resistor value.

No wiring correction was required.

An intermittent probe or contact issue was a plausible explanation for the original discrepancy, but the precise cause was not established.

The circuit remained unpowered until the complete base-control path was verified.

### 6.3 Supply-to-Ground Check

| Test | Probe locations | Observation |
|---|---|---|
| Supply-to-ground resistance | J28–J45 | OL, stable |

The stable OL reading provided no indication of a direct low-resistance short between the intended supply and ground nodes.

This check was a preliminary safety verification, not proof that every possible wiring fault was absent.

---

## 7. Arduino Switching Verification

The Arduino program configured D8 as a digital output, initialized it LOW, and toggled its state approximately every 3,000 milliseconds.

### 7.1 Expected Behavior

| D8 state | Intended transistor behavior | Intended LED state |
|---|---|---|
| LOW | Cutoff | OFF |
| HIGH | Saturation | ON |

### 7.2 Observed Behavior

The sketch uploaded successfully.

The Serial Monitor showed alternating D8 HIGH and LOW messages at 9600 baud.

The LED repeatedly illuminated during HIGH intervals and extinguished during LOW intervals.

There were no reported abnormal heating conditions or unexpected USB disconnections.

The observed switching behavior agreed with the intended control logic.

### 7.3 Evidence

The final recorded demonstration shows at least three complete ON/OFF cycles, with the red LED and Serial Monitor readable.

Video:

[transistor-switching-demo.mp4](demo/transistor-switching-demo.mp4)

The MP4 file was confirmed to play correctly.

---

## 8. Powered Voltage Measurements

The following table contains the primary directly measured operating values.

| Quantity | D8 LOW / LED OFF | D8 HIGH / LED ON |
|---|---:|---:|
| Supply voltage, V_S | 4.460 V | 4.440 V |
| Base-emitter voltage, V_BE | 0.003 V | 0.759 V |
| Collector-emitter voltage, V_CE | 3.021 V | 0.008 V |
| Base-resistor voltage, V_RB | 0.000 V | 3.579 V |
| LED-resistor voltage, V_RL | 0.000 V | 2.480 V |
| LED voltage, V_LED | 0.0017 V | 1.950 V |

### 8.1 Probe Locations

| Voltage | Positive probe | Negative probe |
|---|---|---|
| Supply voltage | J28 | J45 |
| Base-emitter voltage | D36 | D35 |
| Collector-emitter voltage | D37 | D35 |
| Base resistor | J40 | D36 |
| LED resistor | J28 | J31 |
| LED | J31 | J33 |

All powered measurements used DC voltage mode.

### 8.2 Supply Change Under Load

Measured supply voltage with the LED OFF:

V_S,OFF = 4.460 V

Measured supply voltage with the LED ON:

V_S,ON = 4.440 V

Change:

ΔV_S = 4.440 − 4.460

**Supply change: −0.020 V, or −20 mV**

This change is consistent with a small additional load on the Arduino USB-derived supply, although the measurement alone does not establish the exact internal source of the voltage difference.

---

## 9. Base Current Calculation

The measured ON-state base resistor voltage was:

V_RB = 3.579 V

The measured base resistance was:

R_B = 992 Ω

Applying Ohm's Law:

I_B = V_RB / R_B

I_B = 3.579 / 992

I_B ≈ 0.003608 A

**Experimental base current: 3.608 mA**

For the LOW state:

V_RB = 0.000 V

The corresponding resistor-derived base current is approximately:

**I_B,OFF ≈ 0 mA**

### 9.1 Predicted vs. Experimental Base Current

Predicted:

I_B,predicted = (4.24 − 0.70) / 992

**I_B,predicted ≈ 3.57 mA**

Measured-derived:

**I_B,experimental ≈ 3.608 mA**

Difference relative to the unrounded prediction:

(3.608 − 3.569) / 3.569 × 100

**Approximately +1.1%**

The close agreement indicates that the base-resistor calculation was a reasonable approximation for the actual circuit.

### 9.2 Inferred D8 HIGH Voltage

Because the base resistor and base-emitter junction are in series, the D8 HIGH voltage may be estimated from the recorded values:

V_D8,HIGH ≈ V_RB + V_BE

V_D8,HIGH ≈ 3.579 + 0.759

**Inferred D8 HIGH voltage: 4.338 V**

This value was calculated from two measurements, not measured directly at D8.

It differs from the earlier 4.24 V historical design assumption.

Because the values were obtained sequentially, the calculation is an approximate consistency check rather than a simultaneous voltage measurement.

---

## 10. Collector and LED Current Calculation

The measured voltage across the LED resistor in the ON state was:

V_RL = 2.480 V

The measured resistor value was:

R_L = 328.4 Ω

Applying Ohm's Law:

I_LED = V_RL / R_L

I_LED = 2.480 / 328.4

I_LED ≈ 0.007552 A

**Experimental LED current: 7.552 mA**

The LED resistor, LED, and transistor collector form a series branch.

Therefore:

**Experimental collector current: approximately 7.552 mA**

For the OFF state:

V_RL = 0.000 V

Accordingly, the resistor-derived current was approximately:

**I_C,OFF ≈ 0 mA**

This does not rule out microscopic leakage or meter-induced currents below the resolution implied by the reported voltage measurement.

### 10.1 Predicted vs. Experimental Collector Current

Predicted:

I_C,predicted = (4.46 − 2.00 − 0.20) / 328.4

**I_C,predicted ≈ 6.88 mA**

Experimental:

**I_C,experimental ≈ 7.552 mA**

Relative difference:

(7.552 − 6.882) / 6.882 × 100

**Approximately +9.7%**

The higher experimental current is consistent with the transistor's lower measured ON-state voltage, the LED's measured forward voltage, and small differences in the supply voltage.

The difference is not evidence of uncontrolled transistor current amplification: the load branch remains constrained by its supply voltage and resistor.

---

## 11. Forced Current Gain

Forced current gain is defined by the ratio of collector current to base current under the actual operating conditions.

β_forced = I_C / I_B

Using the indirectly derived currents:

β_forced = 7.552 / 3.608

**Experimental forced beta: approximately 2.09**

### 11.1 Interpretation

The collector current is approximately 2.09 times the base current.

This is not the transistor's nominal forward-active current gain, h_FE.

In this saturated switching application, the collector current is determined primarily by the external LED load circuit.

The relatively low forced beta indicates substantial base drive for the small collector load.

Combined with the measured 8 mV collector-emitter voltage, the result strongly supports saturation under the experimental conditions.

### 11.2 Design Implication

The 992 Ω base resistor supplies approximately 3.608 mA.

A larger base resistor might reduce this control current while allowing the transistor to remain saturated for the same LED load.

However, the resulting collector current and saturation voltage would require experimental verification or appropriately conservative datasheet-based design.

Nominal h_FE alone does not guarantee saturation.

---

## 12. Collector-Emitter Voltage Analysis

### 12.1 ON-State Measurement

Measured:

**V_CE,ON = 0.008 V**

The initial design assumption was:

V_CE(sat),assumed = 0.20 V

The measured value was substantially smaller than the assumed conservative saturation drop.

This supports the conclusion that the transistor was operating in a strongly driven saturated switching condition.

The 8 mV reading should be interpreted within the resolution and accuracy limits of the DMM.

It should not be treated as a universal S8050 saturation-voltage specification.

### 12.2 OFF-State Measurement

Measured:

**V_CE,OFF = 3.021 V**

Measured supply:

V_S,OFF = 4.460 V

The simplified prediction had assumed that the collector would rise approximately to the supply voltage.

Difference:

4.460 − 3.021 = 1.439 V

The observed result requires consideration of the actual collector load and the measurement instrument.

The collector is connected to the positive supply through the LED and its resistor, not through a purely resistive pull-up.

The DMM itself can provide a small current path between the collector and emitter.

The LED's nonlinear voltage-current characteristic may then account for a significant portion of the remaining voltage.

### 12.3 Illustrative Meter-Loading Calculation

Assume, solely for illustration, that the DMM has a 10 MΩ input resistance.

I_DMM = 3.021 / 10,000,000

I_DMM ≈ 0.0000003021 A

**Illustrative DMM current: approximately 0.302 µA**

This magnitude is small enough to be compatible with an LED appearing dark.

The input resistance of the specific DMM was not independently verified, so this is not a measured current.

The actual contribution from leakage, parasitic paths, and instrument characteristics was not separately quantified.

---

## 13. Kirchhoff's Voltage Law Verification

### 13.1 ON-State Load Loop

Kirchhoff's Voltage Law requires that the sum of voltage drops around the closed load loop equal the supplied voltage.

V_S = V_RL + V_LED + V_CE

Measured supply voltage:

V_S = 4.440 V

Measured drops:

V_RL = 2.480 V

V_LED = 1.950 V

V_CE = 0.008 V

Sum of measured drops:

2.480 + 1.950 + 0.008 = 4.438 V

Residual:

4.440 − 4.438 = 0.002 V

**KVL residual: +2 mV**

### 13.2 Relative Residual

Relative residual:

(0.002 / 4.440) × 100

**KVL residual relative to supply: approximately 0.045%**

This is close agreement between the independently recorded voltage measurements.

The residual should not be interpreted as an instrument accuracy specification because the readings were collected sequentially.

### 13.3 LED Voltage Derived from KVL

Rearranging:

V_LED = V_S − V_RL − V_CE

Substituting:

V_LED = 4.440 − 2.480 − 0.008

**KVL-derived LED voltage: 1.952 V**

Directly measured:

**V_LED,measured = 1.950 V**

Difference:

1.952 − 1.950 = 0.002 V

**Agreement within 2 mV**

This provides an independent consistency check on the load-branch measurements.

---

## 14. Power Dissipation Calculations

### 14.1 LED Resistor

P_RL = V_RL² / R_L

P_RL = 2.480² / 328.4

P_RL ≈ 0.01873 W

**LED resistor dissipation: 18.73 mW**

If the component is rated for 0.25 W, this represents approximately 7.49% of its rating.

The actual installed resistor rating was not independently documented.

### 14.2 Base Resistor

P_RB = V_RB² / R_B

P_RB = 3.579² / 992

P_RB ≈ 0.01291 W

**Base resistor dissipation: 12.91 mW**

For a hypothetical 0.25 W resistor, this is approximately 5.16% of rated power.

### 14.3 Transistor Collector-Emitter Conduction

P_CE = V_CE × I_C

P_CE = 0.008 × 0.007552

P_CE ≈ 0.0000604 W

**Collector-emitter power contribution: 0.0604 mW**

### 14.4 Transistor Base-Emitter Input Power

P_BE = V_BE × I_B

P_BE = 0.759 × 0.003608

P_BE ≈ 0.002739 W

**Base-emitter power contribution: approximately 2.74 mW**

### 14.5 Total Approximate Transistor Power

For the steady ON state, the total transistor terminal power can be approximated as:

P_BJT ≈ P_CE + P_BE

P_BJT ≈ 0.0604 + 2.739 mW

**Estimated ON-state transistor dissipation: approximately 2.80 mW**

This includes both collector-emitter and base-emitter contributions.

At the experiment's low switching frequency, switching losses are expected to be small, but they were not measured.

### 14.6 Power Summary

| Component or contribution | Experimental estimate |
|---|---:|
| Base resistor | 12.91 mW |
| LED resistor | 18.73 mW |
| Transistor collector-emitter contribution | 0.0604 mW |
| Transistor base-emitter contribution | 2.74 mW |
| Total transistor, steady ON state | 2.80 mW |

These results are based on measured voltage drops and indirectly calculated currents.

They are not direct calorimetric or thermal measurements.

---

## 15. Predicted vs. Experimental Results

| Parameter | Predicted | Experimental | Interpretation |
|---|---:|---:|---|
| Supply voltage, ON | 4.46 V assumed | 4.44 V | Slightly lower |
| Base-emitter voltage, ON | 0.70 V | 0.759 V | Higher than approximation |
| Base current | 3.57 mA | 3.608 mA | Close agreement |
| Collector current | 6.88 mA | 7.552 mA | Approximately 9.7% higher |
| Forced beta | 1.93 | 2.09 | Consistent with substantial base drive |
| Collector-emitter voltage, ON | 0.20 V | 0.008 V | Lower than conservative estimate |
| Collector-emitter voltage, OFF | Approximately 4.46 V, idealized | 3.021 V | Meter loading and nonlinear LED path considered |
| LED forward voltage, ON | 2.00 V | 1.950 V | Close agreement |
| Base-resistor voltage, ON | 3.54 V | 3.579 V | Close agreement |
| LED-resistor voltage, ON | 2.26 V | 2.480 V | Higher than prediction |
| Base-resistor power | 12.63 mW | 12.91 mW | Close agreement |
| LED-resistor power | 15.55 mW | 18.73 mW | Reflects greater actual current |
| Collector-emitter power | 1.38 mW | 0.0604 mW | Much lower voltage drop |
| Total transistor ON-state power | 3.87 mW | 2.80 mW | Lower than predicted |
| Load-loop KVL residual | 0 V | +2 mV | Close agreement |

### 15.1 Interpretation of Differences

The simplified design model used assumed transistor and LED voltage drops.

In the actual circuit:

- The USB-derived supply voltage was slightly lower during LED conduction.
- The LED forward voltage was approximately 1.95 V.
- The transistor's collector-emitter voltage was only 8 mV in the ON state.
- The base-emitter voltage was approximately 0.759 V.

These differences explain the deviation between predicted and experimental current.

The results reinforce that semiconductor voltage drops depend on operating current, device characteristics, and circuit conditions.

---

## 16. Measurement Uncertainty and Limitations

Several factors may affect the measured and calculated results.

### 16.1 Instrument Resolution and Accuracy

The DMM has finite display resolution, input impedance, and measurement accuracy.

A reported value such as 0.008 V is a displayed measurement and does not establish that the true voltage is known with zero uncertainty.

### 16.2 Probe and Contact Resistance

Breadboard contacts, jumpers, and probe pressure introduce small resistances.

These effects are particularly noticeable in low-resistance continuity measurements.

### 16.3 Sequential Measurements

Voltage readings across different circuit components were acquired separately.

The Arduino supply and operating conditions were assumed sufficiently stable for KVL comparison, but the readings were not simultaneous.

### 16.4 Meter Loading

The DMM is not an ideal infinite-impedance voltmeter.

Its finite input resistance can influence the collector voltage, especially when the transistor is OFF and the upstream path contains a nonlinear LED.

### 16.5 Semiconductor Variation

The S8050's base-emitter voltage, saturation voltage, and current gain depend on operating conditions and manufacturing variation.

The LED forward voltage also depends on current and temperature.

### 16.6 Indirect Current Determination

Collector and base currents were derived from resistor voltage measurements.

The uncertainty in each current estimate depends on both voltage-measurement accuracy and resistor resistance uncertainty.

### 16.7 Transistor Pin Assignment

The diode tests identified the middle terminal as the base.

The emitter-collector assignment relied on package reference information and was supported by observed operation, but it was not established through a separate transistor-parameter measurement.

---

## 17. Experimental Conclusions

Lab 7 successfully demonstrated Arduino-controlled transistor switching using an S8050 NPN BJT.

The circuit passed its unpowered junction, continuity, and short-circuit inspections before receiving USB power.

The Arduino program repeatedly switched the red LED ON and OFF at approximately three-second intervals.

Powered measurements demonstrated:

- Base-emitter forward bias during the ON state.
- Very low collector-emitter voltage during saturation.
- Near-zero resistor current during the OFF state, within the measurement resolution reported.
- Approximately 3.608 mA of base current.
- Approximately 7.552 mA of collector current.
- Forced current gain of approximately 2.09.
- A 2 mV residual in the ON-state KVL load-loop calculation.

The unexpected initial base-control resistance was resolved through progressive continuity testing without changing the wiring.

The lower-than-expected OFF-state collector voltage demonstrated why real semiconductor networks and measuring instruments may behave differently from simplified circuit models.

The experiment establishes a quantitative foundation for future work involving transistor driver optimization, relay-coil switching, inductive-load protection, and actuator control.

---

## 18. Supporting Files

- [Lab 7 overview](README.md)
- [Theoretical predictions](predictions.md)
- [Troubleshooting record](troubleshooting.md)
- [Safety procedures](safety.md)
- [Arduino source code](transistor_switching.ino)
- [Switching demonstration](demo/transistor-switching-demo.mp4)

The pre-power circuit photograph is stored in `photos/` and will be linked by its verified filename during the final portfolio audit.