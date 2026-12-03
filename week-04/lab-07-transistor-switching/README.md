# Lab 7 — S8050 Transistor Switching

**Course:** Mechatronics Preparatory Course  
**Week:** 4 — Transistors, Relays, and Actuator Control  
**Experiment:** Lab 7 — Arduino-Controlled NPN Transistor Switch  
**Date:** December 3, 2026  
**Status:** Physical experiment and electrical verification completed

---

## 1. Overview

This laboratory investigates the operation of an S8050 NPN bipolar junction transistor (BJT) as a low-side electronic switch controlled by an Arduino Uno.

Unlike previous experiments in which an Arduino digital output directly powered an LED through a current-limiting resistor, this circuit uses the Arduino to supply base current to a transistor. The transistor controls current through a separate LED load branch.

The experiment investigates two primary transistor operating states:

- **Cutoff:** Insufficient base drive prevents significant collector current, leaving the LED OFF.
- **Saturation:** Sufficient base drive allows the transistor to conduct the current permitted by the external load circuit, turning the LED ON.

Experimental voltage measurements were used to determine base current, collector current, forced current gain, power dissipation, and agreement with Kirchhoff's Voltage Law.

The circuit was also examined for unexpected behavior, including an anomalous resistance measurement and the influence of digital multimeter input resistance on the collector voltage.

## 2. Learning Objectives

The objectives were to:

1. Identify the base, collector, and emitter terminals of an S8050 transistor.
2. Verify the transistor's semiconductor junction behavior using a digital multimeter.
3. Design and construct an NPN low-side switching circuit.
4. Use Arduino digital output D8 to control the transistor.
5. Measure transistor voltages in cutoff and saturation.
6. Determine base and collector currents using measured resistor voltage drops.
7. Calculate forced beta and transistor power dissipation.
8. Verify Kirchhoff's Voltage Law experimentally.
9. Investigate unexpected readings systematically.
10. Document the experiment through measurements, photographs, source code, and a video demonstration.

## 3. Equipment and Components

| Component | Specification / Purpose |
|---|---|
| Microcontroller | ELEGOO Arduino Uno |
| Breadboard | Standard solderless breadboard |
| Transistor | S8050 D331 NPN BJT |
| LED | Red, indicator load |
| Base resistor | 992 Ω, measured |
| LED resistor | 328.4 Ω, measured |
| Digital multimeter | DC voltage, resistance, and diode measurements |
| Jumper wires | Circuit interconnections |
| Power supply | Arduino USB connection |
| Development environment | Arduino IDE |
| Video processing | FFmpeg |

The available SRD-05VDC-SL-C relay was not connected during this experiment because its physical terminals were incompatible with the available breadboard and jumper connections.

The relay will require a suitable mechanically secure electrical interface before it can be incorporated into a future experiment.

## 4. Circuit Design

### 4.1 Operating Principle

The S8050 was configured as a low-side switch.

The LED load branch connected the Arduino 5 V supply through a current-limiting resistor and red LED to the transistor collector. The transistor emitter connected to Arduino ground.

Arduino D8 drove the transistor base through a separate resistor.

When D8 was LOW, the transistor was intended to enter cutoff and the LED remained OFF.

When D8 was HIGH, base current forward-biased the base-emitter junction, driving the transistor into saturation and allowing the LED to illuminate.

### 4.2 Circuit Connections

| Connection | Breadboard placement |
|---|---|
| S8050 emitter | E35 |
| S8050 base | E36 |
| S8050 collector | E37 |
| Base resistor, 992 Ω | A36–A40 |
| Base-control trench bridge | E40–F40 |
| Arduino D8 | J40 |
| Emitter ground jumper | A35–A45 |
| Ground trench bridge | E45–F45 |
| Arduino GND | J45 |
| LED resistor, 328.4 Ω | H28–H31 |
| LED anode | J31 |
| LED cathode | J33 |
| LED cathode-to-collector jumper | F33–F37 |
| Collector trench bridge | D37–J37 |
| Arduino 5 V | J28 |

