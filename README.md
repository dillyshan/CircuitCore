# CircuitCore

**Does the breadboard match the schematic?** CircuitCore uses an Arduino Uno R3 to measure a four-node resistor network. A local browser dashboard draws the inferred circuit beside a reference, flags differences and suggests which breadboard rows to inspect.

![CircuitCore identifies a possible misplaced 2.2 kΩ lead on row 15](experiments/v0.7/screenshots/lead-2200.webp)

## Can one misplaced lead explain two differences?

On the bench, CircuitCore found 2.172 kΩ across rows 10 and 15. The schematic called for 2.2 kΩ across rows 10 and 20. Moving the lead from row 15 to row 20 cleared both differences. [See the corrected scan](experiments/v0.7/screenshots/corrected.webp).

Open [CircuitCore-v0.7.html](software/CircuitCore-v0.7.html) locally and choose **Misplaced lead** to compare a recorded chain against a star. Switch **Reference** to **Three-resistor chain** to see why the same measurements match a different design.

The guide checks for a shared row and compatible resistance. If several moves fit, it flags ambiguity. If none fit, it leaves the individual branch checks visible. Equivalent resistance cannot uniquely identify a physical part.

[Five live checks and replay instructions](experiments/v0.7/README.md) · [Bench results](experiments/v0.6/README.md) · [Wiring guide](hardware/four-node.md) · [Comparison data](experiments/v0.6/branches.csv)

## Try the three-fault demo

1. Download and extract the repository. Open [CircuitCore-v0.7.html](software/CircuitCore-v0.7.html) locally in desktop Chrome.
2. Under **Replay**, click **Three faults**. The dashboard loads the measured voltages and reference from the [final bench capture](experiments/v0.6/exports/three-differences.json) at 10% tolerance.
3. Select **Edit reference**. Change N1 ↔ N2 to **2.2**, set N4 ↔ N1 to **6.2**, and clear N1 ↔ N3. Leave the other fields unchanged. Click **Apply reference**.

The same scan now matches. This exercise changes the intended circuit while keeping all 16 voltage readings fixed. The browser runs the comparison locally without an Arduino or a server.

## What changed in v0.6

Each of the six node pairs can have a target resistance or be left open. The dashboard compares estimated branch values against those targets and highlights missing, unexpected and wrong-value branches.

| Rows | Reference | Saved estimate | What to check |
|---|---:|---:|---|
| 10 ↔ 15 | 4.7 kΩ | 2.172 kΩ | Wrong value. Check the resistor bands and parallel paths. |
| 10 ↔ 20 | 2.2 kΩ | Open | Missing. Check both leads and the row numbers. |
| 10 ↔ 25 | Open | 6.066 kΩ | Unexpected. Look for an extra connection. |

The other three pairs agreed with the reference. The screenshot and export show successive scans, so the last digits differ slightly. The [test record](experiments/v0.6/README.md) explains how the board was wired and how the reference changed.

## Run a live scan

| Goal | Uno firmware | Small breadboard |
|---|---|---|
| Compare a network with a reference | [Scanner.ino](firmware/Scanner/Scanner.ino) | Resistors only, on rows 10, 15, 20 and 25 |
| Check one part or diode polarity | [IdentifyV05.ino](firmware/IdentifyV05/IdentifyV05.ino) | One resistor, uncharged nonpolar ceramic capacitor or ordinary two-lead LED across E10 and E15 |

1. Unplug USB and build the [four-channel fixture](hardware/four-node.md). Each node has a 10 kΩ drive resistor, a 10 kΩ pull-down and a 1 kΩ sense resistor. Use USB power for the Uno only. Keep the test board isolated from other supplies and instruments.
2. Start with empty test rows. Plug in the Uno, upload the selected sketch and close Serial Monitor.
3. Open the dashboard, click **Connect Arduino** and select the Uno. Both sketches use 115200 baud. For a network, choose **Empty board** and wait for three consistent scans.
4. Click **Disconnect** and unplug USB before changing parts. Follow the [three-resistor test](experiments/v0.6/README.md#reproduce-the-network-tests) and reconnect. Select the matching reference.
5. Use **Save comparison** for the scan, targets, estimated values and suggestions. **Export log** saves the separate Circuit Memory history.

## How it works

The scanner drives one node at a time while sampling all four nodes. The browser uses Kirchhoff’s current law and a least-squares fit to estimate six branch conductances from 16 ADC counts. The live comparison uses the median of three consistent scans. The default 10% tolerance is adjustable.

The diagram shows an equivalent network. Two [parallel 4.7 kΩ resistors](experiments/v0.2.1/parallel.webp) appeared as one 2.379 kΩ branch. Hidden junctions, loose contacts and parts outside the working range can obscure the physical layout. The provisional network range is 1–47 kΩ per branch. The bench tests used nominal values without independent meter calibration.

Single-part mode also samples the early voltage decay and checks conduction in both directions. It can detect [reversed LED polarity](experiments/v0.5/dashboard/reversal.webp). It cannot identify LED colour. Mixed-component networks and powered circuits are outside the scope of this prototype.

## Project records

- [v0.7 · Lead placement and ambiguity checks](experiments/v0.7/README.md)
- [v0.6 · Reference comparison, live captures and automated browser tests](experiments/v0.6/README.md)
- [v0.5 · Diode polarity and combined identification](experiments/v0.5/README.md)
- [v0.4 · Single-component identification](experiments/v0.4/README.md)
- [v0.3 · Tracking resistor changes](experiments/v0.3/README.md)
- [v0.2.1 · Network scans and bench results](experiments/v0.2.1/README.md)
- [Design decisions](decisions.md) · [Change history](CHANGELOG.md)

## Related work

[CircuitSense](https://www.dgp.toronto.edu/~bryanw/pdf/circuitsense.pdf) explored component recognition, [Schematic-o-matic](https://github.com/nickbild/schematic-o-matic) maps connections to KiCad, and [Toastboard](https://toastboard.com/) explored instrumented breadboard debugging.
