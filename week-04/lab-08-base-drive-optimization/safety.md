# Lab 8 — Electrical Safety and Operating Procedures

**Course:** Mechatronics Preparatory Course
**Week:** 4
**Lab:** 8 — Transistor Base-Drive Optimization
**Date:** December 7, 2026
**Circuit:** Arduino Uno-controlled S8050 NPN low-side LED switch

## 1. Purpose

Document the electrical safety procedures, component protections, instrument practices, and operating boundaries followed during the base-drive optimization experiment.

The experiment compared two base resistors while switching a low-current LED load.

No mains voltage, motor, relay coil, or external high-current supply was used.

## 2. Hardware and Power Source

The experiment used:

- ELEGOO Arduino Uno
- USB power supplied through a computer
- S8050 NPN transistor
- Red LED
- 328.4 Ω LED current-limiting resistor
- 992 Ω and 9.95 kΩ base resistors
- Breadboard and jumper wires
- Digital multimeter

The Arduino 5 V output supplied the LED circuit, while digital pin D8 controlled the transistor base.

The transistor emitter was connected to the circuit ground.

Only the intended low-voltage USB-powered circuit was operated.

## 3. Pre-Power Inspection

Before energizing either configuration, the following checks were performed:

1. Confirmed Arduino USB was disconnected.
2. Verified that the Arduino power indicator was OFF.
3. Inspected the transistor and breadboard connections.
4. Checked the LED and resistor placements.
5. Confirmed that no exposed connections were unintentionally touching.
6. Verified the end-to-end base-resistor path.
7. Checked the supply-to-ground path for an apparent short circuit.
8. Removed DMM probes before connecting USB power.

These checks were completed separately for Configurations A and B.

## 4. Configuration A Safety Verification

**Base resistor:** 992 Ω

| Check | Result |
|---|---|
| Visual inspection | Passed |
| End-to-end base resistance | 993 Ω |
| Supply-to-ground resistance | OL |
| Arduino powered normally | Yes |
| LED switched normally | Yes |
| Abnormal heating or reset behavior | None reported |

Configuration A was powered only after completing the unpowered inspection.

## 5. Configuration B Safety Verification

**Base resistor:** 9.95 kΩ

Before the resistor replacement:

1. DMM probes were removed.
2. Arduino USB was disconnected.
3. The Arduino power indicator was confirmed OFF.
4. The original base resistor was removed.
5. The new resistor was installed in the same breadboard positions.
6. Other connections were kept unchanged.

The following checks were then completed:

| Check | Result |
|---|---|
| Visual inspection | Passed |
| End-to-end base resistance | 9.95 kΩ |
| Supply-to-ground resistance | OL, stable |
| Arduino powered normally | Yes |
| LED switched normally | Yes |
| Abnormal heating or reset behavior | None reported |

No components were intentionally changed while the circuit was powered.

## 6. Digital Multimeter Safety

### Voltage Measurements

All powered measurements were performed using DC voltage mode.

The DMM was connected in parallel with the quantity being measured.

The following voltage measurements were recorded:

- Base-emitter voltage
- Collector-emitter voltage
- Base-resistor voltage
- LED-resistor voltage

The red test lead was used in the voltage-measurement socket, and the black lead was connected to COM.

### Resistance Measurements

Resistance measurements were performed only with Arduino USB disconnected.

These included:

- Individual base-resistor verification
- End-to-end base-path resistance
- Supply-to-ground resistance

Resistance, continuity, and diode-test modes were not used intentionally on the powered circuit.

### Current Measurements

No direct current measurement was required.

Instead, base and collector currents were calculated from voltage drops across known resistors using Ohm's law.

This avoided inserting an ammeter into the circuit and reduced the risk of an accidental short caused by incorrect meter placement.

## 7. Arduino Output Protection

The Arduino D8 output drove the S8050 base through a series resistor.

The resistor limited base current and prevented the base-emitter junction from being connected directly to the digital output without current limiting.

Measured-derived ON-state base currents were:

| Configuration | Base current |
|---|---:|
| A: 992 Ω | 3.603 mA |
| B: 9.95 kΩ | 0.3744 mA |

Both currents were below the ATmega328P digital-pin absolute-maximum current rating of 40 mA.

However, an absolute-maximum rating is not a recommended operating target. Pin voltage characteristics, total package-current limits, and relevant manufacturer's specifications must also be considered.

