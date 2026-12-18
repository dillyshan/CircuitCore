# CircuitCore v0.3 · Tracking resistor changes

18 December 2026 · Uno R3 · Four monitored nodes · Local dashboard

When a second resistor shares both endpoints with an existing one, the schematic still shows one equivalent branch. Circuit Memory compares settled readings before and after an edit to estimate the change. This test asks how well that estimate matches the resistor inserted or removed.

![Live display of the two unequal parallel events](unequal-out.webp)

## Parallel tests on N3–N4

The white board started with a star centred on row 20. The original parts connected E10–C20 (2.2 kΩ), E15–D20 (3.3 kΩ) and E20–E25 (4.7 kΩ). Each extra resistor went between B20 and D25. The table uses the event snapshots. Live values can drift between frames.

| Added or removed | Before → after (kΩ) | Inferred (kΩ) | Absolute deviation | Evidence |
|---|---|---:|---:|---|
| Add 4.7 kΩ | 4.675 → 2.356 | 4.75 | 1.06% | [Earlier session](equal-in.webp) |
| Remove 4.7 kΩ | 2.356 → 4.714 | 4.71 | 0.21% | [Earlier session](equal-out.webp) |
| Add 2.2 kΩ | 4.756 → 1.521 | 2.24 | 1.82% | [Event 2](unequal-in.webp) |
| Remove 2.2 kΩ | 1.521 → 4.777 | 2.23 | 1.36% | [Event 3](unequal-out.webp) |

Mean absolute percentage deviation was 1.11% across these four selected events, using displayed estimates and nominal part values. This small sample does not establish instrument accuracy or a false-positive rate. No independent meter reading was available.

For one change in parallel, the inferred resistance is 1 / |1/R_after − 1/R_before|. A rise in conductance suggests addition. A fall suggests removal. A replacement or changing contact can produce a similar signal.

## Movement and troubleshooting

- Events 4–5 recorded N1–N3 disappearing and N1–N2 appearing 5.284 s later. Event 6 then reported an unexpected [38.878 kΩ N1–N3 branch](extra-path.webp). The image shows a subsequent live estimate of 37.635 kΩ.
- Event 9 marks a gap in accepted measurements. The dashboard learned a new baseline at event 10. A gap alone cannot identify the cause.
- Events 11–13 include several changes and an unconfirmed possible 9.03 kΩ addition during troubleshooting. Excluded from the four planned parallel tests. [Chain before](chain.webp) and [after resistor replacement](replacement.webp). The cause of the anomaly remains unresolved.
- Events 15–16 recorded N1–N2 disappearing at 2.246 kΩ and N1–N3 appearing at 2.221 kΩ, 13.732 s apart. The [final star](return.webp) matches the intended layout. The two events are consistent with moving one lead. The software cannot establish component identity.
- In a separate [below-range trial](range.webp), adding 1 kΩ in parallel with 4.7 kΩ produced an expected 0.825 kΩ equivalent. Comparison paused below the provisional 1 kΩ limit.

## Data and replay

[Original export](CircuitCore-history.json) · [Event table and fitted branches](events.csv) · [Nominal comparisons](parallel.csv) · [Wiring](../../hardware/four-node.md)

The export starts at 16:53:37 Toronto time. The earlier [baseline](baseline.webp), [equal pair](equal-live.webp) and below-range test survive in screenshots only. The log contains 16 live records, including two baselines and one scan gap. Each of the 15 saved ADC snapshots was refitted with the v0.3 dashboard solver. CSV branch values are kΩ. Blank cells indicate no displayed estimate. The original JSON uses UTC.

To inspect a snapshot, group its 16 ADC counts into four lines of four numbers. Prefix the lines with D2, D3, D4 and D5 respectively. Use the dashboard's paste tool while disconnected. This checks branch estimates only. The event export omits intermediate frames needed to reproduce the three-scan stability filter.

## Next check

Repeat five cycles with one known part, then leave the board untouched for 60 seconds. Record missed changes and unexpected events separately. Export before resetting or reconnecting.