The transistor was installed using the working emitter-base-collector pin assignment, viewed from the marked flat face with the leads pointing downward.

The middle terminal was independently identified as the base by diode-junction testing. The outer-terminal assignment was based on the applicable S8050 package reference and subsequently supported by successful low-current switching behavior.

### 4.3 Preliminary Design Assumptions

The initial calculations used:

| Parameter | Assumed value |
|---|---:|
| Supply voltage | 4.46 V |
| Arduino D8 HIGH voltage | 4.24 V |
| Base-emitter voltage | 0.70 V |
| LED forward voltage | 2.00 V |
| Collector-emitter saturation voltage | 0.20 V |

The measured resistance values were used for the refined predictions.

**Predicted base current:**

\( I_B = (4.24 - 0.70) / 992 = 3.57 \text{ mA} \)

**Predicted collector current:**

\( I_C = (4.46 - 2.00 - 0.20) / 328.4 = 6.88 \text{ mA} \)

**Predicted forced beta:**

\( \beta_{\text{forced}} = I_C / I_B \approx 1.93 \)

These values established a reference for comparison with experimental measurements.

## 5. Arduino Control Program

The Arduino sketch, `transistor_switching.ino`, configures digital pin D8 as an output and alternates its state every 3,000 milliseconds.

The output is initialized LOW before the pin is configured as an output.

During operation:

- D8 LOW commands the transistor OFF.
- D8 HIGH commands the transistor ON.
- The Serial Monitor reports the commanded state at 9600 baud.

The LED was observed alternating ON and OFF approximately every three seconds, consistent with the Serial Monitor output.

The Serial Monitor messages represent commanded states rather than independently sensed output conditions.

## 6. Unpowered Verification

Before connecting Arduino USB power, the transistor and circuit connections were tested.

### 6.1 Transistor Junction Verification

| Test | Measured result |
|---|---:|
| Base to left terminal, forward polarity | 0.634 V |
| Base to right terminal, forward polarity | 0.634 V |
| Left terminal to base, reverse polarity | OL |
| Right terminal to base, reverse polarity | OL |

These results were consistent with an NPN transistor having a middle base terminal and two diode-like semiconductor junctions.

The tests alone did not independently distinguish the collector from the emitter.

### 6.2 Circuit Continuity Verification

| Test | Measured resistance |
|---|---:|
| Emitter to ground, A35–J45 | 0.4 Ω |
| Collector to LED cathode, D37–J33 | 0.6 Ω |
| Base resistor, directly | 992 Ω |
| Center-trench jumper, E40–F40 | 0.2 Ω |
| Input-side connection, J40–A40 | 0.0 Ω |
| Base-side connection, A36–D36 | 0.2 Ω |
| Complete base-control path, final check | 993 Ω |
| Supply to ground, J28–J45 | OL, stable |

The supply-to-ground test found no indication of a direct short circuit.

An initial anomalous resistance measurement of 19.34 kΩ across the base-control path was investigated before power-up. The result is discussed in Section 10.

## 7. Experimental Measurements

After passing the unpowered inspection, the Arduino sketch was uploaded and the circuit was powered through USB.

The red LED alternated between ON and OFF, with no reported abnormal heating or unexpected USB disconnections.

### 7.1 Voltage Measurements

| Measurement | D8 LOW / LED OFF | D8 HIGH / LED ON |
|---|---:|---:|
| Arduino supply voltage | 4.460 V | 4.440 V |
| Base-emitter voltage | 0.003 V | 0.759 V |
| Collector-emitter voltage | 3.021 V | 0.008 V |
| Base resistor voltage | 0.000 V | 3.579 V |
| LED resistor voltage | 0.000 V | 2.480 V |
| LED voltage | 0.0017 V | 1.950 V |

These readings support successful switching between cutoff and saturation.

The supply voltage decreased by 20 mV when the LED was ON.

