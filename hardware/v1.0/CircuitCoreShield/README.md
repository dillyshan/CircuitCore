# CircuitCore v1.0 · Rev B engineering prototype

Open **CircuitCoreShield.kicad_pro** in KiCad 10. The project contains the schematic and a routed two-layer PCB. Keep the proven breadboard fixture available for comparison. Both PNGs show the bare board. Rev B moves J5 numbers to the left of the socket, adds a pin 1 triangle, and labels nodes and headers underneath. Copper routing and placement match Rev A. External KiCad 3D model libraries are optional for viewing populated components. No fabrication order has been placed.

## First review

1. Print [Fit-check.pdf](Fit-check.pdf) at actual size, check the 50 mm scale bar and align the four rows on the disconnected Uno. Inspect component heights separately. The board uses the four headers for support, with no mounting holes. Check for clearance at both 2×3 headers, the reset switch, USB shell, barrel jack and processor. Check the reach of J5 jumper leads.
2. In [Schematic.pdf](Schematic.pdf) follow N1. D2 drives R1 into N1, R2 pulls N1 to ground, and R3 leads to A0. J5 pin 1 and TP1 both access N1 directly. Check the other five channels with the table below.
3. Review the footprint dimensions against the parts in hand. The BOM specifies proposed 1% parts. Actual breadboard resistor tolerances were not measured. Check header pin length, insertion depth, exposed solder tails and support before fabrication. Keep the board disconnected until the fit is confirmed. The [Gerbers and drill file](../CircuitCore-RevB-Gerbers.zip) are archived for design review. Physical fit and fabrication remain unverified.

## Assembly map

With the Uno USB connector on the left, fit J1–J4 underneath with long pins pointing down. Install J5 and the resistors on top. J5 runs from 1 at the square pad to 6 at the bottom. The exposed round pads correspond to each channel, with N1 at the left. All ground pins share front and back copper pours. Unused header positions are electrically isolated on the shield, including supply pins. Do not connect another I²C peripheral to A4/A5 during scans.

| J5 / pad | Drive | Drive R | Pull-down | Sense R | ADC | White board |
|---|---|---|---|---|---|---|
| 1 / TP1 | D2 | R1 10k | R2 10k | R3 1k | A0 | A10 |
| 2 / TP2 | D3 | R4 10k | R5 10k | R6 1k | A1 | A15 |
| 3 / TP3 | D4 | R7 10k | R8 10k | R9 1k | A2 | A20 |
| 4 / TP4 | D5 | R10 10k | R11 10k | R12 1k | A3 | A25 |
| 5 / TP5 | D6 | R13 5.1k | R14 5.1k | R15 1k | A4 | A30 |
| 6 / TP6 | D7 | R16 5.1k | R17 5.1k | R18 1k | A5 | A35 |

## Checks and bring-up plan

KiCad 10.0.8 reported zero ERC and DRC violations under the project settings, zero unrouted pads and zero schematic parity issues. See checks for scope and ignored rule classes. The top-view coordinates of all 32 Arduino header pads match the installed KiCad Arduino_Uno template. The 19 connected schematic nets and resistor values were also compared to the six-channel map. No physical clearance, manufactured board or electrical performance has been validated.

Before using a future assembled copy, check for solder bridges and verify each resistance path with a meter on the detached shield. Use only one scanner fixture at a time. Disconnect power before moving leads. USB-powered Uno only, with passive unpowered resistor networks on J5. Never apply external voltage to the nodes. No overvoltage protection or isolation is provided.

Start with ScannerV08.ino and J5 open. Expect six diagonal readings near 512 and other readings near zero. Re-capture an empty profile in the v0.9.1 dashboard for this board. Repeat the N5–N6 and N4–N5 tests with 4.7 kΩ, then the chain and loop studies. Keep the new data separate from the breadboard results.

References include the KiCad 10 Arduino_Uno mechanical template, standard KiCad symbol and footprint libraries, and the [Uno R3 pinout](https://docs.arduino.cc/resources/pinouts/A000066-full-pinout.pdf).
