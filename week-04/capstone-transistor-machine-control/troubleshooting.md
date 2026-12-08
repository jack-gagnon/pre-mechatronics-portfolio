# Week 4 Integrated Capstone — Troubleshooting and Failure Analysis

## Project

**Title:** Transistor Drivers and Safe Machine Control
**Controller:** Arduino Uno
**Driver:** S8050 NPN transistor
**Output:** Red LED simulating a machine actuator
**START input:** Physical pushbutton, Arduino D2
**Driver command:** Arduino D8

## 1. Actual troubleshooting and verification observations

### START arming logic — design review

During the software review, a potential startup logic defect was identified before powered testing.

The initial implementation did not reliably arm START when the pushbutton was already released at initialization. Arming depended on a transition in the debounced input state.

**Cause:** The arming condition was too closely tied to detecting an input transition rather than confirming a stable released state.

**Correction:** Update the controller to arm START whenever all required conditions are satisfied:

- Controller is STOPPED.
- No active fault condition exists.
- START has been stably released for at least the debounce interval.

**Verification:** The corrected sketch compiled successfully, displayed `START armed: button released` during normal startup, and accepted a subsequent deliberate START press.

### Input wiring verification

The four-terminal pushbutton was tested with a DMM before and after breadboard installation.

The continuity tests established which terminals were internally connected and which contacts closed when the button was pressed.

The final configuration used the Arduino's internal pull-up resistor:

- START released: logic HIGH.
- START pressed: logic LOW.

**Verification:** Physical START commands successfully initiated RUNNING when permitted by controller state.

### Controller-state testing

All planned functional tests passed without reported unexpected behavior.

Observed behaviors included:

- STOP commanded the LED OFF.
- FAULT disabled the output and blocked START.
- RESET was rejected while the fault condition remained active.
- CLEAR alone did not remove the fault latch.
- A successful RESET returned to STOPPED without automatic restart.
- Holding START through power restoration did not initiate RUNNING.
- A released START followed by a fresh press initiated RUNNING.

### Electrical verification

The S8050's RUNNING collector-emitter voltage was 0.0271 V, consistent with saturated switching.

The collector current calculated from the LED-resistor voltage was approximately 7.524 mA.

The base current calculated from the base-resistor voltage was approximately 0.3745 mA.

No unexpected heating, supply interruptions, or electrical abnormalities were reported.

## 2. Potential hardware failure modes

The following scenarios were analyzed conceptually. They were **not intentionally created or physically tested** in this capstone.

| Failure mode | Possible effect | Diagnostic approach |
|---|---|---|
| START input permanently LOW | START appears continuously pressed; no valid release-to-press sequence | With power removed, inspect switch wiring and check continuity |
| START input permanently HIGH | Physical START press is not detected | Verify switch connections and input transition |
| Open base resistor | Transistor receives no intended base current; LED remains OFF | Disconnect power and measure resistor continuity |
| Shorted base drive | Potential excessive Arduino output current | Disconnect power; inspect and correct wiring before further tests |
| Open collector/load path | LED remains OFF even when RUNNING is reported | Disconnect power; inspect LED polarity and series connections |
| Collector-emitter short | LED may remain energized despite a LOW command | Remove power immediately; investigate switching-device failure |
| Disconnected ground | Unpredictable or nonfunctional switching | Disconnect power; inspect common-ground continuity |
| Supply interruption | Controller resets to startup behavior | Inspect power connections and review startup messages |
| Microcontroller or firmware malfunction | Commanded state may not match physical output | Remove power; do not rely on firmware as a safety safeguard |

## 3. Diagnostic decision process

### Symptom: START does not enter RUNNING

1. Verify that the controller is STOPPED and no fault is active.
2. Confirm the START button has been released long enough to arm.
3. Inspect Serial Monitor for `START armed: button released`.
4. Disconnect power before inspecting the pushbutton wiring.
5. Verify D2 and GND connections and switch continuity.
6. Reapply power only after a safe wiring inspection.

### Symptom: Serial Monitor reports RUNNING but LED remains OFF

1. Stop the test and command STOP if the controller remains responsive.
2. Disconnect USB power.
3. Inspect the LED orientation, series resistor, transistor placement, and connecting jumpers.
4. Check component continuity or resistance only while unpowered.
5. Reconnect power after correcting any faults, then repeat the functional test.

### Symptom: LED remains ON after STOP or FAULT

1. Disconnect Arduino USB power immediately.
2. Do not depend on additional software commands to make the output safe.
3. With power removed, inspect for unintended wiring bridges or a damaged transistor.
4. Do not reconnect a real actuator or inductive load.
5. Resume testing only after identifying and correcting the cause.

### Symptom: RESET is rejected

1. Check whether the simulated fault condition remains active.
2. If the fault is active, investigate and resolve the underlying condition.
3. For the educational simulated fault, send `C` to clear the condition.
4. Send `R` to clear the fault latch and return to STOPPED.
5. Verify the output remains OFF until a fresh START.

## 4. Software limitations and potential improvements

### Debouncing

The controller uses a 50 ms debounce interval to reject brief changes in the START input.

This was sufficient for the observed manual tests. The project did not experimentally characterize contact bounce duration or electromagnetic interference susceptibility.

### Startup and restart prevention

The controller initializes STOPPED and requires a released START followed by a new press.

This behavior was verified through a USB power-restoration test while START remained held.

The output is configured LOW during firmware initialization, but the design does not include an independently verified hardware pull-down on the transistor base. Output behavior during every possible reset, bootloader, or microcontroller-failure condition has not been established.

### Fault handling

The fault condition and latch are represented by software state.

This is adequate for demonstrating state-machine logic, but it is not equivalent to an independently monitored safety interlock.

### Future improvements

- Add a dedicated hardware base pull-down after analyzing its effect on base drive.
- Test input response under controlled contact bounce and noise conditions.
- Add explicit fault diagnostics and event logging.
- Implement input and output plausibility checks.
- Evaluate a suitably mounted relay-driver circuit using verified component ratings.
- Introduce independent hardware protection before considering a real machine actuator.

## 5. Engineering lessons

1. Verify physical input contacts rather than assuming a pushbutton's pin connections.
2. Separate debounced input state from the requirement for a deliberate START event.
3. Treat fault clearance, fault-latch reset, and machine restart as separate actions.
4. Validate software state transitions against actual electrical output behavior.
5. Design startup behavior explicitly rather than assuming power restoration is safe.
6. Distinguish experimentally observed results from hypothetical hardware failures.
7. Never treat a software-only state machine as a substitute for safety-rated machine protection.

## Conclusion

The completed prototype demonstrated the expected behavior under all planned functional and electrical tests.

The troubleshooting analysis identifies likely failure mechanisms and establishes diagnostic procedures while clearly distinguishing observed behavior from untested scenarios.