Configuration B substantially reduced the current demanded from the Arduino output.

## 8. LED Current Limiting

The red LED was connected in series with a 328.4 Ω resistor.

Measured-derived collector currents were:

| Configuration | Collector current |
|---|---:|
| A | 7.543 mA |
| B | 7.515 mA |

The resistor limited LED current during normal switching.

The current values were derived from the voltage measured across the resistor.

The experiment did not assume that the Arduino output pin directly supplied the LED collector current. The LED load current was supplied through the separate 5 V load path and switched by the transistor.

## 9. Transistor Thermal Considerations

The S8050 was used as a low-side switch for a small LED load.

Calculated collector-emitter ON-state dissipation was:

| Configuration | PCE |
|---|---:|
| A | 0.0649 mW |
| B | 0.2022 mW |

Including approximate base-emitter conduction power:

| Configuration | Approximate total transistor ON-state conduction power |
|---|---:|
| A | 2.800 mW |
| B | 0.466 mW |

These values are small for the tested circuit.

The calculations exclude switching transients and do not replace verification against the exact transistor manufacturer's power and temperature ratings.

No abnormal heating was reported during operation.

## 10. Breadboard and Probe Safety

During measurements:

1. Probe tips were positioned deliberately to avoid adjacent rows.
2. The DMM measurement mode was checked before powered testing.
3. Resistors were not replaced under power.
4. The breadboard was visually inspected after changing the base resistor.
5. A low-resistance supply-to-ground reading would have prevented power-up pending troubleshooting.
6. The Arduino was disconnected after completing the experiment.

Breadboard connections were treated as temporary experimental connections rather than permanent industrial wiring.

## 11. Inductive Load Restrictions

No physical relay coil was connected during Lab 8.

The available Songle SRD-05VDC-SL-C relay did not have a suitable secure breadboard interface for this setup.

Accordingly, the relay remained excluded from the powered experiment.

A future relay-driver circuit would require:

- A secure, appropriately rated relay connection or module
- Verification of the actual relay coil specification
- A switching device rated for the coil current and voltage
- Appropriate base-drive or gate-drive design
- A flyback diode or another suitable inductive transient suppression method
- Verification of the power-supply current capacity
- A defined safe startup and shutdown state

For a conventional low-side transistor-driven DC relay coil, a flyback diode is placed across the coil with its cathode toward the positive supply and its anode toward the transistor collector.

The diode must be reverse-biased during normal coil energization.

Neither the Arduino I/O pin nor an improperly connected bare relay should be used as an experimental substitute for a properly designed driver circuit.

## 12. Limits of Experimental Verification

The experiment demonstrated normal operation for one physical transistor under the tested conditions.

It did not establish:

- Guaranteed operation across all transistor samples
- Performance across ambient-temperature extremes
- Long-term reliability
- Operation with higher-current loads
- Inductive switching performance
- Compliance with industrial electrical standards
- Acceptability for safety-critical control applications

The 9.95 kΩ resistor was selected for the specific tested LED load, not as a universal transistor base-resistor value.

## 13. Emergency and Fault Response

If unexpected behavior occurs during future testing:

1. Disconnect Arduino USB power.
2. Do not touch suspected overheated components until they have cooled.
3. Inspect wiring visually.
4. Verify DMM leads and measurement mode.
5. Repeat relevant unpowered checks.
6. Do not restore power until the cause of a suspected fault has been addressed.

Unexpected heating, repeated Arduino resets, USB disconnections, smoke, or damaged wiring should stop the experiment immediately.

## 14. Final Shutdown

After completing the measurements and demonstration:

- DMM probes were removed.
- Arduino USB was disconnected.
- Arduino power indicator was confirmed OFF.
- Configuration B remained assembled but unpowered.
- Original demonstration footage was retained.
- A compressed MP4 demonstration was created and verified.

## 15. Safety Conclusion

Lab 8 was completed using a low-voltage, USB-powered Arduino circuit with current-limiting resistors and systematic pre-power inspections.

Both transistor base-drive configurations passed their unpowered checks and operated without reported abnormal behavior.

All resistance measurements were performed while unpowered, and the circuit was disconnected before changing components.

The experiment illustrates safe low-voltage prototyping practices while emphasizing that successful LED switching does not establish the safety or reliability of higher-current or inductive switching designs.