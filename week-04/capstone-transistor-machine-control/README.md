# Transistor Drivers and Safe Machine Control

**Week 4 — Mechatronics Preparatory Course | Integrated Capstone**

## Project overview

Designed, built, programmed, and experimentally validated an Arduino-based machine-control prototype using a physical START pushbutton and an S8050 transistor-driven LED output.

The project implements a three-state controller (STOPPED, RUNNING, FAULT) with debounced operator input, latched fault handling, manual reset, and restart inhibition following power restoration.

A red LED simulates a machine actuator or relay-control output. No physical relay or motor was energized.

## System architecture

| Component | Function |
|---|---|
| Arduino Uno | Machine-state controller |
| Physical START button | Operator input on D2 |
| Internal pull-up | Defines released and pressed input levels |
| S8050 NPN transistor | Low-side output switch |
| 9.95 kΩ base resistor | Limits transistor base drive |
| Red LED | Simulated actuator output |
| 328.4 Ω resistor | Limits LED and collector current |
| Arduino D8 | Transistor driver command |
| Serial Monitor | STOP, FAULT, CLEAR, and RESET commands |

## Controller states

| State | Output | Description |
|---|---|---|
| STOPPED | OFF | Awaiting a deliberate START command |
| RUNNING | ON | Output enabled until STOP or FAULT |
| FAULT | OFF | Fault state latched until clearance and RESET |

### Operator controls

- **START:** Physical pushbutton; enters RUNNING only when correctly armed
- **S:** STOP; returns RUNNING to STOPPED
- **F:** Assert simulated fault; immediately commands output OFF
- **C:** Clear simulated fault condition without clearing the fault latch
- **R:** Reset a previously cleared fault latch; returns controller to STOPPED

A stable button release is required before a subsequent press can start the machine.

## Electrical design

The Arduino D8 output drives the S8050 base through a measured 9.95 kΩ resistor.

The S8050 switches a red LED and measured 328.4 Ω resistor in its collector circuit.

In RUNNING, the transistor is driven into a low-voltage conduction state consistent with saturation.

The LED substitutes for a real machine output because the available bare relay could not be connected safely or securely to the breadboard.

## Experimental results

| Measurement | Result |
|---|---:|
| VCE — STOPPED | 3.017 V |
| VCE — RUNNING | 0.0271 V |
| VBE — RUNNING | 0.704 V |
| LED-resistor voltage | 2.471 V |
| Base-resistor voltage | 3.726 V |
| Collector current | 7.524 mA |
| Base current | 0.3745 mA |
| Forced current gain | 20.09 |
| Collector-emitter power | 0.2039 mW |
| Base-emitter input power | 0.2636 mW |
| Estimated total transistor power | 0.4675 mW |

Current values were calculated using measured resistor values and voltage drops.

## Functional verification

Successfully demonstrated:

1. Startup into STOPPED with output OFF.
2. Deliberate START entering RUNNING.
3. RUNNING maintained after START release.
4. STOP commanding output OFF.
5. FAULT forcing output OFF.
6. START requests blocked while FAULT is active.
7. RESET rejected before the fault condition is cleared.
8. CLEAR leaving the fault latch active.
9. Successful RESET returning to STOPPED without restarting.
10. Power restoration while START is held without automatic restart.
11. Fresh START accepted only after button release and a new press.

All planned functional tests passed under the observed operating conditions.

## Demonstration

See [Machine-Control Demonstration](demo/week-04-machine-control-demo.mp4).

The demonstration includes startup, normal operation, fault lockout, fault recovery, and held-button restart inhibition.

Supporting test evidence is documented in [measurements.md](measurements.md).

## Project files

- `capstone_machine_control.ino` — Arduino controller firmware
- `predictions.md` — Analytical predictions and design calculations
- `measurements.md` — Experimental results and verification
- `troubleshooting.md` — Diagnostic observations and engineering lessons
- `safety.md` — Safety precautions, limitations, and shutdown procedures
- `photos/` — Breadboard and pre-power inspection photographs
- `schematics/` — Circuit diagrams
- `demo/` — Recording plan and final demonstration video

## Safety limitations

This project is an educational low-voltage control prototype, not a safety-rated industrial machine controller.

The Arduino firmware cannot guarantee de-energization under every hardware failure, such as a shorted switching transistor or microcontroller malfunction.

No independent emergency-stop circuit, safety relay, protective interlock, or industrial safety validation was implemented. The prototype must not be used to control hazardous machinery.

## Engineering outcomes

This capstone integrates DC circuit analysis, transistor switching, digital-input debouncing, finite-state-machine programming, fault handling, and experimental validation.

It demonstrates a practical approach to building and documenting a testable embedded control system, including separating analytical design, measured evidence, and safety limitations.