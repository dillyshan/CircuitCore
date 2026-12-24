# v0.5 · Measuring diode polarity

**24 December 2026 · Toronto · Uno R3 · E10 and E15**

The red LED's forward voltage stayed near 1.73 V after a reversal. The measurement that changed was which drive produced a signal at the opposite node.

| Event | D2 active, E10 / E15 | D3 active, E10 / E15 | Inferred anode |
|---|---:|---:|---|
| [First insertion](dashboard/forward.webp) | 430 / 77 | 0 / 510 | E10 |
| [Opposite orientation](dashboard/reverse.webp) | 508 / 0 | 77 / 431 | E15 |
| [Direct reversal](dashboard/reversal.webp) | 430 / 76 | 0 / 510 | E10 |

Each pair contains raw ADC counts. For the direct reversal, D2 produced 76 counts at E15 while D3 produced zero at E10. With both LOW offsets at zero, the estimated forward drop was (430 − 76) × 5 / 1023 ≈ **1.73 V**. The calculation assumes a 5 V ADC reference.

![Direct reversal recorded at 00:55:23](dashboard/reversal.webp)

## Repeat the polarity test

1. Use the [protected four-channel fixture](../../hardware/four-node.md) with USB power only. Leave the small board's test rows empty. Upload [IdentifyV05.ino](../../firmware/IdentifyV05/IdentifyV05.ino) to the Uno and close Serial Monitor.
2. Open the local [v0.5 dashboard](../../software/CircuitCore-v0.5.html) in desktop Chrome. Connect the Uno and wait for three consistent empty readings.
3. Click **Disconnect** and unplug USB. Insert a loose red LED with its anode in E10 and cathode in E15. Reconnect USB and connect again in the same tab. Wait for the baseline to update.
4. Disconnect and unplug USB again. Reverse the LED completely before reconnecting. Check the cathode bar, labels and newest event. Export the log before closing the tab.

If the scanner records a stable empty state between orientations, it logs removal and insertion separately. When opposite polarities are consecutive stable states, it logs a reversal. Measurements cannot reveal what happened while USB was unplugged.

## Session record

[Original JSON](CircuitCore-history.json) · [Event table with UTC, Toronto time and ADC counts](events.csv)

| Toronto time | Recorded state or transition |
|---|---|
| 00:51:46 | Empty baseline |
| 00:52:13 | Anode E10, cathode E15, 1.73 V |
| 00:53:25 | Empty |
| 00:53:30 | Anode E15, cathode E10, 1.73 V |
| 00:55:23 | Polarity reversed to anode E10, 1.73 V |
| 00:56:15 | Empty |
| 00:56:22 | [Resistor](dashboard/resistor.webp), 4.70 kΩ |
| 00:56:51 | Empty |
| 00:57:19 | [Capacitor](dashboard/capacitor.webp), 10.71 nF |

The JSON stores the measurement selected from three consistent scans. The screenshot shows the most recent scan. The resistor display read 4.67 kΩ and the capacitor display read 10.80 nF. Event timestamps mark confirmation, not the instant of a physical edit.

## Combined sketch checks

[Transcribed serial readings](serial-readings.csv) cover 46 rows from six selected captures after the connection checks. These are repeated readings of the same setups. Earlier uncertain runs are retained separately below.

| Input | Rows | Mean displayed estimate |
|---|---:|---:|
| [Red LED, anode E10](serial/led-forward.webp) | 9 | 1.73 V |
| [Red LED, anode E15](serial/led-reverse.webp) | 7 | 1.73 V |
| [4.7 kΩ resistor](serial/r4700.webp) | 5 | 4.662 kΩ |
| [103 capacitor, 10 nF](serial/c103.webp) | 9 | 10.80 nF |
| [105M capacitor, 1 µF](serial/c105.webp) | 11 | 795.31 nF |
| [Open connection](serial/empty.webp) | 5 | Empty |

The 105M mean fell 20.47% below nominal, just outside the marked ±20% range. The cause remains unresolved without an independent reference. The ADC sampling interval also limits small-capacitor measurements.

### What changed during development

The standalone [LEDTest.ino](../../firmware/LEDTest/LEDTest.ino) checks conduction after short pulses. It reported [red](serial/red.webp) at 1.74 V, [reversed red](serial/reversed.webp) at 1.73–1.74 V, [yellow](serial/yellow.webp) at 1.77–1.78 V and [green](serial/green.webp) at 2.13–2.15 V. These readings apply to these specimens and test conditions.

The [resistor](serial/resistor.png) and [large capacitor](serial/large-cap.png) both produced a two-way response. The [small capacitor](serial/small-cap.webp) resembled an open circuit. The combined sketch captures the early transient and waits 180 ms before each settled check to separate those cases. The dashboard expects IdentifyV05 for these measurements.

An [empty run](serial/open-uncertain.png) produced 7–8 counts against a five-count cutoff. A [retest](serial/open-retest.webp) returned 4–5 counts. The combined sketch also reported mixed responses with the [red LED](serial/mixed-led.webp) and [empty board](serial/mixed-open.webp). Later readings improved after connections were checked. The cause was not isolated.

### Replay the recorded events

The optional [browser test](replay_test.py) uses a simulated serial port and repeats each saved event snapshot three times. It checks the dashboard's parsing, stability gate, orientation and JSON export against the nine recorded events, ignoring new timestamps. It cannot validate the analog measurements or reconstruct the original continuous stream.

From the repository root with Python 3 and Playwright available, run the following commands.

```sh
python -m playwright install chromium
python experiments/v0.5/replay_test.py
```

The local dashboard itself requires no Python dependencies.
