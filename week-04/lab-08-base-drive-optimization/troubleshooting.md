# Lab 8 — Troubleshooting and Verification Log

**Course:** Mechatronics Preparatory Course
**Week:** 4
**Lab:** 8 — Transistor Base-Drive Optimization
**Date:** December 7, 2026

## 1. Purpose

Document the electrical verification procedures, observed behavior, diagnostic reasoning, and experimental limitations encountered while optimizing the base-drive resistance of an Arduino-controlled S8050 NPN transistor switch.

This log distinguishes actual observations from potential failure modes and engineering explanations.

**No hardware failure requiring circuit repair was reported during Lab 8.**

## 2. Initial Hardware Condition

The transistor-switching circuit from Lab 7 remained fully assembled before Lab 8 began.

The following conditions were confirmed:

- Arduino USB disconnected.
- Original 992 Ω base resistor installed.
- LED load and jumper connections retained.
- S8050 transistor remained in its previously verified position.
- Alternative 9.95 kΩ resistor available separately.
- Existing Arduino switching sketch available.

The circuit was visually inspected before applying power.

**Result:** Inspection passed without identifying a loose connection or wiring fault.

## 3. Verification 1 — Configuration A Base Resistance

### Procedure

With Arduino USB disconnected, resistance was measured between:

- J40: Arduino D8 side of the base resistor
- D36: S8050 base-side connection

### Result

| Parameter | Value |
|---|---:|
| Expected resistance | Approximately 992 Ω |
| Measured resistance | 993 Ω |
| Assessment | Pass |

The reading was consistent with the installed base resistor.

### Relevant Historical Observation

During Lab 7, the same base path initially produced an anomalous resistance reading of approximately 19.34 kΩ.

Subsequent verification in Lab 7 produced approximately 993 Ω without a reported wiring change.

The cause of the earlier discrepancy was not conclusively established. Probe contact or breadboard contact variability was considered a possible explanation.

During Lab 8, the first reported base-path check produced a normal 993 Ω reading.

**No recurrence of the earlier anomaly was observed.**

## 4. Verification 2 — Configuration A Supply-to-Ground Resistance

### Procedure

With Arduino USB disconnected, resistance was measured between:

- J28: Supply connection
- J45: Ground connection

### Result

**DMM display: OL**

### Interpretation

The measurement provided no indication of a direct low-resistance supply-to-ground short.

Because the circuit includes semiconductor junctions and remains connected to an unpowered Arduino, resistance readings can depend on meter characteristics and test polarity.

An OL reading alone is not proof that every circuit connection is correct, but it supported proceeding when combined with the visual and base-path checks.

## 5. Verification 3 — Configuration A Functional Operation

Arduino USB was connected after the unpowered checks passed.

The existing sketch alternated D8 HIGH and LOW at three-second intervals.

### Observations

- Arduino powered successfully.
- Serial Monitor alternated HIGH and LOW.
- LED followed the commanded output.
- At least three complete switching cycles were observed.
- No abnormal heating was reported.
- No repeated Arduino resets occurred.
- No USB communication problems were reported.

**Result:** Configuration A operated normally.

## 6. Verification 4 — Repeatability of Lab 7 Measurements

Configuration A used the original 992 Ω base resistor.

| Measurement | Lab 7 | Lab 8 |
|---|---:|---:|
| Collector-emitter voltage, OFF | 3.021 V | 3.017 V |
| Collector-emitter voltage, ON | 0.0080 V | 0.0086 V |
| Base-resistor voltage, ON | 3.579 V | 3.574 V |
| LED-resistor voltage, ON | 2.480 V | 2.477 V |
| Base-emitter voltage, OFF | 0.003 V | 0.0028 V |
| Base-emitter voltage, ON | 0.759 V | 0.759 V |

These measurements closely reproduced the earlier results.

### Interpretation

The agreement provided confidence that the initial circuit remained functional and that the baseline was suitable for comparison with Configuration B.

Small differences are consistent with ordinary measurement and operating-condition variability, although individual causes were not independently isolated.

## 7. Configuration B Hardware Modification

After completing Configuration A measurements:

1. DMM probes were removed.
2. Arduino USB was disconnected.
3. Arduino power indicator was confirmed OFF.
4. The 992 Ω base resistor was removed from A36–A40.
5. The measured 9.95 kΩ resistor was installed in the same positions.
6. Other circuit connections were left unchanged.
7. A visual inspection was performed.

**Result:** No loose connections or visible wiring concerns were reported.

## 8. Verification 5 — Configuration B Base Resistance

### Procedure

Resistance was measured between J40 and D36 with Arduino USB disconnected.

### Result

| Parameter | Value |
|---|---:|
| Expected resistance | Approximately 9.95 kΩ |
| Measured resistance | 9.95 kΩ |
| Assessment | Pass |

The result matched the separately measured resistor value.

This supported the conclusion that the replacement resistor and its connections were intact.

## 9. Verification 6 — Configuration B Supply-to-Ground Resistance

With Arduino USB disconnected, resistance was measured between J28 and J45.

**DMM display: OL, stable**

No direct supply-to-ground short was indicated.

The result was consistent with the earlier Configuration A safety check.

## 10. Verification 7 — Configuration B Functional Operation

After passing the unpowered checks, Arduino USB was connected.

### Observations

