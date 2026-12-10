# Lab 9 — Digital Input Characterization and Debouncing

## 1. Test Equipment

- ELEGOO Arduino Uno
- Breadboard and jumper wires
- START pushbutton
- Digital multimeter
- External pull-up resistor: 9.95 kΩ (isolated measurement)
- Arduino IDE and Serial Monitor, 9600 baud

## 2. Internal Pull-Up Measurements

Firmware configuration: `pinMode(START_PIN, INPUT_PULLUP)`

| Parameter | Measured result |
|---|---:|
| Arduino supply voltage | 4.46 V |
| D2, START released | 4.43 V |
| D2, START pressed | 0.00 V |
| Released input state | HIGH |
| Pressed input state | LOW |
| Press-and-release cycles | 3 |
| Additional transitions observed | None |

The Arduino supply voltage was recorded during the internal pull-up characterization. The 30 kΩ internal pull-up resistance used in calculations was an assumed nominal value, not an isolated measurement.

## 3. External Pull-Up Measurements

Firmware configuration: `pinMode(START_PIN, INPUT)`

| Parameter | Measured result |
|---|---:|
| External resistor, in-circuit measurement | 8.94 kΩ |
| External resistor, isolated measurement | 9.95 kΩ |
| D2, START released | 4.46 V |
| D2, START pressed | 0.000 V |
| Released input state | HIGH |
| Pressed input state | LOW |
| Press-and-release cycles | 3 |
| Additional transitions observed | None |

The in-circuit resistance measurement was lower than the isolated value, consistent with loading from connected circuitry.

## 4. Electrical Calculations

Calculations use a measured supply voltage of 4.46 V, a measured external resistance of 9.95 kΩ, and an assumed internal pull-up resistance of 30 kΩ.

| Calculated quantity | Value |
|---|---:|
| Maximum guaranteed LOW input voltage | 1.338 V |
| Minimum guaranteed HIGH input voltage | 2.676 V |
| Internal pull-up HIGH noise margin | 1.754 V |
| Internal pull-up LOW noise margin | 1.338 V |
| External pressed-state current | 0.44824 mA |
| Assumed internal pressed-state current | 0.14867 mA |
| External/internal current ratio | 3.015 |
| External resistor power, START pressed | 1.9992 mW |
| Percentage of hypothetical 0.25 W rating | 0.7997% |

### Hypothetical 50 µA Leakage Comparison

| Parameter | Internal 30 kΩ | External 9.95 kΩ |
|---|---:|---:|
| Voltage drop | 1.500 V | 0.4975 V |
| Resulting D2 voltage | 2.960 V | 3.9625 V |

These leakage-current results are analytical predictions, not direct bench measurements.

## 5. Physical Debounce Validation

Debounce interval: 50 ms, implemented using nonblocking `millis()` timing.

### Initial Single-Cycle Test

| Event | Timestamp |
|---|---:|
| RAW LOW | 138321 ms |
| DEBOUNCED LOW | 138371 ms |
| RAW HIGH | 138699 ms |
| DEBOUNCED HIGH | 138749 ms |

Press acceptance delay: 50 ms.

Release acceptance delay: 50 ms.

### Repeated-Cycle Test

- Physical cycles completed: 5
- Accepted LOW events: 5
- Accepted HIGH events: 5
- Additional RAW transitions reported: none
- Unexpected behavior: none

### Quick-Tap Testing

First quick-tap attempt:

- Final detected RAW LOW: 475500 ms
- DEBOUNCED LOW: 475550 ms
- RAW HIGH: 475590 ms
- DEBOUNCED HIGH: 475640 ms
- Press was accepted after 50 ms of observed stability.

Second quick-tap attempt:

- RAW LOW: 647761 ms
- DEBOUNCED LOW: 647811 ms
- RAW HIGH: 647865 ms
- DEBOUNCED HIGH: 647915 ms
- Press was accepted after 50 ms of observed stability.

Manual quick taps did not establish rejection of a sub-50 ms input.

## 6. Controlled Short-Pulse Simulation

A separate firmware sketch generated a 30 ms simulated LOW pulse using a logical test timeline.

| Event | Simulated timestamp |
|---|---:|
| RAW LOW | 100 ms |
| RAW HIGH | 130 ms |
| DEBOUNCED LOW | Not observed |
| DEBOUNCED HIGH | Not observed |

Result: the algorithm rejected the simulated 30 ms pulse because its LOW duration was shorter than the configured 50 ms stability interval.

Simulation timestamps represent logical time, not measured physical time.

## 7. Final Firmware Restoration Test

The physical-input debounce firmware was restored and uploaded successfully.

| Event | Timestamp |
|---|---:|
| RAW LOW | 38353 ms |
| DEBOUNCED LOW | 38403 ms |
| RAW HIGH | 38601 ms |
| DEBOUNCED HIGH | 38651 ms |

- Press acceptance delay: 50 ms
- Release acceptance delay: 50 ms
- RAW LOW duration: 248 ms
- Transistor-driven LED remained OFF.
- No unexpected behavior observed.

## 8. Experimental Limitations

- Millisecond timestamps do not resolve sub-millisecond contact transitions.
- Serial logging and polling can influence observable timing.
- Absence of extra RAW events does not prove absence of mechanical bounce.
- The internal pull-up resistance was assumed for comparison rather than directly measured.
- Supply voltage may vary between test conditions.
- The short-pulse simulation validated algorithm behavior, not physical switch characteristics.
- The Arduino demonstration is not a safety-rated industrial control system.

## 9. Conclusion

The internal and external pull-up configurations both produced valid digital input levels for the tested START switch. The 9.95 kΩ external pull-up increased pressed-state current compared with an assumed 30 kΩ internal pull-up while providing greater resistance to a specified leakage-current disturbance.

The nonblocking 50 ms debouncer produced consistent accepted transitions during physical testing and rejected a simulated 30 ms pulse. The original physical-input firmware was restored and verified successfully.