# Lab 7 — Electrical Safety and Risk Assessment

**Course:** Mechatronics Preparatory Course  
**Week:** 4 — Transistors, Relays, and Actuator Control  
**Experiment:** Arduino-Controlled S8050 NPN Transistor Switching  
**Date:** December 3, 2026  
**Document:** Electrical Safety, Hazard Assessment, and Verification Record  
**Status:** Laboratory experiment completed

---

## 1. Purpose

This document records the electrical safety precautions, pre-power checks, and operational restrictions associated with Lab 7.

The experiment involved controlling a red LED through an S8050 NPN transistor configured as a low-side switch.

The circuit was powered through the Arduino Uno's USB connection and constructed on a solderless breadboard.

Although the circuit operated at relatively low voltage and current, incorrect wiring, inappropriate DMM settings, or component misidentification could still damage the Arduino, transistor, LED, measuring instruments, or USB-connected computer.

The laboratory therefore followed a staged procedure in which component identification, resistance measurements, continuity verification, and visual inspection were completed before connecting power.

## 2. Scope of the Experiment

### Included

- ELEGOO Arduino Uno.
- S8050 D331 NPN transistor.
- Red LED.
- Measured 992 Ω base resistor.
- Measured 328.4 Ω LED resistor.
- Breadboard and jumper wires.
- Digital multimeter.
- USB power.
- Arduino digital output D8.

### Excluded

- External power supplies.
- Mains electrical connections.
- Relay-coil operation.
- Motors and other electromechanical actuators.
- High-current loads.
- High-voltage loads.
- Safety-rated machine-control functions.

The bare SRD-05VDC-SL-C relay was intentionally excluded because its terminals could not be connected securely with the available breadboard and jumper hardware.

No attempt was made to force its pins into the breadboard or attach unsecured jumper connections.

## 3. Primary Hazards

| Hazard | Possible consequence | Preventive measure |
|---|---|---|
| Short circuit between 5 V and ground | Excess current, component or USB damage | Unpowered inspection and short check |
| Incorrect transistor pinout | Unexpected conduction or component damage | Junction testing, package reference, low-current initial load |
| Missing base resistor | Excessive Arduino output current | Installed 992 Ω series resistor |
| Missing LED resistor | Excess LED or transistor current | Installed 328.4 Ω series resistor |
| Reversed LED polarity | No intended illumination or unexpected operation | Visual polarity verification |
| Accidental bridging by DMM probes | Short circuit during powered testing | Careful probe placement |
| Resistance measurement on powered circuit | Incorrect readings or DMM damage | Resistance and diode modes used only unpowered |
| Incorrect meter socket or mode | Short circuit or instrument damage | Correct voltage-measurement configuration |
| Loose breadboard connection | Intermittent switching or misleading results | Segmented continuity testing |
| Exposed conductors touching | Unintended current path | Final visual inspection |
| Unsecured relay connections | Intermittent or hazardous switching | Relay excluded |
| Excessive transistor power | Device heating or failure | Current-limited LED load and power calculations |

The severity of these hazards was reduced through the low-voltage circuit design and staged verification procedure.

However, USB-derived 5 V power is not inherently incapable of causing equipment damage.

## 4. Safe Work Area

Before applying power, the following conditions were required:

1. The Arduino and breadboard were placed on a dry, nonconductive surface.
2. Components and jumper wires were positioned to avoid accidental contact.
3. The transistor's exposed leads were separated.
4. The DMM probes were removed from the circuit before initial power-up.
5. The circuit contained no external voltage supply.
6. The bare relay and other actuator loads remained disconnected.
7. The Arduino USB connection remained unplugged during wiring.

The circuit was not intended to operate in a wet, conductive, industrial, or otherwise uncontrolled environment.

## 5. Transistor Identification and Pinout Safety

The transistor marking was recorded as:

**S8050 D 331**

The device had three straight leads.

With the marked flat face toward the observer and leads pointing downward, the working assignment was:

| Position | Terminal |
|---|---|
| Left | Emitter |
| Middle | Base |
| Right | Collector |

The transistor was installed at:

- Emitter: E35.
- Base: E36.
- Collector: E37.

The physical pin assignment was not assumed solely from the transistor's name.

### 5.1 Independent Junction Checks

The transistor was tested outside the breadboard using the DMM's diode-test mode.

| Test | Result |
|---|---:|
| Red middle, black left | 0.634 V |
| Red middle, black right | 0.634 V |
| Red left, black middle | OL |
| Red right, black middle | OL |

These measurements were consistent with an NPN transistor with the base at the middle terminal.

The diode tests did not independently distinguish the emitter and collector.

The outer-terminal assignment was based on the referenced package configuration and supported by subsequent low-current circuit operation.

### 5.2 Pinout Limitation

