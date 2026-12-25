# CircuitCore

**Does the breadboard match the schematic?** An Arduino Uno R3 scans six selected breadboard rows. CircuitCore draws the equivalent resistor network, compares all 15 possible connections with a reference and suggests which leads to inspect.

![Six detected branches beside the intended resistor loop](experiments/v0.8/screenshots/loop.webp)

## How steady are the readings?

Across four closed-loop studies, all 80 scans matched the six expected branches within 10%. The five-scan mean reduced measurement spread on every branch in each run. CircuitCore keeps the three-scan median for live wiring checks because a longer window can delay a change.

[Results, raw ADC data and replay tests](experiments/v0.9/README.md) · [Measurement Lab screenshot](experiments/v0.9/screenshots/filter.webp)

## Try it without hardware

Download the repository and open [CircuitCore-v0.9.1.html](software/CircuitCore-v0.9.1.html) locally in desktop Chrome. Under **Bench**, click **Misplaced lead**. The scanner found about 2.22 kΩ between rows 25 and 35. The reference expects 2.2 kΩ between 30 and 35. A single lead on row 25 could explain both differences.

Choose **Chain** to see the intended wiring, then **Closed loop** to see a sixth resistor joining the ends. These buttons replay recorded ADC counts. The separate simulation buttons use idealized inputs.

## Run a live scan

1. With USB disconnected, assemble the [six-channel fixture](hardware/six-node.md). Leave the white board empty except for the six node leads.
2. Upload [ScannerV08.ino](firmware/ScannerV08/ScannerV08.ino) to the Uno. Close Serial Monitor and click **Connect Arduino** in the dashboard.
3. Select **Empty board**. Check the six diagonal readings near 512 and all other readings near zero. Wait for three consistent scans.
4. Disconnect and unplug USB before changing components. Follow the [bench sequence](experiments/v0.8/README.md), reconnect and choose the appropriate reference.
5. Use **Save comparison** for a snapshot or **Export log** for the change history.

For four-node Scanner firmware use the v0.7 dashboard. The separate IdentifyV05 sketch still supports single parts across rows 10 and 15.

6. For a repeatability study, choose **Closed loop** with the six-resistor loop installed, wait for three stable scans and click **Run 20 scans**. **Export study** saves raw readings, estimates and filter comparisons.

## What the measurements show

Each of six drive states yields six ADC readings. The browser fits 15 conductances to the 36 current-balance equations, including the different drive and pull-down resistors on N5 and N6. The saved closed-loop scan found six expected branches and no extras. Their mean absolute deviation from nominal was 0.82%. This figure includes component tolerance and is not an independently calibrated accuracy rating.

CircuitCore covers unpowered resistor networks with accessible junctions. The provisional comparison range is 1–47 kΩ per equivalent branch. Parallel parts can appear as one branch. Hidden junctions, loose contacts and paths outside the range can change the result. A suggested move is a hypothesis to check.

## Project records

- [v0.9 · Repeatability, empty-board adjustment and filtering](experiments/v0.9/README.md)
- [v0.8 · Six-node wiring, five comparisons and automated replay](experiments/v0.8/README.md)
- [v0.7 · Lead placement and ambiguity checks](experiments/v0.7/README.md)
- [v0.6 · Reference comparison, live captures and automated browser tests](experiments/v0.6/README.md)
- [v0.5 · Diode polarity and combined identification](experiments/v0.5/README.md)
- [v0.4 · Single-component identification](experiments/v0.4/README.md)
- [v0.3 · Tracking resistor changes](experiments/v0.3/README.md)
- [v0.2.1 · Network scans and bench results](experiments/v0.2.1/README.md)
- [Design decisions](decisions.md) · [Change history](CHANGELOG.md)

## Related work

[CircuitSense](https://www.dgp.toronto.edu/~bryanw/pdf/circuitsense.pdf) explored component recognition, [Schematic-o-matic](https://github.com/nickbild/schematic-o-matic) maps connections to KiCad, and [Toastboard](https://toastboard.com/) explored instrumented breadboard debugging.
