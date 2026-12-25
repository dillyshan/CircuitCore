# Measurement Lab · closed-loop study

How consistently does the scanner reconstruct the same circuit? Four 20-scan runs used the [six-node fixture](../../hardware/six-node.md), [ScannerV08](../../firmware/ScannerV08/ScannerV08.ino) and the [closed-loop wiring](../v0.8/README.md#reproduce-the-cases). The six expected branches were 2.2, 3.3, 4.7, 3.3, 2.2 and 4.7 kΩ walking from N1 to N6 and back to N1. The remaining nine pairs were open. Both fits matched this reference within 10% on all 80 scans.

![Final live study and matched-window comparison](screenshots/filter.webp)

## Empty-board adjustment

Each entry below averages absolute percentage deviations over 20 scans and six expected branches. Branch deviation is 100 × |estimate − nominal| / nominal. SD is the sample standard deviation of the standard estimates across 20 scans on the branch that closes the loop.

| Run | Data | Standard | Adjusted | N6–N1 SD |
|---|---|---:|---:|---:|
| [Original loop](screenshots/original.webp) | [JSON](exports/1-original.json) | 0.592% | 0.543% | 35.6 Ω |
| [Rebuilt loop](screenshots/rebuilt.webp) | [JSON](exports/2-rebuilt.json) | 0.681% | 0.700% | 69.8 Ω |
| [Repeat without rewiring](screenshots/untouched.webp) | [JSON](exports/3-untouched.json) | 0.700% | 0.614% | 59.3 Ω |
| [Filter trial](screenshots/filter.webp) | [JSON](exports/4-filter.json) | 0.790% | 0.687% | 58.5 Ω |
| All runs | 480 branch estimates per method | 0.691% | 0.636% | |

The [fresh ten-frame median](screenshots/empty.webp) was 508, 510, 518, 508, 509, 509 counts, identical to the earlier profile. Runs 2 and 3 used the live profile. Runs 1 and 4 used the recorded profile. Empty frames are separate from the 80 loaded scans.

For a channel with empty reading B the adjusted model replaces the active drive term 1024 with 2B while retaining nominal total conductance. This estimates divider imbalance and cannot recover the absolute resistance scale. Adjustment lowered mean deviation in three runs and increased it in the rebuilt run. No independent resistance standard was used. The data cannot isolate the effects of reassembly, contact quality or resistor tolerance.

## Filtering before fitting

For each run use the same 16 ending scans, 5 through 20. Compare the latest ADC matrix, the elementwise median of the last three matrices, and the elementwise mean of the last five. Fit each with the standard model. Values differ from the first table because the first four endings are excluded. All 64 overlapping windows passed the stability checks. The windows share samples and are not independent trials.

| Mean absolute deviation | Single | Median of 3 | Mean of 5 |
|---|---:|---:|---:|
| Original | 0.572% | 0.557% | 0.436% |
| Rebuilt | 0.674% | 0.646% | 0.471% |
| Untouched | 0.670% | 0.635% | 0.536% |
| Filter trial | 0.759% | 0.665% | 0.600% |
| All windows | 0.669% | 0.626% | 0.511% |

The first three filter comparisons were calculated retrospectively. Run 4 includes the dashboard's filter output. The five-scan mean lowered sample SD for each of the 24 branch/run comparisons against the single scan. On N6–N1 in run 4, SD fell from 61.3 Ω to 26.5 Ω. Smoothing can delay updates during wiring changes. The live diagram retains the three-scan median and the lab reports all three methods.

## Reproduce

Open [v0.9.1](../../software/CircuitCore-v0.9.1.html) with ScannerV08 running, select Closed loop and wait for a stable connection. Choose **Run 20 scans**, leave the circuit untouched and choose **Export study**. The [original dashboard](../../software/CircuitCore-v0.9.html) produced the first three exports. Profile capture requires an empty test board. Always disconnect and unplug USB before rewiring.

Run the following from this directory with Python 3. The [independent check](replay_test.py) solves the current equations directly with NumPy, checks the reconstructed branches against all four exports and verifies the saved filter summary for run 4. Use the optional last command to regenerate [the 120-row summary](results.csv).

```sh
python -m pip install numpy
python replay_test.py
python replay_test.py --csv
```
