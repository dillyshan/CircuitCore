# v0.6 · Reference schematic comparison

**24 December 2026 · Arduino Uno R3 · Four monitored rows · 10% comparison tolerance**

The same four-resistor loop produced an unexpected branch, a complete match and multiple discrepancies as the reference changed. This let us check whether the verdict followed the intended circuit while the physical connections stayed fixed.

| Three-resistor reference | Four-resistor reference |
|---|---|
| ![Extra connection on the left](screenshots/unexpected.webp) | ![Same wiring, accepted fourth branch](screenshots/custom.webp) |

## Evidence

Each screenshot links to one live state. Four cases also have original JSON exports, renamed by case with contents unchanged. The JSON captures were taken at slightly different times from the screenshots. The two-difference capture is an intermediate reference edit.

| Screenshot | Test condition | Observed outcome | Export |
|---|---|---|---|
| [Empty](screenshots/empty.webp) | No test parts, empty target | Six open pairs | — |
| [Chain](screenshots/chain.webp) | 2.2, 3.3 and 4.7 kΩ in sequence | Three matches, other pairs open | — |
| [Removed middle part](screenshots/missing.webp) | No connection between rows 15 and 20 | Missing N2 ↔ N3 | [JSON](exports/missing.json) |
| [Substituted part](screenshots/wrong-value.webp) | 6.2 kΩ in place of 3.3 kΩ | Wrong value, 6.316 kΩ estimated | — |
| [Extra branch](screenshots/unexpected.webp) | Chain plus 6.2 kΩ across rows 10 and 25 | Unexpected N4 ↔ N1 | [JSON](exports/unexpected.json) |
| [Custom loop](screenshots/custom.webp) | Add 6.2 kΩ to the reference | Four matches, both diagonals open | [JSON](exports/custom.json) |
| [Intermediate edit](screenshots/two-differences.webp) | Change top target and require a diagonal | One wrong value and one missing branch | — |
| [Three differences](screenshots/three-differences.webp) | Also remove N4 ↔ N1 from the reference | Wrong, missing and unexpected together | [JSON](exports/three-differences.json) |

[Full precision branch table](branches.csv) contains 24 rows from the four exports. [Screenshot transcriptions](screenshot-scans.json) contain ADC matrices and expected labels read from the eight screenshots. The pair order is N1–N2, N2–N3, N3–N4, N4–N1, N1–N3, N2–N4. Each ADC matrix has drive rows D2 through D5 and sense columns N1 through N4. A null target means open.

## Reproduce the network tests

Use the existing [protected fixture](../../hardware/four-node.md), [Scanner sketch](../../firmware/Scanner/Scanner.ino) and [v0.6 dashboard](../../software/CircuitCore-v0.6.html). Leave the four measurement jumpers in place. Disconnect the dashboard and unplug USB before every physical edit. Use only loose resistors on the isolated test board.

1. Verify the empty board, then select **Three-resistor chain**. Fit 2.2 kΩ at E10–D15, 3.3 kΩ at E15–D20 and 4.7 kΩ at E20–E25.
2. Remove the middle resistor. Check the missing branch. Insert a 6.2 kΩ resistor in those holes and check the wrong value.
3. Restore the original middle resistor. Place the 6.2 kΩ resistor across D10–D25. The chain reference should flag the extra path.
4. Keep the board unchanged. Apply the custom references below in sequence. Leave dashes blank. Save each comparison after the readings settle.

| Reference in kΩ | N1–N2 | N2–N3 | N3–N4 | N4–N1 | N1–N3 | N2–N4 |
|---|---:|---:|---:|---:|---:|---:|
| Custom loop | 2.2 | 3.3 | 4.7 | 6.2 | — | — |
| Intermediate | 4.7 | 3.3 | 4.7 | 6.2 | 2.2 | — |
| Three differences | 4.7 | 3.3 | 4.7 | — | 2.2 | — |

## Interpreting the comparison

The browser estimates branch conductances using a least-squares fit of Kirchhoff’s current law. Live scans must agree within four counts per ADC cell for three frames. The dashboard takes the median in each cell, then fits the resulting matrix. A saved comparison contains this matrix. The individual frames are unavailable.

A detected target branch matches when the absolute difference divided by the target is at or below the selected tolerance. The software uses full precision before rounding for display. The tolerance is a user-selected acceptance rule. It does not establish instrument accuracy. A missing branch could indicate a loose lead. An unexpected branch might reflect several physical paths. An uncertain fit pauses the verdict.

## Automated replay

Run [replay_test.py](replay_test.py) from the repository root with Python 3. These dependencies are only for browser tests.

```sh
python -m pip install playwright
python -m playwright install chromium
python experiments/v0.6/replay_test.py
```

The test enters each screenshot matrix through the paste control and compares all 48 displayed pair labels. It then sends each exported matrix three times through a simulated serial port. It checks that two frames are insufficient and compares the new report against the original estimates, states and suggestions. The test also checks the one-click three-fault example, a 10% to 5% tolerance change and rejection of a synthetic all-zero scan.

Replaying stored readings checks software behaviour. These are repeated observations from a small set of layouts. They provide no independent estimate of hardware accuracy or reliability on unseen networks.
