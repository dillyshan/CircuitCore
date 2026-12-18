# CircuitCore

A four-node breadboard scanner that turns electrical measurements into a live resistor schematic. An Arduino Uno R3 probes the network, and a local browser dashboard estimates the connections without a camera or a reference schematic.

![Live reconstruction of a three-resistor triangle](experiments/v0.2.1/triangle.webp)

## Run the scanner

1. Follow the [four-channel wiring guide](hardware/four-node.md). Use only loose resistors on an unpowered test board.
2. Upload [Scanner.ino](firmware/Scanner/Scanner.ino) to the Uno. Close Serial Monitor.
3. Open [CircuitCore.html](software/CircuitCore.html) from your local checkout in desktop Chrome. Select **Connect Arduino** and choose the Uno port. Look for **LIVE** and an advancing timestamp.
4. For a hardware-free demonstration, choose **Replay triangle**, then **Replay two resistors** while disconnected. Replay uses recorded data.

## How it works

The scanner drives one node at a time through 10 kΩ and measures all four node voltages. A least-squares fit of Kirchhoff’s current law estimates six possible branch conductances from 16 ADC readings. The display shows an equivalent network. Two parallel resistors share one branch.

## Bench results

| Test | Observed result |
|---|---|
| [Remove one triangle edge](experiments/v0.2.1/removal.webp) | Two branches remained. The indirect path was omitted. |
| [Four-node chain](experiments/v0.2.1/chain-final.webp) | 2.164, 3.281 and 4.764 kΩ after reseating. An earlier scan deviated by up to 11.64%. |
| [Star](experiments/v0.2.1/star.webp) | All three branches met at N3. |
| [Parallel pair](experiments/v0.2.1/parallel.webp) | Two nominal 4.7 kΩ resistors appeared as one 2.379 kΩ branch. |

See the [bench record and raw scans](experiments/v0.2.1/README.md), [design decisions](decisions.md) and [change history](CHANGELOG.md).

## Limits

The dashboard targets roughly 1–47 kΩ per equivalent branch. Thresholds are provisional. Contact variation, hidden junctions and resistor tolerances can affect the fit. Results compare against nominal values without independent meter calibration. The scanner cannot establish circuit safety or powered functionality.

## Related work

[CircuitSense](https://www.dgp.toronto.edu/~bryanw/pdf/circuitsense.pdf) explored component recognition, [Schematic-o-matic](https://github.com/nickbild/schematic-o-matic) maps connections to KiCad, and [Toastboard](https://toastboard.com/) explored instrumented breadboard debugging.
