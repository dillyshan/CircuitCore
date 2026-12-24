# CircuitCore v0.7 · Diagnosing a misplaced lead

The Uno ran Scanner.ino with the existing four-node fixture. The dashboard compared six possible branches at 10% tolerance. The star reference connects rows 10, 15 and 25 to row 20 through 2.2, 3.3 and 4.7 kΩ respectively.

| Live capture | Observation | Guide |
|---|---|---|
| [1 · Misplaced 2.2 kΩ](screenshots/lead-2200.webp) | 2.172 kΩ on 10–15, missing on 10–20 | Shared 10, detected 15, expected 20 |
| [2 · Corrected](screenshots/corrected.webp) | After moving E15 to C20, all three branches matched | No lead suggestion |
| [3 · Misplaced 4.7 kΩ](screenshots/lead-4700.webp) | 4.609 kΩ on 15–25, missing on 20–25 | Shared 25, detected 15, expected 20 |
| [4 · Ambiguous](screenshots/ambiguous.webp) | Both 20–25 and 10–25 called for 4.7 kΩ | Several placements fit |
| [Extra reference](screenshots/extra-reference.webp) | 20–25 changed to 10 kΩ, 10–25 still called for 4.7 kΩ | Only row 10 fit |
| [5 · Value mismatch](screenshots/value-mismatch.webp) | Clearing 10–25 left 4.581 kΩ on 15–25 and a missing 10 kΩ on 20–25 | Two differences, no lead suggestion |

The last three comparisons changed only the reference from case 3. The extra reference is an intermediate observation outside the five planned tests. The guide checks whether two discrepancies share a node and whether the measured resistance fits the destination tolerance. Multiple candidates suppress specific row advice. Parallel paths, poor contacts and simultaneous changes can imitate a move. Inspect the part before acting. Disconnect and unplug USB before changing wiring.

## Browser regression test

From this directory with Python 3 and a working pip installation, run

```sh
python -m pip install playwright
python -m playwright install chromium
python replay_test.py
```

[scans.json](scans.json) contains manual transcriptions of the six screenshots. Each ADC matrix has drive rows D2–D5 and sense columns N1–N4. Targets in kΩ follow the dashboard order 12, 23, 34, 41, 13, 24 with zero for open. Estimates list only detected branches in that order. Guide arrays record shared, detected and expected rows.

The [test](replay_test.py) enters each matrix through the paste interface, saves a comparison and checks the branch labels, three-decimal estimates, guide visibility and exported diagnosis. It uses the [v0.7 dashboard](../../software/CircuitCore-v0.7.html). These checks establish reproducibility for the captured examples. They do not establish absolute measurement accuracy, test serial timing or estimate a general false-positive rate.
