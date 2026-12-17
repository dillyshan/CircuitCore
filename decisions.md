# CircuitCore · Design record · 2026-12-17

| Decision | Reason | Revisit when |
|---|---|---|
| Use two nodes first | Check both measurement directions with few parts | Three basic cases repeat reliably |
| Keep MB-104 and kit board separate | Preserve a free construction area | Designing the measurement PCB |
| Use row 15 as ground | Avoid uncertain rail continuity | More channels require more grounds |
| Compare raw counts and nominal parts | No digital multimeter available | A reference instrument is available |
| Defer powered circuits | No external voltage protection | A separate protected front end is validated |

Validation pending. Record anomalies, fixes and retests in the experiment log.
