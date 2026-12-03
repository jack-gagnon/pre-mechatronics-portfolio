# Lab 7 — Troubleshooting and Fault Investigation

**Course:** Mechatronics Preparatory Course  
**Week:** 4 — Transistors, Relays, and Actuator Control  
**Experiment:** Arduino-Controlled S8050 NPN Transistor Switching  
**Date:** December 3, 2026  
**Document:** Troubleshooting and Diagnostic Record  
**Status:** Investigations completed

---

## 1. Purpose

This document records the troubleshooting and diagnostic investigations performed during Lab 7.

The experiment involved an Arduino Uno controlling a red LED through an S8050 NPN transistor configured as a low-side electronic switch.

Two unexpected measurements required additional investigation:

1. An initially excessive resistance across the transistor's base-control path.
2. An OFF-state collector-emitter voltage below the simplified theoretical prediction.

The purpose of this record is to explain what was observed, how the circuit was investigated, which explanations were supported by the evidence, and which uncertainties remain.

The investigative approach emphasized safe, systematic electrical testing rather than assuming a component was defective or changing wiring without establishing the source of the discrepancy.

---

## 2. Circuit Background

The experiment used two primary current paths.

### 2.1 Base-Control Path

```text
Arduino D8
    |
J40
    |
E40–F40 trench bridge
    |
A40
    |
992 Ω base resistor
    |
A36 / D36 / E36
    |
S8050 base-emitter junction
    |
Arduino GND
```

### 2.2 Collector Load Path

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

The transistor was installed with its emitter at E35, base at E36, and collector at E37, using the documented working pin arrangement for the S8050 package.

The middle base terminal was also supported by independent diode-test measurements.

All circuit modifications and resistance measurements were performed with Arduino USB power disconnected.

---

## 3. Investigation A — Unexpected Base-Control Resistance

### 3.1 Expected Behavior

The transistor base was connected to Arduino D8 through a measured 992 Ω resistor.

The expected resistance between the D8-side breadboard node J40 and the transistor base node D36 was therefore approximately:

R_expected ≈ 992 Ω

Small additional resistance could arise from jumper wires, breadboard contacts, and DMM probe resistance.

A reading close to 1 kΩ would indicate that the intended series base resistor was connected correctly.

### 3.2 Initial Observation

During the initial unpowered continuity verification, the DMM displayed:

**J40 → D36: 19.34 kΩ**

This value was much larger than the expected 992 Ω.

The measurement therefore suggested a possible connection problem in the base-drive path.

Potential causes included:

- An incorrectly placed jumper.
- A poorly seated resistor lead.
- A discontinuity across the breadboard center trench.
- An intermittent breadboard contact.
- An unstable DMM probe connection.
- An unintended alternate measurement path.

The reading alone was insufficient to identify which explanation was correct.

### 3.3 Safety Response

The Arduino remained disconnected from USB.

No powered testing was attempted while the base-control path remained unverified.

The circuit was left assembled so that each connection could be investigated without introducing additional variables.

### 3.4 Diagnostic Strategy

The base-control path was divided into smaller electrical segments.

Each segment was tested individually using the DMM in resistance mode.

The investigation progressed from the resistor itself to the jumper connections and breadboard contact points.

This allowed the suspected path to be evaluated without replacing components unnecessarily.

---

## 4. Diagnostic Test A1 — Direct Resistor Measurement

### Test Objective

Determine whether the installed base resistor had the expected resistance independently of the surrounding jumpers and breadboard connections.

### Procedure

With USB disconnected, the DMM probes were placed directly on the exposed metal resistor leads at A36 and A40.

### Result

**Measured resistance: 992 Ω**

### Interpretation

The resistor had the expected value.

This result provided no evidence that an incorrect resistor value or failed resistor was responsible for the original 19.34 kΩ measurement.

The investigation therefore continued to the connections surrounding the resistor.

---

## 5. Diagnostic Test A2 — Center-Trench Jumper

### Test Objective

Verify continuity across the center trench between the left and right breadboard halves.

### Procedure

The DMM probes were placed on E40 and F40, the two ends of the installed center-trench jumper connection.

### Result

