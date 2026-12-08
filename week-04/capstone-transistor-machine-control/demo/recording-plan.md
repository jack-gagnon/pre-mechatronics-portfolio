# Week 4 Capstone — Demonstration Recording Plan

## Objective

Demonstrate the Arduino-based machine-control prototype using the S8050 transistor driver, LED output, and physical START button.

## Pre-recording checks

- [ ] Arduino Uno and breadboard remain stationary
- [ ] LED, START button, and Serial Monitor visible
- [ ] Serial Monitor configured to 9600 baud
- [ ] DMM probes removed
- [ ] Bare relay, motor, and external supply disconnected
- [ ] Initial controller state STOPPED, LED OFF

## Demonstration sequence

1. Show initial STOPPED state, LED OFF.
2. Press and release START; verify RUNNING, LED ON.
3. Send `S`; verify STOPPED, LED OFF.
4. Press START again, then send `F`; verify FAULT, LED OFF.
5. Attempt START during FAULT; verify output remains OFF.
6. Send `R` while the fault is active; verify RESET rejected.
7. Send `C`; verify fault condition cleared but state remains FAULT.
8. Send `R`; verify STOPPED, LED OFF.
9. Disconnect USB while STOPPED. Hold START before reconnecting USB. Verify no automatic restart.
10. Release START; verify START armed but output remains OFF.
11. Press and release START; verify RUNNING, LED ON.
12. Send `S`; verify final STOPPED state, LED OFF.

## Acceptance criteria

- Every observed LED state agrees with the controller state.
- FAULT prevents RUNNING.
- Clearing a fault does not automatically restart.
- Held START during power restoration does not initiate RUNNING.
- A fresh press after release initiates RUNNING.
- No unexpected electrical behavior occurs.

## Deliverable

Export a compressed MP4:

`demo/week-04-machine-control-demo.mp4`

## Limitations

This is a low-voltage educational prototype. The LED substitutes for a machine-control output. The demonstration does not verify safety-rated control, actual relay operation, motor switching, or hardware fault tolerance.