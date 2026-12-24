"""Run from any directory with Python 3 and Playwright Chromium."""
import json
import math
import os
from pathlib import Path
from playwright.sync_api import sync_playwright

HERE = Path(__file__).resolve().parent
HTML = HERE.parents[1] / "software" / "CircuitCore-v0.6.html"


def load(path):
    return json.loads(path.read_text(encoding="utf-8"))


def reference(page, target):
    page.click("#edit")
    for i, x in enumerate(target):
        page.fill(f"#r{i}", "" if x is None else str(x))
    page.click("#targets button:first-child")


def export(page):
    with page.expect_download() as download:
        page.click("#report")
    return load(download.value.path())


def check_report(actual, saved):
    for field in ["version", "reference", "tolerancePercent", "adc", "suggestions"]:
        assert actual[field] == saved[field], field
    assert len(actual["results"]) == len(saved["results"]) == 6
    for got, wanted in zip(actual["results"], saved["results"]):
        for key in ["pair", "expectedKOhm", "state"]:
            assert got[key] == wanted[key], (key, got, wanted)
        x, y = got["measuredKOhm"], wanted["measuredKOhm"]
        assert x == y or (x and y and math.isclose(x, y, abs_tol=1e-8)), (x, y)


def test(browser):
    page = browser.new_page()
    page.set_default_timeout(5000)
    errors = []
    page.on("pageerror", lambda error: errors.append(str(error)))
    page.goto(HTML.as_uri())
    cases = load(HERE / "screenshot-scans.json")
    assert len(cases) == 8
    page.click('summary:has-text("Paste a scan")')
    for name, case in cases.items():
        reference(page, case["target"])
        text = "\n".join(f"D{i} " + " ".join(map(str, row))
                         for i, row in enumerate(case["adc"], 2))
        page.fill("#input", text)
        page.click("#parse")
        assert page.locator("#checktable td:last-child").all_text_contents() == case["states"], name
        assert page.locator("#report").is_enabled(), name
    print("PASS: eight screen captures, 48 pair classifications")

    # Feed the saved medians as repeated serial frames. No original raw
    # time series is available. Deliberately split packets within a row.
    page.evaluate("""() => Object.defineProperty(navigator, 'serial', {value: {
      requestPort: async () => ({
        open: async () => {}, close: async () => {},
        readable: new ReadableStream({start(controller) {
          window.inject = text => controller.enqueue(new TextEncoder().encode(text))
        }})
      })
    }}) && true""")
    files = sorted((HERE / "exports").glob("*.json"))
    assert len(files) == 4
    for path in files:
        saved = load(path)
        if saved["reference"] == "Custom":
            reference(page, [r["expectedKOhm"] for r in saved["results"]])
        else:
            page.select_option("#preset", "line")
        page.click("#usb")
        page.wait_for_function("document.querySelector('#usb').textContent === 'Disconnect'")
        frame = "".join(f"D{i} " + " ".join(map(str, row)) + "\r\n"
                        for i, row in enumerate(saved["adc"], 2))
        page.evaluate("x=>{inject(x.slice(0,7));inject(x.slice(7)+x)}", frame)
        page.wait_for_function("document.querySelector('#memory').textContent.includes('2/3')")
        assert page.locator("#report").is_disabled()
        page.evaluate("x=>inject(x)", frame)
        report = export(page)
        assert report["source"].startswith("LIVE")
        check_report(report, saved)
        print("PASS:", path.name)
        page.click("#usb")
        page.wait_for_function("document.querySelector('#usb').textContent === 'Connect Arduino'")

    page.click("#challenge")
    demo = export(page)
    assert demo["source"].startswith("REPLAY")
    saved = load(HERE / "exports/three-differences.json")
    check_report(demo, dict(saved, reference="Three-fault reference"))
    # The recovered 2.172 kOhm branch differs from 2.4 kOhm by about 9.5%.
    reference(page, [2.4, 3.3, 4.7, 6.2, None, None])
    assert "matches" in page.inner_text("#verdict")
    page.select_option("#tol", label="5%")
    assert "Wrong value" in page.inner_text("#checktable")
    page.fill("#input", "\n".join(f"D{i} 0 0 0 0" for i in range(2, 6)))
    page.click("#parse")
    assert page.locator("#report").is_disabled()
    assert "Uncertain" in page.inner_text("#verdict")
    assert not errors, errors
    print("PASS: demo, tolerance change and uncertain scan")


if __name__ == "__main__":
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch(executable_path=os.getenv("CHROMIUM_PATH"))
        try:
            test(browser)
        finally:
            browser.close()