**Measured resistance: 0.2 Ω**

### Interpretation

The low resistance confirmed continuity between the two sides of row 40.

The center-trench jumper was functioning at the time of measurement.

No replacement or repositioning was required.

---

## 6. Diagnostic Test A3 — Base-Resistor Input Connection

### Test Objective

Check continuity from the Arduino D8-side node to the input terminal of the base resistor.

### Procedure

The DMM probes were placed between:

- J40, the Arduino D8-side connection.
- The exposed resistor lead at A40.

### Result

**Measured resistance: 0.0 Ω**

### Interpretation

The measurement confirmed a low-resistance connection between the control-input node and the resistor input.

The result was consistent with the intended electrical path:

J40 → F40 → E40 → A40

This segment did not exhibit the unexpectedly high resistance during the test.

---

## 7. Diagnostic Test A4 — Base-Resistor Output Connection

### Test Objective

Check continuity between the resistor's base-side terminal and the transistor's base row.

### Procedure

The DMM probes were placed between:

- The resistor lead at A36.
- Breadboard hole D36, on the transistor base row.

### Result

**Measured resistance: 0.2 Ω**

### Interpretation

The measurement confirmed a low-resistance connection between the resistor output and the transistor base row.

This result was consistent with correct placement of the resistor and transistor base in electrically common row-36 contacts.

---

## 8. Diagnostic Test A5 — Complete Base-Control Path Recheck

### Test Objective

Determine whether the unexpected end-to-end resistance remained present after the individual segments had been verified.

### Procedure

With the original wiring still installed and USB disconnected, the DMM probes were again placed between J40 and D36.

Stable contact was maintained while observing the reading.

### Result

**Measured resistance: 993 Ω**

### Comparison

| Measurement | Initial | Repeated |
|---|---:|---:|
| J40 → D36 | 19.34 kΩ | 993 Ω |
| Expected | ~992 Ω | ~992 Ω |

The repeated reading differed from the directly measured resistor value by only 1 Ω.

### Interpretation

The complete base-control path was functioning as intended when retested.

Every individual segment had also passed its continuity verification.

No wiring changes were made during the investigation.

The original anomalous measurement was not reproduced.

---

## 9. Investigation A — Final Assessment

### Confirmed Findings

- The base resistor measured 992 Ω.
- The center-trench jumper measured 0.2 Ω.
- The input-side connection measured 0.0 Ω.
- The base-side connection measured 0.2 Ω.
- The final complete base-control path measured 993 Ω.
- The Arduino remained unpowered throughout the troubleshooting sequence.
- No component replacement or wiring correction was required.

### Possible Explanation

An intermittent or imperfect probe contact may have contributed to the initial high reading.

Other temporary contact or measurement-path effects cannot be conclusively excluded.

### Root-Cause Status

**Exact root cause: Not confirmed.**

The investigation established that the intended circuit path was continuous before power-up, but it did not determine why the original 19.34 kΩ reading occurred.

### Engineering Lesson

A single unexpected measurement should not immediately be treated as proof of a failed component.

By dividing the circuit into smaller segments, it was possible to establish the condition of each connection and verify the complete path before energizing the circuit.

---

## 10. Investigation B — Unexpected OFF-State Collector Voltage

### 10.1 Expected Behavior

The simplified cutoff model treated the transistor as an open switch.

In a circuit with a conventional resistor pull-up, the collector voltage would be expected to approach the positive supply voltage when the transistor was OFF.

The initial theoretical estimate was:

V_CE,OFF ≈ V_CC ≈ 4.46 V

However, the Lab 7 collector was connected to the supply through a resistor and a red LED, rather than through a resistor alone.

This distinction affects the expected measurement.

### 10.2 Actual Observation

During powered testing:

| Quantity | Measured |
|---|---:|
| Supply voltage, LED OFF | 4.460 V |
| Collector-emitter voltage, LED OFF | 3.021 V |
| LED resistor voltage, LED OFF | 0.000 V |
| LED voltage, LED OFF | 0.0017 V |
| Base-emitter voltage, LED OFF | 0.003 V |
| LED visible state | OFF |

The measured collector-emitter voltage was approximately 1.439 V below the supply voltage.

