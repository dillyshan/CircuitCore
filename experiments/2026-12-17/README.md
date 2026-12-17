# CircuitCore · Two-node bench test · 17 December 2026

**Result** — With the revised threshold the jumper produced 11/11 POSSIBLE JUMPER readings. The nominal 100 Ω resistor produced 12/15 estimates of 119 Ω and 3/15 UNCERTAIN. None of those 15 samples triggered the jumper label. Samples are successive scans of one insertion per capture. Repeatability across insertions remains untested.

## Setup

Uno R3, 115200 baud, two 10 kΩ drive resistors, two 10 kΩ pull-downs and two 1 kΩ sense resistors. One test part across E10 and E15 of the white board. No external supply or independent reference meter. See [wiring](../../hardware/first-test.md).

## Firmware v0.1.1

Changed the low-resistance rule from both absolute ADC differences below 10 counts to both below 2. Changed LOW RESISTANCE to POSSIBLE JUMPER. The existing consistency check remains active.

| Sample | Forward drop | Reverse drop | Result |
|---|---:|---:|---|
| Jumper | 0 | 0 | POSSIBLE JUMPER |
| 100 Ω | 4 | 4 | 119 Ω |
| 100 Ω | 3 | 4 | UNCERTAIN |

A one-count change near 336 counts shifts the estimate by about 30 Ω. In the last row the two estimates are about 89 and 119 Ω, exceeding the firmware disagreement limit. The displayed 119 Ω differs from nominal by 19%. Do not use this range for precision measurements.

## Evidence

[Scan log](scans.csv) includes the two revised runs. [Summary](summary.csv) includes the earlier baseline runs. Raw captures are in this folder. Means use displayed estimates only. Nominal values come from colour bands, so deviations include component tolerances. The initial suspected 100 Ω run gave 456–518 Ω. Its cause remains unresolved and it is kept separate from the retest.

## Next experiment

Alternate the jumper and the same 100 Ω part over five separate insertions each. Record ten settled scans per insertion and count uncertain readings separately. Check the open circuit between trials.