Transistors sold under similar part numbers can have package- or manufacturer-dependent pin arrangements.

Future experiments should verify the specific manufacturer's documentation when available, especially before connecting higher-current loads.

Successful low-current operation is useful supporting evidence but is not a substitute for a manufacturer-confirmed pinout in a higher-risk design.

## 6. Current-Limiting Resistors

Two resistors were installed to limit current.

### 6.1 Base Resistor

Measured resistance:

**R_B = 992 Ω**

The resistor was connected in series between Arduino D8 and the transistor base.

Its purpose was to limit the current supplied by the microcontroller output pin into the base-emitter junction.

During the ON state, the measured resistor voltage was:

V_RB = 3.579 V

The derived base current was:

I_B = 3.579 / 992

**I_B ≈ 3.608 mA**

The base resistor prevented the control path from operating as an uncontrolled direct connection between D8 and the base-emitter junction.

### 6.2 LED Resistor

Measured resistance:

**R_L = 328.4 Ω**

This resistor was installed in series with the LED.

During the ON state, the measured resistor voltage was:

V_RL = 2.480 V

The resulting current was:

I_LED = 2.480 / 328.4

**I_LED ≈ 7.552 mA**

The resistor limited the load current to a small value appropriate for the intended indicator experiment.

The exact current rating of the individual LED was not independently documented.

## 7. Unpowered Measurement Requirements

Resistance, continuity, and diode-test measurements were performed with Arduino USB disconnected.

This was necessary because resistance and diode-test modes apply an internal test stimulus and assume the circuit is not energized by an external source.

### Permitted Unpowered Checks

- Resistor resistance.
- Jumper continuity.
- Breadboard contact continuity.
- Transistor diode-junction testing.
- Supply-to-ground resistance.

### Prohibited Procedure

Do not use resistance, continuity, or diode-test modes across the circuit while Arduino USB power is connected.

If the circuit must be modified or reconfigured, disconnect USB first and verify that no external supply remains connected.

## 8. DMM Lead and Socket Configuration

For the powered voltage measurements, the DMM was required to use:

- Black lead connected to COM.
- Red lead connected to the voltage/resistance input socket.
- DC voltage measurement mode.

For resistance and diode measurements, the corresponding resistance or diode-test mode was selected only while the circuit was unpowered.

The current-measurement socket was not used during the powered experiment.

### 8.1 Important Instrument Restriction

A DMM configured for current measurement can present a very low-resistance path.

Connecting it directly across a powered supply or component as though measuring voltage may create a short circuit.

Before each powered measurement:

1. Confirm the red lead is in the voltage-measurement socket.
2. Confirm the black lead is in COM.
3. Confirm DC voltage mode is selected.
4. Identify the intended positive and negative probe locations.
5. Avoid touching adjacent conductors simultaneously.

All transistor base and collector currents in this experiment were calculated indirectly from measured resistor voltage drops.

No powered series-ammeter insertion was required.

## 9. Breadboard Wiring Safety

The solderless breadboard contains electrically common groups of holes.

On the main terminal area:

- Holes A–E within the same numbered row are connected.
- Holes F–J within the same numbered row are connected.
- The center trench separates the two sides.

Connections across the center trench require an intentional jumper.

### 9.1 Transistor Placement

The transistor leads were placed in separate numbered rows:

- E35.
- E36.
- E37.

This prevented the emitter, base, and collector from being automatically connected through a shared breadboard row.

### 9.2 Critical Trench Bridges

The circuit used the following bridges:

| Jumper | Function |
|---|---|
| E40–F40 | Base-control connection |
| E45–F45 | Ground connection |
| D37–J37 | Collector-to-LED connection |

These bridges were intentional parts of the circuit.

Their locations were verified before power-up.

### 9.3 Breadboard Contact Limitations

Solderless breadboards can develop intermittent connections because of loose jumper wires, worn internal contacts, or imperfect probe contact.

The unexpected 19.34 kΩ base-control reading illustrated why individual electrical segments must be tested before power-up.

The reading was investigated and the complete path subsequently measured 993 Ω.

No physical wiring correction was needed.

The exact origin of the original reading remains unconfirmed.

## 10. Pre-Power Verification Record

The following tests were completed before energizing the circuit.

| Verification | Result | Assessment |
|---|---:|---|
| Base resistor | 992 Ω | Pass |
| LED resistor | 328.4 Ω | Pass |
| Transistor forward junctions | 0.634 V / 0.634 V | Pass |
| Transistor reverse junctions | OL / OL | Pass |
| Emitter-to-ground continuity | 0.4 Ω | Pass |
| Collector-to-LED cathode continuity | 0.6 Ω | Pass |
| Center-trench base jumper | 0.2 Ω | Pass |
| Complete base-control path | 993 Ω | Pass |
| Supply-to-ground resistance | Stable OL | No direct short indicated |
| LED polarity | Verified | Pass |
| Transistor leads | Separated | Pass |
| Wiring locations | Visually checked | Pass |
| Pre-power circuit photograph | Saved | Complete |
| Arduino USB disconnected during checks | Confirmed | Pass |