The reading did not agree with the original simplified expectation of a collector voltage near the supply rail.

### 10.3 Initial Concern

A collector voltage significantly below the supply voltage might suggest that the transistor was not fully switched OFF or that an unintended path was influencing the node.

However, several observations argued against a substantial unwanted load current:

- The LED was visibly OFF.
- The measured voltage across its series resistor was 0.000 V at the displayed resolution.
- The base-emitter voltage was approximately 0.003 V.
- The transistor switched normally when D8 became HIGH.
- The LED load behaved as expected over repeated switching cycles.

These observations supported further consideration of the measurement circuit rather than immediate rewiring.

---

## 11. Investigation B — Instrument Loading and LED Characteristics

### 11.1 Finite DMM Input Resistance

A real voltmeter does not have infinite input resistance.

When connected between the transistor collector and emitter, the DMM becomes an additional electrical path.

The meter can draw a very small current from the supply through the LED and series resistor.

Even a tiny current may establish a measurable voltage at the collector node.

### 11.2 Nonlinear LED Behavior

An LED is a semiconductor diode with a nonlinear current-voltage characteristic.

Its forward voltage changes with current.

At very small currents, the LED may sustain a substantial forward voltage while producing no visible illumination.

Consequently, the collector voltage is not determined by a conventional fixed-resistance voltage divider alone.

### 11.3 Illustrative Meter Current

Assuming a hypothetical DMM input resistance of 10 MΩ:

I_DMM = V_CE / R_DMM

I_DMM = 3.021 / 10,000,000

I_DMM ≈ 0.302 µA

This is an illustrative estimate only.

The actual DMM input impedance was not established independently during Lab 7.

### 11.4 Voltage Remaining Across the Upstream Path

Using the measured supply and collector voltages:

V_upstream = V_CC − V_CE

V_upstream = 4.460 − 3.021

**V_upstream = 1.439 V**

At a sufficiently small current, the voltage drop across the 328.4 Ω resistor would be negligible compared with the LED's voltage drop.

Therefore, the observed collector voltage is compatible with the LED sustaining much of this 1.439 V difference at an extremely small meter-induced current.

### 11.5 Interpretation

The DMM loading explanation is physically plausible and consistent with the observed OFF-state behavior.

However, the experiment did not independently measure:

- The DMM input impedance under the specific measurement conditions.
- Transistor leakage current.
- LED forward current in the OFF state at microampere resolution.
- Other possible parasitic conduction paths.

The instrument-loading explanation should therefore be described as **consistent with the evidence**, not as an experimentally isolated root cause.

---

## 12. Investigation B — Final Assessment

### Confirmed Findings

- The LED was visibly OFF during the LOW state.
- The transistor base-emitter voltage was approximately zero.
- The measured voltage across the LED resistor was zero at the reported resolution.
- The collector-emitter voltage was 3.021 V.
- The Arduino supply voltage was 4.460 V.
- The circuit continued to switch reliably between OFF and ON.

### Supported Explanation

The combination of finite DMM input resistance and the LED's nonlinear current-voltage behavior can account for a collector voltage below the positive supply rail.

### Root-Cause Status

**Likely measurement-loading effect; not independently isolated.**

No circuit correction was made because the collected evidence did not demonstrate a harmful fault.

### Engineering Lesson

An open transistor does not guarantee that every point in a semiconductor load circuit will measure the full supply voltage.

The instrument, circuit topology, and nonlinear components must all be considered when interpreting unexpected node voltages.

---

## 13. Additional Verification — Transistor Saturation

The measured ON-state collector-emitter voltage was:

**V_CE,ON = 0.008 V**

The base-emitter voltage was:

**V_BE,ON = 0.759 V**

The indirectly calculated currents were:

- Base current: approximately 3.608 mA.
- Collector current: approximately 7.552 mA.

The resulting forced beta was approximately 2.09.

These measurements strongly supported saturation during the ON state.

No abnormal heating, unstable switching, or unexpected USB disconnection was reported.

The very low measured saturation voltage was treated as a result specific to the test conditions and DMM resolution, rather than as a guaranteed characteristic of every S8050 device.

