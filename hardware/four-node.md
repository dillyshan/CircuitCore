# Four-node scanner · V0.2 hardware

Disconnect USB before wiring. Keep batteries, power modules, function generators, external supplies and binding posts disconnected. Only the Uno receives USB power. No 5 V wire goes to either board. Use only unpowered resistor networks with no stored energy.

Use the left terminal field on the MB-104, posts at the top. A–E and F–J are separate groups on either side of the trench. Coordinates in the middle columns refer to this field. Each drive passes through 10 kΩ to the node. A second 10 kΩ connects the node to ground. The ADC senses the node through 1 kΩ.

| Node | Uno drive to MB | Drive resistor | Pull-down | Sense resistor | MB to Uno ADC | MB to white board |
|---|---|---|---|---|---|---|
| N1 | D2 → C5 | R1 A5–A10 | R2 B10–B15 | R3 E10–H10 | J10 → A0 | D10 → A10 |
| N2 | D3 → C25 | R4 A25–A20 | R5 B20–C15 | R6 E20–H20 | J20 → A1 | D20 → A15 |
| N3 | D4 → C30 | R7 A30–A35 | R8 B35–B40 | R9 E35–H35 | J35 → A2 | D35 → A20 |
| N4 | D5 → C50 | R10 D50–C45 | R11 B45–C40 | R12 E45–H45 | J45 → A3 | D45 → A25 |

**Ground** — Uno GND → MB E15. Bridge MB D15 → MB D40. D45 is the N4 signal. Do not ground it.

**Parts** — Uno R3, USB cable, MB-104, 830-point board, eight 10 kΩ resistors, four 1 kΩ resistors, fourteen permanent jumper connections and test resistors.

## First scan

Leave the white board empty except for the four leads. At 115200 baud each row D2–D5 should have one count near 512 in its corresponding column and the others near zero. [Recorded baseline](../experiments/v0.2.1/baseline.webp).

## Test placements on the white board

| Layout | 2.2 kΩ | 3.3 kΩ | 4.7 kΩ | Extra 4.7 kΩ |
|---|---|---|---|---|
| Triangle | D15–D25 | E15–D20 | E20–E25 | — |
| Two-resistor chain | — | E15–D20 | E20–E25 | — |
| Independent pairs | E10–D15 | — | E20–E25 | — |
| Four-node chain | E10–D15 | E15–D20 | E20–E25 | — |
| Star | E10–C20 | E15–D20 | E20–E25 | — |
| Parallel test | E10–C20 | E15–D20 | E20–E25 | B20–D25 |
