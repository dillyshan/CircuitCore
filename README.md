# CircuitCore

CircuitCore turns breadboard measurements into a live schematic. An Arduino Uno R3 probes the circuit, and a local browser dashboard draws the connections and records what changed.

**v0.5 adds polarity detection.** In the test below, a red LED measured 1.73 V in both orientations. CircuitCore detected the reversal because the direction of conduction changed.

| Anode at E15 | Anode at E10 |
|:---:|:---:|
| ![LED with cathode on the left](experiments/v0.5/dashboard/reverse.webp) | ![LED with cathode on the right and a polarity reversal in the log](experiments/v0.5/dashboard/reversal.webp) |

[View the nine live events](experiments/v0.5/events.csv) · [Read the test results](experiments/v0.5/README.md) · [See the wiring](hardware/four-node.md)

## Try it without hardware

Download the repository, extract it and open [CircuitCore-v0.5.html](software/CircuitCore-v0.5.html) in desktop Chrome. No installation or account is required for the dashboard.

1. Under **V0.5 tests**, switch between the two **LED** examples. Watch the vertical bar move to the cathode.
2. Choose **4.65 kΩ**, **10.80 nF** and **Empty** to see the different symbols.
3. Under **Network**, compare **Triangle** with **Two resistors**. These previews use recorded readings and leave the live log unchanged.

## Run it on an Uno

The dashboard reads the serial output from either sketch. Upload the sketch for the test you want.

| Goal | Sketch | Small breadboard |
|---|---|---|
| Identify one part and check polarity | [IdentifyV05.ino](firmware/IdentifyV05/IdentifyV05.ino) | E10 and E15, one resistor, uncharged nonpolar ceramic capacitor or ordinary two-lead LED |
| Reconstruct a resistor network | [Scanner.ino](firmware/Scanner/Scanner.ino) | Resistors only, across rows 10, 15, 20 and 25 |

1. With USB unplugged, build the [four-channel fixture](hardware/four-node.md). Each node uses a 10 kΩ drive resistor, a 10 kΩ pull-down and a 1 kΩ sense resistor. Power the Uno through USB only. Keep the test board isolated from other equipment and supplies.
2. Start with the test rows empty. Connect USB, upload the selected sketch in Arduino IDE and close Serial Monitor.
3. Open the local dashboard, click **Connect Arduino** and select the Uno port. Look for **LIVE** and an advancing timestamp. Both sketches use 115200 baud.
4. For the polarity test, follow the [red LED procedure](experiments/v0.5/README.md#repeat-the-polarity-test). Click **Disconnect** and unplug USB before every wiring change. Keep the same browser tab open.
5. Click **Export log** before refreshing or resetting memory. Single-part mode compares stable readings across reconnects. Network mode starts a new baseline after reconnecting.

## How it works

### One component

The Uno samples the voltage after a drive change, waits for it to settle and then drives the opposite side. A steady response in both directions suggests a resistor. A decaying response can indicate a capacitor. One-way conduction gives the diode orientation and an estimate of the forward voltage at the fixture's test current.

Circuit Memory waits for three consistent readings. In the [live session](experiments/v0.5/CircuitCore-history.json), it recorded a 4.70 kΩ resistor and a 10.71 nF capacitor. The instantaneous display continued updating after those events.

The diode test cannot identify LED colour or distinguish an LED from every other diode. A poor contact can look empty. A [mixed response](experiments/v0.5/serial/mixed-led.webp) pauses comparison. No independent meter was used for calibration. In particular, the tested 1 µF capacitor averaged about 795 nF in the combined sketch.

### Four-node resistor networks

The scanner drives one node at a time and measures all four voltages. The dashboard fits Kirchhoff’s current law to 16 ADC readings to estimate the six possible branch conductances. In the triangle below, N1 is isolated and the three resistors connect N2, N3 and N4.

![Earlier four-node test showing the measured resistor triangle](experiments/v0.2.1/triangle.webp)

Two nominal 4.7 kΩ resistors connected in parallel appeared as [one 2.379 kΩ branch](experiments/v0.2.1/parallel.webp). Circuit Memory uses changes in conductance to estimate what may have been added or removed. Different physical layouts can produce the same electrical response.

The network display targets roughly 1–47 kΩ per equivalent branch. Contact changes and unmonitored junctions can distort the inferred connections. Mixed resistor-capacitor networks and powered circuits are outside the scope of these tests.

## Project records

- [v0.5 · Diode polarity and combined identification](experiments/v0.5/README.md)
- [v0.4 · Single-component identification](experiments/v0.4/README.md)
- [v0.3 · Tracking resistor changes](experiments/v0.3/README.md)
- [v0.2.1 · Network scans and bench results](experiments/v0.2.1/README.md)
- [Design decisions](decisions.md) · [Change history](CHANGELOG.md)

## Related work

[CircuitSense](https://www.dgp.toronto.edu/~bryanw/pdf/circuitsense.pdf) explored component recognition, [Schematic-o-matic](https://github.com/nickbild/schematic-o-matic) maps connections to KiCad, and [Toastboard](https://toastboard.com/) explored instrumented breadboard debugging.