---

## 14. Diagnostic Summary

| Issue or test | Observation | Resolution or conclusion |
|---|---|---|
| Base resistor value | 992 Ω | Correct component |
| Initial control-path resistance | 19.34 kΩ | Unexpected; investigated |
| Trench jumper | 0.2 Ω | Continuity confirmed |
| Control-input connection | 0.0 Ω | Continuity confirmed |
| Base-side connection | 0.2 Ω | Continuity confirmed |
| Final control-path resistance | 993 Ω | Correct path verified |
| Base-control discrepancy cause | Not established | Possible temporary probe/contact issue |
| Emitter-to-ground path | 0.4 Ω | Continuity confirmed |
| Collector-to-LED cathode path | 0.6 Ω | Continuity confirmed |
| Supply-to-ground resistance | Stable OL | No indicated direct short |
| OFF-state collector voltage | 3.021 V | Consistent with nonlinear load and meter loading |
| ON-state collector voltage | 0.008 V | Strong evidence of saturation |
| LED switching | Normal | Functional verification passed |
| Abnormal heating or USB issues | None reported | No abnormality observed |

---

## 15. Fault-Isolation Methodology

The troubleshooting sequence demonstrated a repeatable diagnostic approach:

1. **Identify the discrepancy.** Compare the measured result with the expected circuit behavior.
2. **Keep the circuit safe.** Do not energize a circuit with an unresolved suspected wiring fault.
3. **Divide the problem.** Identify individual components and connection segments.
4. **Test one segment at a time.** Use appropriate instrument settings and known reference points.
5. **Record every result.** Preserve both the anomalous and subsequent measurements.
6. **Avoid unnecessary changes.** Replacing or moving components can introduce additional variables.
7. **Retest the complete path.** Confirm that the original functional requirement is satisfied.
8. **State uncertainty accurately.** Distinguish confirmed causes from plausible explanations.
9. **Proceed only after verification.** Resume powered testing when the circuit passes its safety checks.

This methodology is directly relevant to troubleshooting control circuits, sensor interfaces, transistor drivers, relay circuits, and other mechatronic systems.

---

## 16. Preventive Practices for Future Laboratories

The following practices will be retained:

- Verify the physical pin assignment of semiconductor devices before installation.
- Measure resistor values independently before construction.
- Inspect breadboard row and center-trench connectivity.
- Use steady probe contact and repeat anomalous readings.
- Record readings that disagree with predictions rather than discarding them.
- Investigate individual circuit segments before replacing components.
- Keep the Arduino disconnected during resistance and continuity measurements.
- Perform a supply-to-ground short-circuit check before power-up.
- Consider voltmeter input impedance when measuring high-impedance circuit nodes.
- Distinguish visible LED behavior from quantified electrical current.
- Use actual measured values when refining theoretical calculations.
- Capture circuit photographs before wiring changes or dismantling.

---

## 17. Conclusions

Lab 7 included two useful diagnostic investigations.

The first involved an unexpected 19.34 kΩ measurement across a base-control path that should have contained approximately 992 Ω.

Systematic unpowered testing established that the resistor, center-trench jumper, input-side connection, and base-side connection were functioning correctly.

A repeated end-to-end test measured 993 Ω, confirming the intended path.

The original cause was not established, and no wiring change was required.

The second investigation involved an OFF-state collector-emitter voltage of 3.021 V, lower than the original 4.46 V idealized prediction.

The nonlinear LED load and finite DMM input resistance provided a plausible explanation consistent with the measurements.

The exact contribution of each possible current path was not independently established.

Together, these investigations reinforced an important engineering principle:

**Unexpected measurements should lead to systematic testing, evidence-based explanations, and clearly documented uncertainty—not unsupported conclusions.**

The completed circuit operated successfully and provided a foundation for more advanced transistor-driver and actuator-interface experiments.

---

## 18. Supporting Documentation

- [Lab overview](README.md)
- [Theoretical predictions](predictions.md)
- [Experimental measurements](measurements.md)
- [Safety assessment](safety.md)
- [Arduino source code](transistor_switching.ino)
- [Video demonstration](demo/transistor-switching-demo.mp4)