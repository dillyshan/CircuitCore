# CircuitCore

CircuitCore uses an Arduino Uno R3 to turn breadboard measurements into a live schematic. A local browser dashboard can identify a single resistor or capacitor, show an open connection, or reconstruct a resistor network across four monitored rows.

In this **v0.4** bench test, replacing a 6.2 kΩ resistor with a 10 nF capacitor changed the symbol on screen. Circuit Memory kept both readings across the USB disconnect.

![CircuitCore showing a 10.70 nF capacitor between E10 and E15 and the previous 6.22 kΩ resistor in Circuit Memory](experiments/v0.4/swap.webp)

## Try it without hardware

Download the repository and open [CircuitCore-v0.4.html](software/CircuitCore-v0.4.html) locally in desktop Chrome. Under **One part**, select **6.19 kΩ**, **10.46 nF**, then **Empty**. Under **Network**, select **Triangle** and **Two resistors** to see how the connections change. These examples replay recorded measurements.

## Run it on an Uno

Choose one sketch to upload. The dashboard recognizes both serial formats automatically. Switching modes requires uploading the other sketch.

| Goal | Arduino sketch | Test board |
|---|---|---|
| Identify one component | [AutoIdentify.ino](firmware/AutoIdentify/AutoIdentify.ino) | One resistor, one uncharged nonpolar ceramic capacitor, or an open connection across E10 and E15 |
| Map a resistor network | [Scanner.ino](firmware/Scanner/Scanner.ino) | Resistors only, across rows 10, 15, 20 and 25 |

1. With USB unplugged, build the [four-channel fixture](hardware/four-node.md). Each node uses a 10 kΩ drive resistor, a 10 kΩ pull-down and a 1 kΩ sense resistor. Use USB power for the Uno only. Keep the test board disconnected from external power and instruments.
2. Place the test part on the small white board. For a first AutoIdentify test, use a 6.2 kΩ resistor across E10 and E15. Leave the other test rows empty.
3. Plug in the Uno, upload the selected sketch and close Serial Monitor. Open the local dashboard, click **Connect Arduino** and select the Uno port. Look for **LIVE** and an advancing timestamp. The connection runs at 115200 baud.
4. Wait for three consistent readings. Before changing parts, click **Disconnect** and unplug USB. Reconnect in the same tab to compare single-component readings. Four-node mode starts a new baseline on reconnect.
5. Click **Export log** to save the session as JSON before refreshing or resetting memory.

## What the measurements show

### One component

The Uno changes the drive voltage and samples the response. A resistor produces a steady signal. For a capacitor, the sketch estimates capacitance from the time taken for the signal to decay between two readings. A weak or absent response can also result from poor contact.

| Bench action | Recorded result |
|---|---|
| [Start with a 6.2 kΩ resistor](experiments/v0.4/baseline.webp) | 6.22 kΩ |
| [Replace it with a 10 nF capacitor](experiments/v0.4/swap.webp) | 10.70 nF |
| [Remove the capacitor](experiments/v0.4/removal.webp) | Empty |
| [Insert a 1 µF capacitor](experiments/v0.4/insertion.webp) | 791.55 nF logged, 804.89 nF seven seconds later |

Circuit Memory saves the median of three consistent readings. The live display continues to update. The final capacitor was marked 105M (1 µF ±20%). Its logged estimate fell below the 800 nF lower limit, while the later reading was just inside it.

Across six known setups, all **59 repeated serial readings** showed the expected component type or empty state. A separate [uncertain reading](experiments/v0.4/uncertain.webp) involved an unverified resistor and was excluded. These checks establish repeatability for the tested cases. Absolute measurement accuracy remains unverified without an independent meter.

[Bench notes and calculations](experiments/v0.4/README.md) · [Serial readings](experiments/v0.4/serial.csv) · [Live event log](experiments/v0.4/CircuitCore-history.json)

### Four-node resistor networks

The scanner drives one node at a time and measures all four voltages. The dashboard fits Kirchhoff’s current law to 16 ADC readings to estimate the six possible branch conductances. In the triangle below, N1 is isolated and the three resistors connect N2, N3 and N4.

![Earlier four-node test showing the measured resistor triangle](experiments/v0.2.1/triangle.webp)

Two nominal 4.7 kΩ resistors connected in parallel appeared as [one 2.379 kΩ branch](experiments/v0.2.1/parallel.webp). Circuit Memory uses changes in conductance to estimate what may have been added or removed. Different physical layouts can produce the same electrical response.

The network display targets roughly 1–47 kΩ per equivalent branch. Contact changes and unmonitored junctions can distort the inferred connections. Mixed resistor-capacitor networks and powered circuits are outside the scope of these tests.

## Project records

- [v0.4 · Single-component identification](experiments/v0.4/README.md)
- [v0.3 · Tracking resistor changes](experiments/v0.3/README.md)
- [v0.2.1 · Network scans and bench results](experiments/v0.2.1/README.md)
- [Design decisions](decisions.md) · [Change history](CHANGELOG.md)

## Related work

[CircuitSense](https://www.dgp.toronto.edu/~bryanw/pdf/circuitsense.pdf) explored component recognition, [Schematic-o-matic](https://github.com/nickbild/schematic-o-matic) maps connections to KiCad, and [Toastboard](https://toastboard.com/) explored instrumented breadboard debugging.