### 7.2 Experimental Base Current

The base current was calculated indirectly using the measured voltage across the 992 Ω resistor:

\( I_B = V_{R_B} / R_B \)

\( I_B = 3.579 / 992 \)

**Experimental base current: 3.608 mA**

### 7.3 Experimental Collector Current

The collector current was calculated indirectly from the measured voltage across the 328.4 Ω LED resistor:

\( I_C \approx I_{LED} = V_{R_L} / R_L \)

\( I_C = 2.480 / 328.4 \)

**Experimental collector current: 7.552 mA**

### 7.4 Forced Current Gain

Forced beta was calculated from the derived collector and base currents:

\( \beta_{\text{forced}} = I_C / I_B \)

\( \beta_{\text{forced}} = 7.552 / 3.608 \)

**Experimental forced beta: approximately 2.09**

This relatively low forced beta reflects substantial base drive relative to the load current and supports operation in saturation.

## 8. Kirchhoff's Voltage Law Verification

The ON-state load circuit contains the LED resistor, LED, and transistor collector-emitter path in series.

Applying Kirchhoff's Voltage Law:

\( V_S = V_R + V_{LED} + V_{CE} \)

Using the measured values:

\( 4.440 = 2.480 + 1.950 + 0.008 + \text{residual} \)

Therefore:

**KVL residual = +0.002 V**

The residual corresponds to approximately 0.045% of the measured supply voltage.

The calculated LED forward voltage was:

\( V_{LED} = 4.440 - 2.480 - 0.008 = 1.952 \text{ V} \)

Direct measurement produced:

**Measured LED forward voltage = 1.950 V**

The 2 mV difference indicates close agreement between the KVL-derived voltage and direct measurement.

Measurements were recorded sequentially, rather than simultaneously, so small variations in supply voltage, meter resolution, and operating conditions may contribute to the residual.

## 9. Power Analysis

Power quantities were calculated using measured voltages and indirectly derived currents.

| Quantity | Calculated result |
|---|---:|
| LED resistor power | 18.73 mW |
| Base resistor power | 12.91 mW |
| Collector-emitter conduction power | 0.0604 mW |
| Base-emitter input power | 2.74 mW |
| Total estimated transistor ON-state power | 2.80 mW |

The transistor's collector-emitter conduction power was calculated as:

\( P_{CE} = V_{CE} I_C \)

\( P_{CE} = 0.008 \times 0.007552 \)

\( P_{CE} \approx 0.0604 \text{ mW} \)

Including the base-emitter input contribution:

\( P_{\text{BJT}} \approx V_{CE} I_C + V_{BE} I_B \)

\( P_{\text{BJT}} \approx 0.0604 + 2.74 = 2.80 \text{ mW} \)

This low dissipation is consistent with the small experimental load. It is not a substitute for checking transistor ratings under higher-current conditions.

## 10. Troubleshooting and Unexpected Behavior

### 10.1 Base-Control Resistance Discrepancy

During unpowered continuity testing, the resistance between J40 and D36 initially measured **19.34 kΩ**, rather than the expected approximately 992 Ω.

The circuit was not powered while the discrepancy remained unresolved.

A systematic investigation tested each portion of the base-control path separately:

1. The resistor itself measured 992 Ω.
2. The center-trench jumper measured 0.2 Ω.
3. The input-side connection measured 0.0 Ω.
4. The base-side connection measured 0.2 Ω.

A repeated end-to-end measurement then produced 993 Ω.

No wiring modification was required.

The precise cause of the original anomalous reading was not confirmed. Intermittent probe contact or a measurement-contact issue remains a possible explanation.

This exercise reinforced the importance of isolating individual circuit segments rather than immediately replacing components or applying power.

### 10.2 Unexpected OFF-State Collector Voltage

The initial model predicted that the collector-emitter voltage would approach the supply voltage in cutoff.

However, the measured OFF-state value was:

**\(V_{CE,\ OFF} = 3.021\text{ V}\)**

