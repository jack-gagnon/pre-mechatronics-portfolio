# Pre-Lab Predictions — Stage 1C

*Reconstructed from the Stage 1C answers recorded in the course conversation. This section was restored after the experiment and is not the original, untouched pre-lab document.*

## Prediction 1 — START Released

With Arduino D2 configured as `INPUT_PULLUP` and the START switch released, D2 should be pulled toward the supply voltage.

- Predicted D2 voltage: approximately 5.00 V, assuming nominal USB supply.
- Predicted digital state: HIGH.
- Expected current through the ideal open switch: approximately 0 A.

## Prediction 2 — START Pressed

Pressing START connects D2 to ground.

- Predicted D2 voltage: approximately 0 V.
- Predicted digital state: LOW.

The internal pull-up resistor limits the current flowing from the supply through the closed switch to ground.

## Prediction 3 — Internal Pull-Up Current

Assuming a nominal internal pull-up resistance of 30 kΩ and a supply of 5.00 V:

\[
I = \frac{5.00\text{ V}}{30{,}000\ \Omega}
\]

Predicted pressed-state current: approximately **0.167 mA**, or **167 µA**.

Predicted released-state switch current: approximately **0 µA**, assuming an ideal open switch and neglecting leakage.

## Prediction 4 — External Pull-Up Current

Using the measured external resistor value of 9.95 kΩ and a nominal 5.00 V supply:

\[
I = \frac{5.00\text{ V}}{9{,}950\ \Omega}
\]

Predicted pressed-state current: approximately **0.503 mA**, or **503 µA**.

The predicted external-to-internal current ratio is approximately **3.02**.

## Prediction 5 — Persistent Unexpected LOW

If D2 remains LOW while START is released, investigate a possible unintended connection to ground, incorrectly positioned pushbutton, loose wiring, or wiring fault.

Disconnect Arduino power before using the DMM's resistance or continuity mode to inspect the switch and connections.

Do not assume the microcontroller is defective before checking the external circuit.

---

*Post-lab reconciliation follows below.*
---

## Post-Lab Prediction Reconciliation

### Original Assumptions

The pre-lab calculations used:

- Nominal Arduino supply voltage: 5.00 V
- Assumed internal pull-up resistance: 30 kΩ
- Measured external pull-up resistance: 9.95 kΩ
- Ideal closed-switch voltage: approximately 0 V

The internal pull-up resistance was not independently measured.

### Predicted vs. Observed Input Voltages

| Parameter | Original prediction | Experimental result |
|---|---|---|
| D2, internal pull-up, START released | Approximately supply voltage | 4.43 V |
| D2, internal pull-up, START pressed | Approximately 0 V | 0.00 V |
| D2, external pull-up, START released | Approximately supply voltage | 4.46 V |
| D2, external pull-up, START pressed | Approximately 0 V | 0.000 V |

Measured Arduino supply voltage during characterization: 4.46 V.

Both pull-up configurations produced the expected HIGH and LOW states.

### Pull-Up Current Reconciliation

| Parameter | Original prediction at 5.00 V | Revised calculation at 4.46 V |
|---|---:|---:|
| Internal pull-up current, 30 kΩ assumed | 0.167 mA | 0.149 mA |
| External pull-up current, 9.95 kΩ | 0.503 mA | 0.448 mA |
| External/internal current ratio | 3.015 | 3.015 |

The revised current values are analytical calculations, not direct current measurements.

The approximately 10.8% reduction in supply voltage from the nominal 5.00 V assumption produces the same proportional reduction in calculated pressed-state current when resistance is held constant.

### In-Circuit Resistance Investigation

The installed external resistor initially measured 8.94 kΩ while connected to the unpowered Arduino circuit.

After lifting one resistor lead and measuring the component in isolation, the DMM displayed 9.95 kΩ.

The isolated measurement agrees with the pre-lab resistor value.

The discrepancy is consistent with an additional measurement path through connected circuitry. The exact alternate path was not independently established.

### Debouncing Results

The 50 ms software debounce interval was validated using physical START presses and a deterministic simulation.

Physical press-and-release tests produced accepted transitions 50 ms after the corresponding detected RAW transitions.

Five repeated cycles produced five accepted LOW events and five accepted HIGH events.

Two manual quick taps were accepted because their observed LOW durations exceeded the configured debounce interval.

A separate simulated 30 ms LOW pulse was rejected, with no DEBOUNCED transitions reported.

### Final Assessment

The original electrical predictions were consistent with the observed HIGH/LOW input behavior.

Differences between nominal and revised pull-up currents were explained by the measured USB supply voltage.

The physical and simulated tests demonstrated the intended software-debounce behavior under the tested conditions.

The absence of additional RAW transitions during some tests does not prove that the mechanical button was bounce-free.