- Arduino powered normally.
- Serial Monitor alternated HIGH and LOW.
- LED switched OFF and ON correctly.
- At least three complete switching cycles were observed.
- LED brightness appeared unchanged from Configuration A.
- No abnormal heating, Arduino resets, or USB problems were reported.

**Result:** Configuration B operated normally.

## 11. Diagnostic Observation — Increased ON-State VCE

Changing the base resistor affected collector-emitter voltage.

| Configuration | ON-state VCE |
|---|---:|
| A: 992 Ω | 8.6 mV |
| B: 9.95 kΩ | 26.9 mV |

The increase was 18.3 mV.

### Interpretation

Reduced base drive increased the measured collector-emitter voltage, but the absolute ON-state value remained low.

This is consistent with the transistor continuing to operate in saturation under the tested conditions.

A larger ON-state VCE together with a substantial reduction in collector current would have suggested inadequate base drive.

That failure pattern was not observed.

## 12. Diagnostic Observation — Collector Current Stability

The calculated collector currents were:

| Configuration | Collector current |
|---|---:|
| A | 7.543 mA |
| B | 7.515 mA |

Collector current decreased approximately 0.36%.

### Interpretation

The current remained nearly constant even though base current decreased approximately 89.6%.

This supported the original hypothesis that Configuration A supplied more base drive than necessary for the particular LED load.

The experiment does not establish guaranteed saturation across device tolerances or temperature extremes.

## 13. Diagnostic Observation — Base-Emitter Voltage Change

| Configuration | ON-state VBE |
|---|---:|
| A | 0.759 V |
| B | 0.704 V |

The base-emitter voltage decreased by 55 mV.

### Interpretation

The lower base-emitter voltage is consistent with reduced forward base drive.

This also helps explain why the measured Configuration B base current differed slightly from the initial prediction, which assumed an unchanged VBE and Arduino output voltage.

Arduino D8 HIGH voltage was not independently measured during Lab 8, so its contribution to the difference was not isolated.

## 14. Diagnostic Observation — OFF-State Collector Voltage

Both configurations produced:

**VCE,OFF = 3.017 V**

This is below the nominal Arduino supply voltage.

### Possible Explanation

The OFF-state collector is connected to the supply through the LED and its current-limiting resistor.

Because the LED is nonlinear and the DMM has finite input resistance, attaching the meter can influence the measured collector voltage.

This is consistent with a meter-loading explanation previously considered during Lab 7.

However, the DMM input resistance and resulting meter current were not independently measured during Lab 8.

**The precise cause and magnitude of the OFF-state voltage difference remain unverified.**

The LED remained OFF as commanded, and the measured LED-resistor voltage was 0.000 V.

## 15. Potential Failure Modes Considered

The following are diagnostic scenarios, not faults observed during this lab.

| Potential issue | Possible indicator | Appropriate response |
|---|---|---|
| Open base-resistor connection | OL across intended base path | Disconnect power and inspect resistor seating |
| Wrong base resistor installed | Unexpected base-path resistance | Measure the resistor while unpowered |
| Supply-to-ground short | Stable near-zero resistance | Do not apply power; inspect wiring |
| Insufficient base drive | Elevated ON-state VCE and reduced collector current | Reevaluate base resistance and transistor specifications |
| Incorrect LED polarity | LED fails to illuminate | Disconnect power and verify orientation |
| Incorrect transistor connections | Unexpected switching or voltage readings | Check physical pinout and wiring |
| DMM in current mode across powered circuit | Risk of unintended short | Remove probes and restore voltage mode before testing |

## 16. Experimental Limitations

- Only one physical S8050 transistor was tested.
- Temperature dependence was not measured.
- Supply and D8 HIGH voltages were not independently remeasured.
- LED brightness was assessed visually.
- Collector and base currents were calculated indirectly.
- Switching transients were not captured.
- DMM measurement uncertainty was not quantified.
- No inductive relay load was connected.
- No fault was intentionally introduced during Lab 8.

## 17. Lessons Learned

1. A successful visual inspection should be supplemented by electrical checks.
2. Measuring resistance with power disconnected helps identify open or incorrect base paths.
3. Repeating baseline measurements supports confidence in comparisons.
4. Changing only one component improves the interpretability of an experiment.
5. A higher forced beta does not imply that the transistor's intrinsic current gain has increased.
6. Very low ON-state VCE can coexist with considerably reduced base current.
7. OFF-state voltage measurements can be influenced by the measuring instrument.
8. Successful operation with one device is not equivalent to guaranteed worst-case performance.
9. Troubleshooting documentation should distinguish verified facts from hypotheses.

## 18. Final Verification Status

| Verification | Final result |
|---|---|
| Configuration A base path | Passed |
| Configuration A supply-to-ground check | Passed |
| Configuration A LED switching | Passed |
| Configuration B base path | Passed |
| Configuration B supply-to-ground check | Passed |
| Configuration B LED switching | Passed |
| Abnormal operating behavior | None reported |
| Experimental data collection | Complete |
| Demonstration recording | Complete |
| Final Arduino USB state | Disconnected |

## 19. Conclusion

No circuit fault requiring repair was encountered during Lab 8.

The electrical checks, functional observations, and repeatable voltage measurements supported a controlled comparison between the original and optimized transistor base-drive configurations.

Configuration B achieved nearly the same collector current with substantially less base current, while maintaining a low collector-emitter ON voltage.

The experiment reinforced the value of systematic verification, controlled component changes, and evidence-based engineering conclusions.