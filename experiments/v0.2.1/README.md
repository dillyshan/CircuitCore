# Bench record · 17 December 2026 · Toronto

[ADC scans](scans.csv) · [Branch estimates](branches.csv) · [Wiring](../../hardware/four-node.md)

Each case uses one complete visible frame, the first where several appear. The first four frames came from Serial Monitor and were processed retrospectively. The remaining ten came from live dashboard captures. Replaying the recorded counts with the v0.2.1 fitting function reproduced the displayed branch values to the nearest ohm. Replay checks software consistency, not independent measurement accuracy.

## What changed during testing

1. [Initial bring-up](initial.webp) showed an elevated N3 reading and zero on N4. After correcting wiring, [N4 remained at zero](n4.webp). Swapping [sense pins](sense.webp) and [drive pins](drive.webp) showed that both Arduino pins could operate on the other channel.
2. [Row 45](row45.webp) read zero while [row 50](row50.webp) reached 1022 counts during D5 excitation. Moving R10 to C45–D50 restored the baseline. The specific contact fault was not independently confirmed.
3. The [early dashboard](render-bug.webp) placed resistor symbols at the top of the canvas. Drawing directly in diagram coordinates fixed the [live triangle](triangle.webp).
4. The [first chain](chain-first.webp) and [repeat](chain-repeat.webp) produced warnings. The 3.3 kΩ estimate reached 3.684 kΩ. After separating the pairs, swapping and reseating the parts, the rebuilt chain showed no warning. Contact variation is plausible. No cause was proven.
5. In the [star](star.webp), N3–N4 measured 4.716 kΩ. Adding another nominal 4.7 kΩ gave [2.379 kΩ](parallel.webp), 1.23% above the nominal parallel equivalent. Assuming only one parallel addition, 1/(1/2.379 − 1/4.716) gives approximately 4.80 kΩ. This is a manual inference from two frames. The dashboard does not yet track individual additions.

## Reproduce the calculation

For each drive and node j, let x be its ADC count and g = 10000/R for each possible resistor edge. Sum g × (x − neighbour count) over incident edges. The target sum is 1024 − 2x for the driven node and −x otherwise. Fit all 16 equations together. Weak terms are suppressed by the dashboard. CSV deviations use the rounded resistance estimate and the nominal equivalent as denominator.

## Captures in test order

1. [baseline](baseline.webp)
2. [single](single.webp)
3. [chain-serial](chain-serial.webp)
4. [triangle-serial](triangle-serial.webp)
5. [triangle](triangle.webp)
6. [removal](removal.webp)
7. [chain-first](chain-first.webp)
8. [chain-repeat](chain-repeat.webp)
9. [pairs](pairs.webp)
10. [swap](swap.webp)
11. [reseat](reseat.webp)
12. [chain-final](chain-final.webp)
13. [star](star.webp)
14. [parallel](parallel.webp)
