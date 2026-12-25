# CircuitCore in one minute

Open [the dashboard](software/CircuitCore-v1.0.html) locally. Leave USB disconnected. Use the **Bench** controls for recorded scans.

**0–10 seconds · The problem**

“In circuits labs, I could follow a schematic and still put one lead in the wrong row. I built CircuitCore to help find those mistakes on a breadboard.”

**10–30 seconds · Misplaced lead**

Click **Misplaced lead** and point to the highlighted branches.

“The reference expects 2.2 kΩ between rows 30 and 35. The scanner found about 2.22 kΩ between 25 and 35. Row 35 is common to both, so I’d check the other lead first.”

**30–40 seconds · Chain and closed loop**

Click **Chain**, then **Closed loop**.

“These are recorded Arduino readings. The Uno takes 36 voltage readings per scan. The browser estimates all 15 possible resistor connections and compares them with my reference.”

**40–60 seconds · Results and shield**

Expand **Explore the shield & bench results** and choose **Angle**.

“The breadboard matched this loop on all 80 scans at 10% tolerance. I also designed a two-layer Uno shield to replace the sensing breadboard. It passed KiCad checks. Physical fit and testing would come after fabrication.”

If asked about accuracy, distinguish agreement with nominal resistor values from calibration against a meter. If asked about limitations, explain that parallel resistors can look like one equivalent resistor.
