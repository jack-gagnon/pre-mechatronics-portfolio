# Lab 9 — Troubleshooting Report

## Incident 1: Unexpected In-Circuit Pull-Up Resistance

### Problem Description

During external pull-up verification, the digital multimeter measured **8.94 kΩ** between breadboard nodes B50 and B54 with the Arduino unpowered and START released.

The resistor had previously been measured at approximately **9.95 kΩ**.

The difference prompted further investigation before the circuit was energized.

### Initial Circuit Conditions

- Arduino USB disconnected and power indicator OFF.
- External pull-up resistor installed between A50 and A54.
- Arduino 5 V connected to E50.
- Resistor output connected from E54 to H14 and Arduino D2.
- START switch released.
- START ground connection intact.
- Week 4 transistor-driven LED supply disconnected at J28.
- DMM set to resistance mode.

### Initial Measurement

| Parameter | Value |
|---|---:|
| Expected resistor value | 9.95 kΩ |
| In-circuit measurement | 8.94 kΩ |
| Difference | −1.01 kΩ |
| Percentage difference | −10.15% |

The reading was lower than expected, suggesting that the measurement might include additional electrical paths.

### Troubleshooting Hypothesis

The connected, unpowered Arduino and other circuit components could provide an additional current path for the DMM's resistance-measurement current.

A resistance measurement taken across an installed component can therefore differ from its isolated resistance.

**Hypothesis:** The resistor itself remained approximately 9.95 kΩ, while connected circuitry influenced the in-circuit reading.

### Diagnostic Procedure

1. Confirmed Arduino USB was disconnected and the power indicator was OFF.
2. Left the resistor lead at A50 installed.
3. Lifted the resistor lead from A54 and kept it electrically isolated.
4. Measured resistance directly across the resistor's two leads.
5. Recorded the isolated resistance.
6. Reinstalled the lifted lead at A54.
7. Confirmed the external pull-up wiring was restored.
8. Completed a separate final pre-power inspection before energizing the circuit.

### Diagnostic Results

| Measurement condition | Resistance |
|---|---:|
| Resistor connected in circuit | 8.94 kΩ |
| Resistor isolated at one lead | 9.95 kΩ |

The isolated resistance matched the earlier reference value.

### Root-Cause Assessment

**Most likely explanation:** The 8.94 kΩ reading was influenced by additional current paths through connected circuitry during the unpowered resistance measurement.

The isolated result strongly supports this explanation.

**Limitation:** The exact alternate current path was not individually traced or measured, so it should not be treated as definitively identified.

### Corrective Action

No component replacement was necessary.

The resistor was restored to A50–A54, its wiring was inspected, and the circuit subsequently passed powered input tests.

### Lesson Learned

When an in-circuit resistance reading differs from the expected component value, isolate the component with the circuit unpowered before concluding that it is defective.

---

## Incident 2: Quick-Tap Test Did Not Produce a Rejected Press

### Problem Description

A physical quick-tap test was intended to demonstrate rejection of an input shorter than the configured 50 ms debounce interval.

However, the first quick-tap Serial Monitor output included accepted LOW and HIGH transitions.

The initial checklist stated that no accepted transitions occurred, which conflicted with the recorded output.

### First Quick-Tap Evidence

| Event | Timestamp |
|---|---:|
| RAW LOW | 475492 ms |
| RAW HIGH | 475492 ms |
| RAW LOW | 475500 ms |
| DEBOUNCED LOW | 475550 ms |
| RAW HIGH | 475590 ms |
| DEBOUNCED HIGH | 475640 ms |

The final detected RAW LOW transition occurred at 475500 ms.

The accepted LOW transition followed 50 ms later.

The RAW input returned HIGH after approximately 90 ms.

### Second Quick-Tap Evidence

| Event | Timestamp |
|---|---:|
| RAW LOW | 647761 ms |
| DEBOUNCED LOW | 647811 ms |
| RAW HIGH | 647865 ms |
| DEBOUNCED HIGH | 647915 ms |

The input remained LOW for approximately 104 ms.

Both press and release acceptance delays were 50 ms.

### Root-Cause Assessment

The quick physical taps were not short enough, as detected by the firmware, to demonstrate rejection of a sub-50 ms LOW interval.

The first attempt also showed additional RAW transitions near the beginning of the press, consistent with possible contact bounce or rapid switching.

No failure of the debounce algorithm was demonstrated.

### Corrective Action

Created a separate simulation sketch to test the debounce algorithm using a precisely defined logical timeline.

### Simulation Results

| Event | Simulated timestamp |
|---|---:|
| RAW LOW | 100 ms |
| RAW HIGH | 130 ms |
| DEBOUNCED LOW | Not observed |
| DEBOUNCED HIGH | Not observed |

The simulated LOW pulse lasted 30 ms and was rejected by the 50 ms stability requirement.

### Lesson Learned

A human quick tap is not a calibrated timing source.

For deterministic validation of software timing logic, controlled simulation or a suitable signal generator provides more reproducible evidence than manually attempting to create a specific pulse width.

The simulation tested the algorithm, not the physical contact-bounce characteristics of the switch.

---

## Final Troubleshooting Outcome

Both investigations were resolved without replacing hardware:

- The external resistor measured 9.95 kΩ when isolated.
- The physical debouncer correctly accepted sustained presses.
- The simulated 30 ms LOW pulse was correctly rejected.
- The original physical-input firmware was restored.
- The final physical test produced 50 ms acceptance delays for press and release.
- The transistor-driven LED remained inactive throughout the Lab 9 input tests.

## Engineering Takeaways

- Validate unexpected measurements before replacing components.
- Distinguish in-circuit measurements from isolated component measurements.
- Use the actual logged timestamps rather than relying solely on an observation checklist.
- Select test methods capable of controlling the quantity under investigation.
- Separate measured evidence, simulations, hypotheses, and conclusions.
- Do not treat Arduino prototype software as safety-rated machine-control equipment.