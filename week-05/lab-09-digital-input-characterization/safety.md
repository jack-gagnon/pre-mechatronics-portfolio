# Lab 9 — Safety Record

## Laboratory

**Experiment:** Digital Input Characterization and Software Debouncing

**Platform:** ELEGOO Arduino Uno, breadboard, START pushbutton, and digital multimeter

**Operating supply:** Arduino USB power, nominal 5 V

**Measured supply voltage:** 4.46 V during input characterization

**Purpose:** Compare internal and external digital-input pull-ups and verify a nonblocking software debouncer.

---

## 1. Electrical Safety Boundaries

The experiment was limited to the Arduino's low-voltage USB-powered circuitry.

No mains-voltage wiring, external motor supply, energized relay contacts, or industrial loads were used.

All circuit changes were performed with Arduino USB power disconnected.

The existing Week 4 transistor-driven LED circuit remained installed but was electrically isolated from its positive supply during the external pull-up and debouncing experiments.

The bare relay was not connected or energized.

## 2. Pre-Power Inspection

Before applying power to the external pull-up configuration, the following conditions were verified:

| Inspection item | Result |
|---|---|
| External 9.95 kΩ resistor installed at A50–A54 | Verified |
| Arduino 5 V connected to E50 | Verified |
| Signal jumper E54 to H14 | Verified |
| Arduino D2 connected to J14 | Verified |
| Arduino GND connected to J16 | Verified |
| START pushbutton wiring unchanged | Verified |
| Week 4 LED supply disconnected at J28 | Verified |
| Transistor and LED components otherwise unchanged | Verified |
| No loose conductors or visible unintended shorts | Verified |
| DMM probes removed before power-up | Verified |

The Arduino was powered only after these checks were completed.

## 3. Digital Multimeter Precautions

### Powered Voltage Measurements

- The DMM was set to DC voltage mode.
- Black test lead was inserted into COM.
- Red test lead was inserted into the voltage/resistance socket.
- The probe tips were positioned carefully to avoid bridging adjacent conductors.
- D2 voltage was measured between H14 and H16.
- Arduino supply voltage was measured between J28 and J45 during the internal pull-up portion of the lab, before the Week 4 LED supply at J28 was disconnected.
- DMM probes were removed after measurement.

### Unpowered Resistance and Continuity Measurements

- USB power was disconnected before measuring resistance or continuity.
- The Arduino power indicator was verified OFF.
- The DMM was switched to the appropriate resistance or continuity mode.
- START continuity was checked with the button released, pressed, and released again.
- The resistor's isolated value was confirmed by lifting one lead only while unpowered.

### Prohibited Practices

- Do not measure resistance or continuity on the powered circuit.
- Do not connect a current-mode meter directly between 5 V and ground.
- Do not move meter leads into a current socket for voltage measurement.
- Do not change breadboard wiring while USB power is connected.
- Do not allow loose, energized jumper ends to contact other conductors.

## 4. Pull-Up Resistor Safety

The measured external pull-up resistance was 9.95 kΩ.

Using the measured 4.46 V supply, the expected current through the resistor while START was pressed was approximately 0.448 mA.

The calculated pressed-state power dissipation was approximately 2.00 mW.

This is approximately 0.80% of a hypothetical 0.25 W resistor rating.

The calculation indicates low resistor dissipation under the tested conditions. The resistor's actual rating should be confirmed when making component-selection decisions.

## 5. Transistor-Driver Isolation

The Week 4 S8050 transistor and associated LED hardware remained on the breadboard.

During the external pull-up experiment:

- The LED's positive supply connection at J28 was disconnected.
- The former 9.95 kΩ transistor-base resistor was removed and repurposed.
- Arduino D8 was configured as an OUTPUT and explicitly driven LOW.
- The LED remained OFF throughout the experiment.
- No actuator or motor was energized.

The disconnected supply was a physical isolation measure for the demonstration load. It was not a validated safety-rated isolation system.

## 6. Firmware and Software Precautions

The Arduino input configuration was changed from `INPUT_PULLUP` to `INPUT` after installing the external resistor.

This avoided intentionally enabling the internal pull-up in parallel with the external pull-up.

The debouncer used:

- Raw digital-input sampling.
- A 50 ms stability interval.
- Nonblocking elapsed-time comparisons using `millis()`.
- Separate raw and accepted input states.
- Explicitly inactive D8 output.

The firmware was compiled before uploading.

Initial startup behavior was checked before pressing START.

## 7. Simulation Safety and Limitations

A separate sketch simulated a 30 ms LOW pulse using logical test timestamps.

The simulation did not require modifications to the physical wiring or activation of the LED driver.

The simulation validated the software algorithm's response to a defined input sequence, not the duration of actual mechanical contact bounce.

## 8. Industrial Safety Limitations

The Arduino, breadboard, jumper wiring, pushbutton, and software debounce implementation were used for education and prototyping.

They are not safety-rated equipment.

The software must not be relied upon as the sole means of stopping hazardous machinery or preventing unexpected motion.

Real industrial emergency-stop and protective functions require appropriately designed and validated safety-related control systems, selected according to the machine's hazards and applicable requirements.

A software debounce interval also introduces input-response delay and should be evaluated separately for ordinary operator commands and safety functions.

## 9. Final Condition

At the end of the firmware restoration test:

- Physical-input debounce firmware was installed.
- External 9.95 kΩ pull-up remained connected.
- START was released.
- D2 reported HIGH.
- The transistor-driven LED remained OFF.
- No unexpected electrical behavior was observed.

USB power remained connected at the time of the final functional verification.

The circuit should be powered down before further wiring changes, component removal, or storage.

## 10. Safety Conclusion

The laboratory was completed using low-voltage, current-limited input circuitry, unpowered resistance checks, controlled firmware changes, and documented pre-power inspections.

Measured and simulated results supported the intended educational behavior. No safety-rated machine-control capability was claimed.