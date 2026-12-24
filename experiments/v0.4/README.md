# CircuitCore v0.4 · Automatic component identification

An Arduino Uno R3 tests a single component across two breadboard rows. The browser draws the detected symbol, displays the latest estimate and logs changes after three consistent readings.

![Live dashboard showing a capacitor and the three preceding changes](insertion.webp)

## Reproduce the test

1. Use the existing protected CircuitCore fixture. N1 and N2 each need a 10 kΩ drive resistor, a 10 kΩ pull-down and the existing sense connection. Use USB power only. Keep the small board isolated from other equipment.
2. Upload [AutoIdentify.ino](../../firmware/AutoIdentify/AutoIdentify.ino) to the Uno. Close Serial Monitor.
3. Disconnect USB. Place one loose resistor or uncharged nonpolar ceramic capacitor across E10 and E15 on the small board. Leave the other test rows empty.
4. Reconnect USB. Open [CircuitCore-v0.4.html](../../software/CircuitCore-v0.4.html) locally in desktop Chrome, choose **Connect Arduino** and select the Uno. The sketch uses 115200 baud. Offline examples work without the board.
5. Wait for three consistent readings. For each change, click **Disconnect**, unplug USB, swap the part and reconnect in the same browser tab. Export the log before resetting memory or reloading.

The dashboard also reads four-node resistor tables from the earlier Scanner sketch. Upload that sketch separately for resistor networks. AutoIdentify only probes N1 and N2. Mixed resistor-capacitor networks are outside this test.

## Live sequence · December 23–24, 2026

| Local time | Action | Memory entry | Live display |
|---|---|---|---|
| 23:55:46 | [Start with 6.2 kΩ](baseline.webp) | 6.22 kΩ | 6.22 kΩ |
| 23:58:08 | [Replace with 103](swap.webp) | 10.70 nF | 10.70 nF |
| 23:59:12 | [Remove capacitor](removal.webp) | Empty | No response |
| 00:00:35 | [Insert 105M](insertion.webp) | 791.55 nF | 804.89 nF |

[Original live export](CircuitCore-history.json) contains four events with UTC timestamps and ADC readings ordered A, B, V1, V2. All four event times and logged values match the dashboard history in Toronto local time. The baseline and insertion screenshots show slightly different ADC samples because the live display continued updating after each event.

[Dashboard observations](dashboard.csv) were transcribed from the screenshots. The ADC columns belong to the live display. Memory stores the median of the three readings that confirmed a change. The live display continues updating. At 00:00:42 the value had risen by 13.34 nF, about 1.7%. The 105M nominal range is 800–1200 nF. The logged value fell below that interval and the later reading fell just inside it.

## Serial bench checks

| Input | Displayed mean | Expected labels seen |
|---|---:|---:|
| [1 kΩ](r1000.png) | 1.020 kΩ | 5/5 |
| [4.7 kΩ](r4700.png) | 4.665 kΩ | 12/12 |
| [6.2 kΩ](r6200.png) | 6.176 kΩ | 7/7 |
| [103 · 10 nF](c103.png) | 10.62 nF | 11/11 |
| [105M · 1000 nF](c105.png) | 800.83 nF | 14/14 |
| [Empty](open.webp) | — | 10/10 |

[Serial readings](serial.csv) cover 59 displayed samples across six setups. These are repeated observations of known inputs. They do not establish classification accuracy on unseen parts. A separate [uncertain result](uncertain.webp) had an unverified resistor value and is excluded. No independent capacitance or resistance reference was used.

## Measurement method and limits

A steady response gives an estimated resistance of 5 kΩ × (A − B) / B. For a decaying response the sketch estimates capacitance from elapsed time divided by 10 kΩ × ln(V1 / V2). The estimates depend on the fixture resistors, contacts, sampling interval and ADC resolution.

The resistance estimate is gated at 0.8–50 kΩ with additional signal checks. This is a software limit. Only the values above were demonstrated in these serial checks. A poor contact or an undetectable part can appear empty. Uncertain readings pause comparison. The dashboard compares settled states across reconnects and cannot observe what happened while unplugged.
