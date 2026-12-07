# Lab 8 — Transistor Base-Drive Optimization

**Course:** Mechatronics Preparatory Course
**Week:** 4
**Lab:** 8
**Date:** December 7, 2026
**Focus:** BJT switching, base-drive optimization, transistor saturation, and experimental validation

## 1. Objective

Investigate how increasing base resistance affects the switching performance of an S8050 NPN transistor controlled by an Arduino Uno.

The experiment compares two base-drive configurations while keeping the LED load and remaining circuit connections unchanged.

The primary engineering objective is to determine whether Arduino output current can be reduced substantially without significantly affecting collector current or LED switching performance.

## 2. Equipment

- ELEGOO Arduino Uno
- S8050 NPN transistor, marked S8050 D331
- Breadboard and jumper wires
- Red LED
- 992 Ω base resistor
- 9.95 kΩ base resistor
- 328.4 Ω LED current-limiting resistor
- Digital multimeter
- USB power connection
- Arduino IDE and Serial Monitor

## 3. Circuit Description

The Arduino controls an S8050 NPN transistor configured as a low-side LED switch.

The LED and its 328.4 Ω current-limiting resistor are connected between the Arduino 5 V supply and the transistor collector.

The transistor emitter is connected to ground. Arduino digital pin D8 controls the transistor base through a series resistor.

The Arduino sketch alternates D8 HIGH and LOW every three seconds.

Two configurations were tested:

- **Configuration A:** 992 Ω base resistor
- **Configuration B:** 9.95 kΩ base resistor

The LED resistor, transistor, supply connections, and Arduino control program remained unchanged.

### Breadboard Connections

| Component or connection | Position |
|---|---|
| S8050 emitter | E35 |
| S8050 base | E36 |
| S8050 collector | E37 |
| Base resistor | A36–A40 |
| Arduino D8 | J40 |
| D8 trench bridge | E40–F40 |
| Emitter ground jumper | A35–A45 |
| Ground trench bridge | E45–F45 |
| Arduino GND | J45 |
| LED resistor | H28–H31 |
| LED anode | J31 |
| LED cathode | J33 |
| LED cathode-to-collector jumper | F33–F37 |
| Collector trench bridge | D37–J37 |
| Arduino 5 V | J28 |

The base resistor was replaced only after disconnecting Arduino USB power.

### Circuit Schematic

![Lab 8 transistor base-drive schematic](schematics/lab-08-base-drive-schematic.png)

The circuit uses an S8050 NPN transistor as a low-side LED switch.
Only the base resistor changes between Configurations A and B.

## 4. Experimental Procedure

1. Confirmed the original Lab 7 circuit remained assembled and visually intact.
2. Measured the alternative base resistor at 9.95 kΩ.
3. Developed theoretical predictions for reduced base current and expected transistor saturation.
4. Captured a baseline photograph of Configuration A.
5. Verified the unpowered base path and checked for a supply-to-ground short.
6. Powered Configuration A using Arduino USB.
7. Confirmed normal HIGH/LOW control and LED switching.
8. Measured collector-emitter, base-resistor, LED-resistor, and base-emitter voltages.
9. Calculated base current, collector current, and forced beta.
10. Disconnected USB and replaced the 992 Ω base resistor with 9.95 kΩ.
11. Repeated the unpowered electrical safety checks.
12. Powered Configuration B and confirmed normal LED switching.
13. Repeated the voltage measurements and derived calculations.
14. Compared the electrical performance and base-drive power dissipation of both configurations.
15. Captured the optimized circuit photograph and demonstration video.
16. Disconnected Arduino USB after testing.

## 5. Experimental Results

### ON-State Measurements

| Parameter | Configuration A | Configuration B |
|---|---:|---:|
| Base resistance | 992 Ω | 9,950 Ω |
| Base-resistor voltage | 3.574 V | 3.725 V |
| Base-emitter voltage | 0.759 V | 0.704 V |
| Collector-emitter voltage | 0.0086 V | 0.0269 V |
| LED-resistor voltage | 2.477 V | 2.468 V |
| Calculated base current | 3.603 mA | 0.3744 mA |
| Calculated collector current | 7.543 mA | 7.515 mA |
| Forced beta | 2.094 | 20.07 |

### Key Comparisons

- Base current decreased approximately **89.6%**.
- Collector current decreased approximately **0.36%**.
- ON-state collector-emitter voltage increased by 18.3 mV.
- LED brightness appeared unchanged.
- Both configurations maintained normal ON/OFF switching.

## 6. Power Dissipation

Collector-emitter conduction power:

| Configuration | Power |
|---|---:|
| A | 0.0649 mW |
| B | 0.2022 mW |

Base-resistor power:

| Configuration | Power |
|---|---:|
| A | 12.877 mW |
| B | 1.395 mW |

Increasing base resistance reduced ON-state base-resistor dissipation by approximately **89.2%**.

The transistor's collector-emitter conduction loss increased slightly in absolute terms but remained very small for the measured LED load.

## 7. Engineering Interpretation

Both configurations produced very low ON-state collector-emitter voltages, consistent with saturated transistor operation under the measured conditions.

Configuration A supplied significantly more base current than was necessary for this individual transistor to switch the approximately 7.5 mA LED load.

Configuration B achieved nearly identical collector current while reducing the base current drawn from Arduino D8.

The experiment demonstrates the importance of selecting transistor base resistance based on the actual load and required switching performance rather than assuming maximum base drive is always preferable.

However, saturation was verified for the tested transistor and operating conditions only. Guaranteed performance across different devices and temperatures requires additional datasheet analysis and validation.

## 8. Practical Design Recommendation

For the specific LED-switching circuit tested, the 9.95 kΩ base resistor is preferable to the 992 Ω resistor because it substantially reduces Arduino output current while maintaining effective switching.

This result must not be generalized to higher-current loads without further analysis.

For example, a 70 mA relay coil would require a forced beta of approximately 187 at the measured Configuration B base current. This does not provide a justified basis for guaranteed saturated switching.

An inductive relay load also introduces flyback protection requirements not present in this LED experiment.

## 9. Experimental Evidence

### Photographs

**Configuration A — 992 Ω baseline**

![Configuration A](photos/config-a-baseline.jpeg)

**Configuration B — 9.95 kΩ optimized**

![Configuration B](photos/config-b-optimized.jpeg)

### Demonstration Video

[Watch the base-drive optimization demonstration](demo/base-drive-optimization-demo.mp4)

The video shows Configuration B operating through at least three complete switching cycles.

### Arduino Sketch

[View the Arduino switching sketch](transistor_switching.ino)

## 10. Supporting Documentation

- [Predictions](predictions.md)
- [Measurements and Calculations](measurements.md)
- [Troubleshooting and Verification](troubleshooting.md)
- [Safety Procedures](safety.md)

## 11. Conclusion

The experiment demonstrated that increasing the S8050 base resistor from 992 Ω to 9.95 kΩ reduced base current by approximately 89.6% while reducing collector current by only approximately 0.36%.

The resulting ON-state collector-emitter voltage of 26.9 mV remained consistent with effective saturated switching.

These findings support the use of the larger base resistor for this particular low-current LED load, while reinforcing that transistor base-drive requirements must be validated for the intended load and operating conditions.