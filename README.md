# CircuitCore · v1.0

**Which lead is in the wrong row?** CircuitCore uses an Arduino Uno R3 to measure a resistor network on six breadboard rows. A local dashboard draws the inferred connections beside a reference schematic and suggests which rows to check.

| Measured on the breadboard | Designed in KiCad 10 |
|---|---|
| ![Scan showing the misplaced 2.2 kΩ resistor](experiments/v0.8/screenshots/misplaced.webp) | ![KiCad render of the proposed Rev B shield](hardware/v1.0/renders/angle.webp) |
| The scanner identified a possible lead on row 25 instead of row 30. | The shield consolidates the same six sensing channels into a two-layer PCB. |

**Release status** — The breadboard prototype was built and tested. The Rev B shield is a digital design. Fabrication, mechanical fit and electrical testing of the PCB remain unverified.

[Dashboard](software/CircuitCore-v1.0.html) · [One-minute demo](DEMO.md) · [Schematic](hardware/v1.0/CircuitCoreShield/Schematic.pdf) · [Bench results](experiments/v0.9/README.md)

## Try the recorded measurements

Download the project and open **software/CircuitCore-v1.0.html** locally in desktop Chrome. The file includes recorded data and the PCB gallery. No server or Arduino is needed for replay.

1. Under **Bench**, choose **Misplaced lead**. A measured 2.215 kΩ path joins rows 25 and 35. The expected 2.2 kΩ path joins rows 30 and 35. One misplaced lead could explain both differences.
2. Choose **Chain**, then **Closed loop**. The latter adds a sixth branch from row 35 back to row 10. Check the 15 possible node pairs against the reference.
3. Open **Explore the shield & bench results**. Switch between the three KiCad views and inspect the filter comparison computed from the final study's 20 recorded ADC matrices.

The **Simulations** buttons use idealized data. Bench replays and simulations are separate from live USB measurements.

## How it works

The Uno drives D2 through D7 high one at a time while holding the other five outputs low. Sampling A0 through A5 in each state gives 36 ADC counts. The browser uses Kirchhoff’s current law and least squares to estimate the conductance of each of 15 possible branches. It accounts for the different resistor values on the two added channels.

The live display takes a three-scan median after readings stabilize. The wiring guide pairs discrepancies that share a row and have compatible resistances. When multiple placements fit, the guide flags the ambiguity.

## What the bench tests established

| Experiment | Result |
|---|---|
| [Five network comparisons](experiments/v0.8/README.md) | Replayed all 75 saved pair classifications, including a deliberately misplaced lead. |
| [Four repeatability studies](experiments/v0.9/README.md) | Both models matched the six-resistor loop within 10% on 80 of 80 scans. |
| [Empty-board adjustment](experiments/v0.9/results.csv) | Mean absolute deviation from nominal was 0.691% standard and 0.636% adjusted. Adjustment helped in three of four runs. |
| [Matched-window filtering](experiments/v0.9/screenshots/filter.webp) | The five-scan mean reduced spread on all six branches in each run. The live diagram keeps the faster three-scan median. |

The 80 scans measured a single loop design across four runs. These results describe repeatability and agreement with marked values. No independent meter calibration was available. The provisional comparison range is 1–47 kΩ per equivalent branch. Parallel parts, unmonitored junctions and loose contacts can lead to ambiguous results.

## Rev B shield

[KiCad project](hardware/v1.0/CircuitCoreShield/CircuitCoreShield.kicad_pro) · [Pin map and assembly notes](hardware/v1.0/CircuitCoreShield/README.md) · [BOM](hardware/v1.0/CircuitCoreShield/BOM.csv) · [Gerbers and drill file](hardware/v1.0/CircuitCore-RevB-Gerbers.zip)

The 49 × 53.4 mm layout includes 18 resistors, four underside headers, six test pads and a six-position socket. [ERC](hardware/v1.0/CircuitCoreShield/checks/ERC.txt) and [DRC](hardware/v1.0/CircuitCoreShield/checks/DRC.txt) reported zero violations under the project settings, with no unconnected pads or schematic parity issues. The [paper template](hardware/v1.0/CircuitCoreShield/Fit-check.pdf) is available for a future fit check. The manufacturing files are archived for review.

## Use the breadboard prototype

1. Disconnect USB and assemble the [six-node fixture](hardware/six-node.md). Leave the white test board empty apart from its six node leads. Use only unpowered resistor networks with no external supplies.
2. Upload [ScannerV08.ino](firmware/ScannerV08/ScannerV08.ino) to the Uno. Close Serial Monitor and click **Connect Arduino** in the dashboard. The serial speed is 115200 baud.
3. Select **Empty board**. Expect diagonal readings near 512 and the other readings near zero. Capture an empty profile for your own fixture before using the adjusted estimates.
4. Disconnect and unplug USB before changing parts. Follow the [bench sequence](experiments/v0.8/README.md) and select the matching reference after reconnecting.
5. For a stable loop, choose **Closed loop**, click **Run 20 scans** and then **Export study**. Save comparison exports a single snapshot.

## Verification and history

The [browser test](experiments/v1.0/replay_test.py) needs Python, Playwright and Chromium. Run it from the repository root after installing the dependencies. The [independent numerical test](experiments/v0.9/replay_test.py) uses NumPy.

```sh
python -m pip install numpy playwright
python -m playwright install chromium
python experiments/v1.0/replay_test.py
python experiments/v0.9/replay_test.py
```

Earlier milestones included resistor scanning, circuit change history, single-component identification, reference comparison and lead diagnostics. v0.8 expanded to six nodes, v0.9 added repeatability studies and v1.0 packages the digital shield and offline demo. The live scanner firmware remains ScannerV08.

## Related work

[CircuitSense](https://www.dgp.toronto.edu/~bryanw/pdf/circuitsense.pdf) explored component recognition, [Schematic-o-matic](https://github.com/nickbild/schematic-o-matic) maps connections to KiCad, and [Toastboard](https://toastboard.com/) explored instrumented breadboard debugging.
