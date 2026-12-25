"""Run the actual dashboard in Chromium with captured ADC matrices."""
import json
import math
import os
from pathlib import Path
from playwright.sync_api import sync_playwright

HERE = Path(__file__).resolve().parent
HTML = HERE.parents[1] / 'software' / 'CircuitCore-v1.0.html'
CASES = ['new-pair', 'mixed-pair', 'chain', 'misplaced', 'loop']

def verify(page, saved):
    with page.expect_download() as download:
        page.click('#report')
    actual = json.loads(download.value.path().read_text(encoding='utf8'))
    assert actual['version']=='1.0'
    for key in ('fixtureKOhm', 'adc', 'tolerancePercent', 'suggestions', 'wiringGuide'):
        assert actual[key] == saved[key], key
    assert len(actual['results']) == len(saved['results']) == 15
    assert page.locator('#checktable td:last-child').all_text_contents() == [r['state'] for r in saved['results']]
    for a, b in zip(actual['results'], saved['results']):
        for key in ('state', 'pair', 'expectedKOhm'):
            assert a[key] == b[key], (key, a, b)
        x, y = a['measuredKOhm'], b['measuredKOhm']
        assert x == y or (x and y and math.isclose(x, y, abs_tol=1e-8))
    return actual['source']

def run(browser):
    page = browser.new_page()
    errors = []
    page.on('pageerror', lambda e: errors.append(str(e)))
    page.set_default_timeout(5000)
    page.goto(HTML.as_uri())
    page.click('#tour summary')
    for name in ['Top','Bottom','Angle']:
        page.get_by_role('button',name=name,exact=True).click()
        page.wait_for_function("document.getElementById('board10').naturalWidth>0")
    trial = json.loads((HERE.parent/'v0.9/exports/4-filter.json').read_text(encoding='utf8'))
    data = page.evaluate("archive10.filterStudy")
    assert len(data['frames']) == 16
    for k, v in data['summary'].items():
        expected = trial['filterStudy']['summary'][k]
        assert math.isclose(v['deviationPct'],expected['deviationPct'])
        for a,b in zip(v['rows'],expected['rows']):
            assert a['pair']==b['pair'] and math.isclose(a['sdOhm'],b['sdOhm'])
    print('PASS gallery and recorded filter trial')
    page.click('#tour summary')
    page.click('#blank')
    assert 'Empty board matches' in page.inner_text('#verdict')
    page.evaluate("""() => Object.defineProperty(navigator,'serial',{value:{
      requestPort:async()=>({open:async()=>{},close:async()=>{},
      readable:new ReadableStream({start(c){
        window.feed=s=>c.enqueue(new TextEncoder().encode(s))
      }})})}})""")
    for i, name in enumerate(CASES, 8):
        saved = json.loads((HERE.parent/'v0.8'/'exports'/(name+'.json')).read_text(encoding='utf8'))
        page.click('#case'+str(i))
        assert verify(page, saved).startswith('REPLAY')
        page.click('#usb')
        page.wait_for_function("document.querySelector('#usb').textContent==='Disconnect'")
        frame = ''.join(f"D{j}\t" + '\t'.join(map(str,row)) + '\r\n'
                        for j,row in enumerate(saved['adc'], 2))
        page.evaluate("s=>{feed(s.slice(0,9));feed(s.slice(9)+s)}",frame)
        page.wait_for_function("document.querySelector('#memory').textContent.includes('2/3')")
        assert page.is_disabled('#report')
        page.evaluate("s=>feed(s)",frame)
        assert verify(page, saved).startswith('LIVE')
        page.click('#usb')
        page.wait_for_function("document.querySelector('#usb').textContent==='Connect Arduino'")
        print('PASS',name)
    assert not errors, errors

if __name__ == '__main__':
    with sync_playwright() as pw:
        browser = pw.chromium.launch(executable_path=os.getenv('CHROMIUM_PATH'))
        try:
            run(browser)
        finally:
            browser.close()
