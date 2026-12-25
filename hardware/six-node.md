# Six-channel scanner wiring

Use the MB-104 with the binding posts at the top. Its two terminal fields repeat the same coordinates. On this build the **right field** carries the original four channels and the **left field** carries N5 and N6. The separate white board holds the circuit under test. A–E share one strip per row and F–J share another across the trench.

Disconnect USB before wiring or moving any component. Use only the USB-powered Uno and unpowered resistors. Keep the binding posts, power rails, external supplies and test instruments disconnected. No 5 V jumper goes to either board. Keep A4 and A5 free of I²C devices.

| Node | Field | Uno drive → field | Drive resistor | Pull-down | 1 kΩ sense | Field → Uno | Field → white |
|---|---|---|---|---|---|---|---|
| N1 | Right | D2 → C5 | A5–A10 | B10–B15 | E10–H10 | J10 → A0 | D10 → A10 |
| N2 | Right | D3 → C25 | A25–A20 | B20–C15 | E20–H20 | J20 → A1 | D20 → A15 |
| N3 | Right | D4 → C30 | A30–A35 | B35–B40 | E35–H35 | J35 → A2 | D35 → A20 |
| N4 | Right | D5 → C50 | D50–C45 | B45–C40 | E45–H45 | J45 → A3 | D45 → A25 |
| N5 | Left | D6 → C25 | A25–A30 | B30–B35 | E30–H30 | J30 → A4 | D30 → A30 |
| N6 | Left | D7 → C45 | A45–A40 | B40–C35 | E40–H40 | J40 → A5 | D40 → A35 |

Use 10 kΩ for each drive and pull-down on N1–N4 and 5.1 kΩ for each on N5–N6. Total parts are eight 10 kΩ, four 5.1 kΩ and six 1 kΩ resistors.

**Ground connections** — Uno GND to right E15, right D15 to right D40, and another Uno GND to left D35. Left D40 is the N6 signal. Check the field before inserting either ground jumper.

This table gives the planned hole positions. If the original four channels are already working, keep them intact. An empty scan checks divider behavior but cannot confirm continuity all the way to each white-board row. Check the [loaded tests](../experiments/v0.8/README.md) as well.
