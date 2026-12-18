# CircuitCore development history

## v0.2.1 · 2026-12-17

- Fixed schematic rendering and verified the live triangle, removal, independent pairs, chain, star and parallel cases.
- Documented four-channel wiring, early failures and measured deviations.

## v0.2 · 2026-12-17

- Expanded the Uno scan to four drives and four ADC inputs.
- Added a local dashboard with serial, paste and replay modes and a six-branch conductance fit.

## v0.1.1 · 2026-12-17

- Reduced the jumper threshold to two counts and recorded [two-node tests](experiments/2026-12-17/README.md).

## v0.1 · 2026-12-17

- Documented a two-node scanner using the MB-104 and an 830-point test board.
- Added an Uno R3 sketch for forward and reverse measurements.
- Checked classification logic with synthetic ADC inputs for open, low resistance, 4.7 kΩ, 10 kΩ and a wiring fault.
- Physical verification and independent calibration remain pending. The experiment log contains no simulated readings.
