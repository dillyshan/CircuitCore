# CircuitCore

A breadboard scanner for students learning to translate a schematic into physical connections. It measures the circuit first. A future comparison step will check that measured circuit against a separate reference.

**v0.1 · Two-node bench experiment · Hardware validation pending**

[Wiring and first test](hardware/first-test.md) · [Arduino sketch](firmware/Scanner/Scanner.ino) · [Bench log](experiments/results.csv) · [Design record](decisions.md)

## First research question

Can two monitored strips distinguish an open circuit, a jumper and a single resistor using the parts in two undergraduate circuits kits?

Drive one node through 10 kΩ and leave the other drive pin floating with its internal pull-up off. Both nodes have 10 kΩ to ground. The receiving node has just two significant current paths. Applying Kirchhoff’s current law gives

**Rx = 10 kΩ × (driven ADC count / receiving ADC count − 1)**

Using a ratio removes the need to know the exact USB voltage. The sketch repeats the test in reverse. Agreement provides a consistency check. Both estimates can still share the same bias.

## Evidence and limits

- The counts in the guide are predictions. No physical measurements have been recorded.
- Use only an isolated jumper or one loose resistor. Two parallel resistors can look like a single resistor. A low reading cannot prove a wire is present.
- Nominal resistor values provide a comparison without a meter. Independent accuracy and calibration remain unverified.
- Next steps are four-node scans, reconstruction of simple resistor networks, then a schematic view and reference comparison.

## Development history

For each revision, commit the wiring changes, firmware, raw readings, failures and interpretation together. Keep the original readings when a fault is fixed. Use a new trial number for the retest.

## Prior work

- [CircuitSense](https://www.dgp.toronto.edu/~bryanw/pdf/circuitsense.pdf) explored insertion sensing and component recognition.
- [Schematic-o-matic](https://github.com/nickbild/schematic-o-matic) maps breadboard connections to KiCad.
- [Toastboard](https://toastboard.com/) demonstrates instrumented breadboard debugging.
