# CircuitCore · Design record · 2026-12-17

| Decision | Reason | Revisit when |
|---|---|---|
| Use two nodes first | Check both measurement directions with few parts | Three basic cases repeat reliably |
| Keep MB-104 and kit board separate | Preserve a free construction area | Designing the measurement PCB |
| Use row 15 as ground | Avoid uncertain rail continuity | More channels require more grounds |
| Compare raw counts and nominal parts | No digital multimeter available | A reference instrument is available |
| Defer powered circuits | No external voltage protection | A separate protected front end is validated |

Four-channel bench results are recorded in [the experiment log](experiments/v0.2.1/README.md). Independent calibration remains pending.

## Four-channel revision

- Extend ground from D15 to D40. Use C45–D50 for R10 after the original placement failed the baseline.
- Keep raw scanning on the Uno and estimate equivalent branches locally in the browser.
- Preserve warning captures alongside successful retests. Evaluate repeated insertions before applying calibration.