The measured supply voltage was 4.460 V.

Unlike a simple resistive pull-up, the collector was connected to the supply through a resistor and an LED.

Because an LED has a nonlinear current–voltage characteristic, the collector voltage is influenced by extremely small currents and the loading effect of the DMM.

For example, assuming a hypothetical 10 MΩ DMM input resistance, a reading of 3.021 V would correspond to approximately 0.302 µA through the meter.

This illustrative current is small enough for the LED to remain visibly OFF.

The DMM input resistance was not independently established in the experiment, so this is an explanatory model rather than a direct current measurement.

The result demonstrates how measuring instruments can influence high-impedance or nonlinear circuit nodes.

## 11. Engineering Interpretation

The experiment demonstrated that a transistor can allow an Arduino control output to govern current through a separate load path.

In the ON state, the measured collector-emitter voltage was only 8 mV, providing strong evidence of saturation under the experimental conditions.

The measured base current was 3.608 mA, compared with a collector current of 7.552 mA.

This produced a forced beta of approximately 2.09, indicating substantially more base drive than is generally necessary to maintain saturation for such a small load.

Increasing the base resistance could reduce Arduino output current while potentially preserving nearly the same LED current.

However, the resulting collector-emitter voltage and load current would need to be measured. Nominal forward-active transistor current gain cannot independently guarantee saturated switching performance.

The experiment also demonstrated the difference between an idealized electrical model and a physical circuit, particularly in the OFF-state collector voltage.

## 12. Safety Considerations

The circuit operated at USB-derived low voltage using current-limiting resistors.

Precautions included:

- Disconnecting USB before wiring modifications.
- Verifying resistance values before installation.
- Checking semiconductor junctions with the circuit unpowered.
- Confirming emitter and collector continuity.
- Checking for direct supply-to-ground shorts.
- Using the DMM's DC voltage mode for powered measurements.
- Avoiding accidental bridging of adjacent breadboard contacts.
- Monitoring for abnormal heating or unexpected USB behavior.
- Keeping the bare relay and external power supplies disconnected.

No motor, relay coil, or other inductive actuator was connected during this experiment.

The circuit is an educational switching prototype, not a safety-rated industrial control device.

## 13. Supporting Evidence

### Arduino Source Code

`transistor_switching.ino`

### Pre-Power Circuit Photograph

![Lab 7 pre-power circuit](photos/pre-power-circuit.jpeg)

### Schematic

![S8050 transistor-switching schematic](schematics/transistor-switching-circuit.png)

### Switching Demonstration

[View the transistor-switching demonstration](demo/transistor-switching-demo.mp4)

The demonstration shows at least three complete switching cycles, with the LED and Serial Monitor visible.

The original MOV recording is retained locally, while the compressed MP4 is prepared for GitHub publication.

### Additional Documentation

- `predictions.md` — Theoretical calculations and expected behavior
- `measurements.md` — Experimental data and detailed calculations
- `troubleshooting.md` — Diagnostic investigation and findings
- `safety.md` — Hazard assessment and electrical safety procedures

## 14. Conclusions

The laboratory successfully demonstrated Arduino-controlled low-side transistor switching using an S8050 NPN BJT.

The circuit passed its unpowered verification checks and repeatedly switched the LED ON and OFF as commanded by Arduino D8.

Measured base-emitter and collector-emitter voltages supported operation in cutoff and saturation.

Indirect current calculations established approximately 3.608 mA of base current and 7.552 mA of collector current, producing a forced beta of approximately 2.09.

Kirchhoff's Voltage Law was verified with a residual of only 2 mV, and the directly measured LED forward voltage closely matched the independently derived value.

The experiment also reinforced two important engineering lessons: measurement instruments can affect the circuits being observed, and unexpected readings should be investigated systematically before applying power.

This laboratory establishes a foundation for understanding transistor drivers, relay-coil switching, inductive flyback protection, and actuator interfacing in subsequent mechatronics experiments.