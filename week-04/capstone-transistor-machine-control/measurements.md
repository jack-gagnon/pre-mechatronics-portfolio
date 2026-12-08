# Week 4 Integrated Capstone — Measurements

## Project

**Title:** Transistor Drivers and Safe Machine Control
**Controller:** Arduino Uno (ELEGOO)
**Driver:** S8050 NPN low-side switch
**Load:** Red LED with 328.4 Ω series resistor
**Base resistor:** 9.95 kΩ
**START input:** D2, internal pull-up
**Driver output:** D8
**Supply:** Arduino USB-powered 5 V rail

**Scope:** Educational low-voltage prototype. The LED simulates a machine actuator or relay-driver output. No bare relay, motor, or external supply was energized.

## 1. Functional verification

| Test | Expected behavior | Observed result |
|---|---|---|
| Initial startup | STOPPED, output OFF | PASS |
| START command | RUNNING, LED ON | PASS |
| START released | RUNNING remains latched | PASS |
| STOP command | STOPPED, LED OFF | PASS |
| Fault assertion | FAULT, LED OFF | PASS |
| START during FAULT | No transition to RUNNING | PASS |
| RESET while fault active | RESET rejected | PASS |
| CLEAR fault condition | Fault latch remains active | PASS |
| RESET after CLEAR | STOPPED, LED OFF | PASS |
| Fresh START after RESET | RUNNING, LED ON | PASS |
| Power restoration with START held | STOPPED, LED OFF | PASS |
| START released after restoration | START arms without running | PASS |
| Fresh press after release | RUNNING, LED ON | PASS |

No unexpected electrical or controller behavior was reported during these tests.

## 2. Electrical measurements

| Measurement | Value |
|---|---:|
| LED resistor | 328.4 Ω |
| Base resistor | 9,950 Ω |
| VCE — STOPPED | 3.017 V |
| VCE — RUNNING | 0.0271 V |
| LED-resistor voltage — RUNNING | 2.471 V |
| Base-resistor voltage — RUNNING | 3.726 V |
| VBE — RUNNING | 0.704 V |

All voltage measurements were taken using a DMM with the Arduino powered by USB.

## 3. Calculated electrical characteristics

### Collector current

Ic = 2.471 V / 328.4 Ω

**Ic = 7.524 mA**

### Base current

Ib = 3.726 V / 9,950 Ω

**Ib = 0.3745 mA**

### Forced current gain

βforced = Ic / Ib

**βforced = 20.09**

### Collector-emitter conduction power

PCE = VCE × Ic

**PCE = 0.2039 mW**

### Base-emitter input power

PBE = VBE × Ib

**PBE = 0.2636 mW**

### Estimated total transistor power

Ptransistor ≈ PCE + PBE

**Ptransistor ≈ 0.4675 mW**

The total excludes power dissipated in the external resistors and LED.

## 4. Comparison with Week 4 Lab 8

| Parameter | Lab 8 | Integrated Capstone |
|---|---:|---:|
| VCE — OFF | 3.017 V | 3.017 V |
| VCE — ON | 0.0269 V | 0.0271 V |
| LED-resistor voltage | 2.468 V | 2.471 V |
| Collector current | 7.515 mA | 7.524 mA |
| Base-resistor voltage | 3.725 V | 3.726 V |
| Base current | 0.3744 mA | 0.3745 mA |
| Forced current gain | 20.07 | 20.09 |
| VBE — ON | 0.704 V | 0.704 V |

The capstone measurements closely reproduce the optimized transistor-driver operating point from Lab 8.

## 5. Engineering interpretation

The controller successfully implemented a STOPPED/RUNNING/FAULT state machine with START arming, fault latching, explicit fault clearing, and manual RESET.

The S8050 operated with a low ON-state collector-emitter voltage consistent with saturated switching. The optimized 9.95 kΩ base resistor provided sufficient drive for the LED load while limiting Arduino output current.

Power restoration with START continuously held did not cause an automatic RUNNING transition. Releasing the button armed the controller, and a subsequent deliberate press initiated RUNNING.

## 6. Limitations

- Results apply to the tested educational prototype and operating conditions.
- The LED is a simulated output, not an energized relay coil or motor.
- Software control alone cannot guarantee output de-energization under all hardware faults.
- No independent safety-rated stop circuit, hardware interlock, or emergency-stop system was implemented.
- No inductive-load switching or flyback-clamping behavior was physically tested.
- Measurements were made at individual operating points rather than across all supply and temperature conditions.

**Conclusion:** The integrated capstone passed the planned functional and electrical tests for the low-voltage transistor-driver prototype.