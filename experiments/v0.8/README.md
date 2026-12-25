# Six-node bench record

The [empty scan](screenshots/baseline.webp) has diagonal readings 508, 510, 518, 508, 509 and 509. The other 30 counts are zero. This baseline comes from Serial Monitor. The five comparisons below are separate live JSON snapshots at 10% tolerance. File content is unchanged. Screenshots show the same setups at different moments, so the final digits can vary.

| Original suffix | Target and capture | Saved result | Export |
|---|---|---|---|
| 8 | [N5–N6](screenshots/new-pair.webp) | 4.663 kΩ for 4.7 kΩ | [JSON](exports/new-pair.json) |
| 9 | [N4–N5](screenshots/mixed-pair.webp) | 4.622 kΩ for 4.7 kΩ | [JSON](exports/mixed-pair.json) |
| 10 | [Six-node chain](screenshots/chain.webp) | Five matches, ten open | [JSON](exports/chain.json) |
| 11 | [Moved lead](screenshots/misplaced.webp) | Missing N5–N6, unexpected N4–N6 at 2.215 kΩ | [JSON](exports/misplaced.json) |
| 12 | [Closed loop](screenshots/loop.webp) | Six matches, nine open | [JSON](exports/loop.json) |

[All 75 pair records](branches.csv) include absolute percentage deviation where both resistance values exist. The loop mean is the arithmetic mean of 100 × |estimate − nominal| / nominal over six branches using full precision. No meter reference or repeatability study is implied.

## Reproduce the cases

Use the [six-node fixture](../../hardware/six-node.md). Disconnect and unplug USB before each change. Preserve the six permanent white-board leads. Coordinates below refer to the white board.

1. Place 4.7 kΩ between E30 and E35.
2. Move E35 to E25 to test a mixed pair.
3. Remove that resistor. Build the chain using 2.2 kΩ E10–E15, 3.3 kΩ D15–E20, 4.7 kΩ D20–E25, 3.3 kΩ D25–E30 and 2.2 kΩ D30–E35.
4. Keep the chain reference and move D30 to C25. The guide should identify shared row 35, detected row 25 and expected row 30.
5. Restore C25 to D30. Join rows 10 and 35 through another 4.7 kΩ resistor. One short-lead option uses C10–C14 for the resistor and D14–C24 plus D24–C35 for jumpers, keeping rows 14 and 24 otherwise unused. Choose **Closed loop**, equivalent to the saved Custom reference.

## Electrical model and replay

The sketch drives one output HIGH and holds five LOW. For sensed count x at node j with equal drive and pull-down Rj, the node current supplied to the network is proportional to (u − 2x) / Rj, with u equal to 1024 on the active drive and zero elsewhere. The dashboard fits currents from the measured voltage differences using least squares. Live comparisons use a three-frame median.

With Python 3, run the following from this directory.

```sh
python -m pip install playwright
python -m playwright install chromium
python replay_test.py
```

The [test](replay_test.py) checks the dashboard replays and injects each saved matrix three times through a simulated serial port with a split packet. It checks the stability gate, estimates, pair states and advice. Repeating saved matrices does not reproduce the original raw time series. The replay uses a named loop preset in place of the saved Custom label.
