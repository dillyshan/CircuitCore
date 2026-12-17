# CircuitCore · Experiment 01 · Two monitored strips

Use an Arduino Uno R3, four 10 kΩ resistors, two 1 kΩ resistors, eight jumper wires and a loose 4.7 kΩ test resistor. The jumper test uses one extra wire.

**Disconnect USB before wiring or changing parts.** Leave the breadboard power module, 5 V pin, batteries, external sources and binding posts disconnected. Use only the listed passive parts. The series resistors limit current but do not protect against external voltages.

## Electrical schematic

Each labelled line is a wire or the resistor printed on it. Both ground connections share the Uno ground.

```mermaid
flowchart TB
  D2["Uno D2"] ---|10 kΩ| N1(("N1"))
  D3["Uno D3"] ---|10 kΩ| N2(("N2"))
  N1 ---|1 kΩ| A0["Uno A0"]
  N2 ---|1 kΩ| A1["Uno A1"]
  N1 ---|10 kΩ| G["Uno GND"]
  N2 ---|10 kΩ| G
  N1 -.-|optional test part| N2
```

## Instrument board · MB-104

Use only the left terminal field with the posts at the top. Within that field call the five holes on one side of its centre trench A–E, starting at the outer edge. Call the other five F–J, starting at the trench. Count rows from the top starting at 1 if markings differ. Ignore all coloured rails. A10–E10 share a strip. F10–J10 form a separate strip.

| Part | End 1 | End 2 |
|---|---|---|
| Drive 1, 10 kΩ | A5 | A10 |
| Pull-down 1, 10 kΩ | B10 | B15 |
| Sense 1, 1 kΩ | E10 | H10 |
| Drive 2, 10 kΩ | A25 | A20 |
| Pull-down 2, 10 kΩ | B20 | C15 |
| Sense 2, 1 kΩ | E20 | H20 |
| Wire | Uno GND | E15 |
| Wire | Uno D2 | C5 |
| Wire | Uno D3 | C25 |
| Wire | Uno A0 | J10 |
| Wire | Uno A1 | J20 |

The 1 kΩ resistors cross the centre trench. Row 15 is the shared ground. No positive supply wire is needed.

## Test board · 830 points

Use one five-hole side A–E. Locate rows 10 and 15 on that side.

| Instrument end | Kit board end | Signal |
|---|---|---|
| MB-104 D10 (hole D in row 10) | A10 | N1 |
| MB-104 D20 (hole D in row 20) | A15 | N2 |

D10 and D20 here are breadboard coordinates. Only D2 and D3 are Uno digital drive pins. Leave the test board’s E10 and E15 empty for the first run.

## Test sequence

1. With the Uno disconnected from the breadboards, upload firmware/Scanner/Scanner.ino to the Uno. Unplug USB, then make the wiring above. This avoids running an old sketch through the scanner.
2. Connect USB and open Serial Monitor at 115200 baud. Each line gives N1 and N2 with D2 driving, then N1 and N2 with D3 driving, then an interpretation.
3. Record three settled lines per case. Disconnect USB between cases. The last two cases use the same two holes, one part at a time.

| Kit board E10 to E15 | D2 drives, N1 / N2 | D3 drives, N1 / N2 |
|---|---|---|
| Empty | 512 / 0 | 0 / 512 |
| Jumper | 341 / 341 | 341 / 341 |
| 4.7 kΩ | 382 / 260 | 260 / 382 |
| 10 kΩ | 410 / 205 | 205 / 410 |

These are rounded ideal predictions. Start with the empty test. Look for a driven count near 512 (roughly 480–545) and the other below 10, swapping when direction reverses. If this fails, unplug USB and verify E15 ground, the resistor values and the two trench crossings. If the jumper still reads open, check both inter-board leads and which side of the test board trench you used. A repeated zero on one channel suggests checking that sense lead. Stop if anything heats up.

The 10 kΩ drive resistor limits nominal short current to 5 V / 10 kΩ = 0.5 mA. The sense resistor limits current in the ADC lead. The known pull-downs prevent floating node readings. Classifier thresholds are preliminary. A disconnected lead may look exactly like an open circuit.