The stable OL reading between the supply and ground nodes was consistent with the transistor being OFF and did not indicate a direct short.

This test was not interpreted as proof that all possible wiring faults were absent.

## 11. Initial Power-Up Procedure

Power was applied only after:

1. The transistor had passed its diode-junction checks.
2. Both current-limiting resistors were confirmed.
3. The emitter and collector paths had passed continuity testing.
4. The base-control path discrepancy had been resolved.
5. The supply-to-ground check showed no indicated direct short.
6. The circuit passed visual inspection.
7. The pre-power photograph had been recorded.
8. The Arduino sketch compiled successfully.

The Arduino was powered exclusively through USB.

The control sketch was uploaded, and the Serial Monitor was configured to 9600 baud.

The LED alternated ON and OFF approximately every three seconds.

No abnormal heating or unexpected USB disconnections were reported.

## 12. Powered Measurement Safety

The Arduino remained powered during DC voltage measurements.

Measurements were performed by placing the DMM probes across specific nodes without moving jumper wires.

### Verified Measurement Locations

| Measurement | Positive probe | Negative probe |
|---|---|---|
| Base-emitter voltage | D36 | D35 |
| Collector-emitter voltage | D37 | D35 |
| LED resistor voltage | J28 | J31 |
| Supply voltage | J28 | J45 |
| LED voltage | J31 | J33 |
| Base resistor voltage | J40 | D36 |

The transistor's base, emitter, and collector rows were adjacent.

Consequently, avoiding accidental bridging of neighboring contacts was particularly important.

The LED continued switching normally during all powered measurements.

## 13. Transistor Operating Limits

The measured ON-state voltages and currents were:

| Parameter | Measured or derived |
|---|---:|
| Base-emitter voltage | 0.759 V |
| Collector-emitter voltage | 0.008 V |
| Base current | 3.608 mA |
| Collector current | 7.552 mA |
| Forced beta | Approximately 2.09 |

These operating values were appropriate for evaluating a small LED switching circuit.

The measurements should not be generalized to larger loads.

### 13.1 Low Saturation Voltage

The very small measured collector-emitter voltage supported saturation under the experimental conditions.

However, the displayed 8 mV value was subject to DMM resolution and accuracy limitations.

It should not be treated as a guaranteed maximum saturation voltage.

### 13.2 Device Rating Verification

Before a future higher-current experiment, the design must verify the applicable transistor ratings, including:

- Maximum collector current.
- Collector-emitter voltage limits.
- Power dissipation.
- Package thermal limitations.
- Base-current requirements.
- Saturation behavior at the intended load current.

Device-specific specifications should be taken from documentation applicable to the actual component.

## 14. Power Dissipation Assessment

The measured and indirectly calculated ON-state power quantities were:

| Component or contribution | Estimated power |
|---|---:|
| Base resistor | 12.91 mW |
| LED resistor | 18.73 mW |
| Collector-emitter conduction | 0.0604 mW |
| Base-emitter input | 2.74 mW |
| Total transistor steady-state power | Approximately 2.80 mW |

The measured conditions indicated low power dissipation during this experiment.

### 14.1 Resistor Ratings

For comparison, a 0.25 W resistor has a nominal rating of 250 mW.

The measured operating dissipations would be well below that value.

However, the actual wattage ratings of the installed resistors were not independently documented, so a component-specific safety margin cannot be certified solely from this comparison.

### 14.2 Thermal Limitations

Power dissipation depends on voltage, current, ambient temperature, airflow, and component package characteristics.

A low-power result with the LED does not establish that the same circuit can safely control a relay coil or motor.

## 15. Arduino Output Protection

Arduino D8 supplied current to the transistor base through the 992 Ω resistor.

The LED's collector current did not flow directly through D8.

This distinction is central to the driver-circuit design.

However, the transistor does not provide galvanic isolation between the Arduino and the load circuit.

The Arduino and transistor shared a common ground.

Higher-current or electrically noisy loads may require additional supply decoupling, protective components, grounding considerations, and interface design.

A transistor driver should not be described as providing complete electrical isolation.

## 16. Relay and Inductive-Load Restrictions

The available relay was identified as an SRD-05VDC-SL-C.

Its bare terminals were incompatible with direct insertion into the available breadboard and did not connect securely to the available jumper leads.

**The relay was not used in Lab 7.**

### 16.1 Connection Restriction

Do not:

