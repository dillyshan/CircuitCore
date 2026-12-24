"""Check the v0.5 dashboard against recorded event snapshots using simulated USB."""
import csv
import json
import os
from pathlib import Path
from playwright.sync_api import sync_playwright

HERE = Path(__file__).resolve().parent
DASHBOARD = HERE.parents[1] / "software/CircuitCore-v0.5.html"


def serial_line(row, adc):
    pairs = [f"{a},{b}" for a, b in zip(adc[::2], adc[1::2])]
    prefix = "LOW={} D2={} D3={} V1,V2={} | ".format(*pairs)
    if row["state"] == "diode":
        return prefix + ("DIODE-LIKE | Anode {anode} | Cathode {cathode} | "
                         "Vf ~ {value} V").format(**row)
    if row["state"] == "empty":
        return prefix + "EMPTY | no measurable response"
    return prefix + row["state"].upper() + " | {value} {unit}".format(**row)


def run(browser):
    page = browser.new_page()
    errors = []
    page.on("pageerror", lambda error: errors.append(str(error)))
    page.goto(DASHBOARD.as_uri())
    page.evaluate("""() => {
        Object.defineProperty(navigator, 'serial', {value: {
            requestPort: async () => ({
                open: async () => {}, close: async () => {},
                readable: new ReadableStream({start(controller) {
                    window.sendLine = text => controller.enqueue(new TextEncoder().encode(text))
                }})
            })
        }})
    }""")
    expected = json.loads((HERE / "CircuitCore-history.json").read_text(encoding="utf8"))
    with (HERE / "events.csv").open(encoding="utf8", newline="") as source:
        rows = list(csv.DictReader(source))
    assert len(rows) == len(expected["events"]) == 9
    for index, (row, event) in enumerate(zip(rows, expected["events"]), 1):
        page.click("#usb")
        page.wait_for_function("document.querySelector('#usb').textContent === 'Disconnect'")
        line = serial_line(row, event["adc"]) + "\r\n"
        # Each event is a single saved snapshot. Repeat it to exercise the
        # three-reading stability gate, including a split USB packet.
        page.evaluate("s=>{sendLine(s.slice(0,7));sendLine(s.slice(7)+s)}", line)
        page.wait_for_function("document.querySelector('#memory').textContent.includes('2/3')")
        assert page.locator("#history div").count() == min(index-1, 6)
        page.evaluate("s=>sendLine(s)", line)
        page.wait_for_function("document.querySelector('#memory').textContent.includes('consistent')")
        assert event["message"] in page.locator("#history div").first.inner_text()
        if row["state"] == "diode":
            assert "Anode " + row["anode"] in page.locator("#diagram").get_attribute("aria-label")
        page.click("#usb")
        page.wait_for_function("document.querySelector('#usb').textContent === 'Connect Arduino'")
    with page.expect_download() as download:
        page.click("#save")
    result = json.loads(download.value.path().read_text(encoding="utf8"))
    for log in (result, expected):
        for event in log["events"]:
            event.pop("time")
    assert result == expected
    assert not errors, errors
    print("PASS: nine events reproduced, including reversal and exported ADC values.")


if __name__ == "__main__":
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch(executable_path=os.getenv("CHROMIUM_PATH"))
        try:
            run(browser)
        finally:
            browser.close()