- Force the relay pins into solderless breadboard contacts.
- Use unsecured jumper contacts on bare relay terminals.
- Connect the relay coil directly to an Arduino digital output.
- Assume that a bare relay has the same interface as a relay driver module.
- Connect mains voltage through an experimental breadboard arrangement.

### 16.2 Future Relay Driver Requirements

Before implementing a relay driver, the circuit must account for:

1. A mechanically secure connection method.
2. Verified coil voltage and resistance.
3. Expected coil current.
4. Transistor collector-current and power ratings.
5. Sufficient base drive.
6. Common-ground and power-supply requirements.
7. Appropriate flyback protection.
8. Properly rated contacts and load wiring.
9. Adequate separation between control and higher-voltage circuits.

### 16.3 Flyback Protection

A relay coil stores energy in its magnetic field.

When coil current is interrupted, the resulting inductive voltage transient can damage a transistor.

For a conventional low-side DC relay driver, a flyback diode is typically installed across the coil:

- Cathode toward the positive coil supply.
- Anode toward the transistor collector.

The diode normally remains reverse-biased and provides a recirculation path when the transistor turns OFF.

A conventional diode can increase relay release time; this effect must be considered when timing matters.

No relay coil or flyback diode was installed during Lab 7.

## 17. Measurement-Instrument Loading

The OFF-state collector-emitter voltage was measured as 3.021 V, below the USB-derived supply voltage of 4.460 V.

This result was consistent with the possibility that the DMM's finite input resistance influenced the collector node through the LED's nonlinear current-voltage characteristic.

An instrument can alter the operating condition of the circuit it measures.

Future experiments should consider:

- DMM input impedance.
- Circuit source impedance.
- Semiconductor nonlinearities.
- Leakage and parasitic paths.
- Whether readings are acquired simultaneously or sequentially.

An unexpected voltage alone should not be interpreted as a dangerous fault without examining the circuit and measurement conditions.

## 18. Stop-Work Conditions

USB power should be disconnected immediately if any of the following occurs:

- Unexpected component heating.
- Burning smell, smoke, or discoloration.
- Unexpected Arduino USB disconnection or reset.
- Unexplained excessive current.
- Unintended jumper movement.
- LED or transistor damage.
- Accidental short between adjacent contacts.
- Circuit behavior inconsistent with the intended control logic.
- A suspected wiring fault that cannot be resolved safely.

Before resuming, the circuit should be inspected without power and the relevant connections reverified.

## 19. Shutdown and Preservation

After completing the measurements:

1. The switching demonstration was recorded.
2. At least three complete LED ON/OFF cycles were captured.
3. The LED and Serial Monitor were visible in the recording.
4. The original video was saved locally.
5. The recording was converted to a compressed MP4.
6. Playback and readability were verified.
7. Arduino USB was disconnected.
8. The circuit was left assembled temporarily for portfolio completion.

No further powered testing was required to complete the documented Lab 7 objectives.

## 20. Safety Verification Summary

| Safety requirement | Final status |
|---|---|
| Low-voltage USB operation | Confirmed |
| Base-current limiting | Confirmed |
| LED-current limiting | Confirmed |
| Transistor junction inspection | Completed |
| Breadboard connection inspection | Completed |
| Unpowered continuity testing | Completed |
| Supply-to-ground short check | Completed |
| Unexpected resistance investigated before power-up | Confirmed |
| Correct DMM voltage-mode procedure | Used |
| No external supply | Confirmed |
| No relay or inductive load | Confirmed |
| No reported abnormal heating | Confirmed |
| Switching demonstration | Recorded |
| Arduino disconnected after testing | Confirmed |

## 21. Conclusions

Lab 7 was completed using a staged electrical safety process.

The transistor and resistors were checked before installation, and the assembled circuit underwent continuity and supply-to-ground verification before applying USB power.

An unexpected base-control resistance was investigated systematically while the Arduino remained disconnected.

Powered measurements were conducted in DC voltage mode, using specified probe locations and current-limited circuit branches.

The LED switched successfully, and no abnormal heating or unexpected USB interruptions were reported.

The circuit was disconnected from USB after the demonstration and retained temporarily for portfolio completion.

The experiment remained within the intended scope of low-voltage educational transistor switching.

The bare relay was excluded because the available hardware did not provide a suitable physical connection interface.

This safety process establishes a foundation for future experiments involving transistor drivers, relay coils, flyback protection, and electromechanical actuators.

**Successful low-voltage operation does not make the circuit suitable for safety-critical machinery or higher-energy loads without additional design, validation, and protective measures.**

---

## 22. Supporting Documentation

- [Laboratory overview](README.md)
- [Theoretical predictions](predictions.md)
- [Experimental measurements](measurements.md)
- [Troubleshooting record](troubleshooting.md)
- [Arduino source code](transistor_switching.ino)
- [Switching demonstration](demo/transistor-switching-demo.mp4)