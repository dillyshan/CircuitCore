"""Replay the captured matrices in the released HTML with Python and Playwright."""
import json
import os
from pathlib import Path
from playwright.sync_api import sync_playwright

folder = Path(__file__).resolve().parent
html = folder.parents[1] / 'software' / 'CircuitCore-v0.7.html'
cases = json.loads((folder / 'scans.json').read_text(encoding='utf8'))

def run(page):
    page.goto(html.as_uri())
    page.click('summary:has-text("Paste a scan")')
    for name, case in cases.items():
        page.click('#edit')
        for i, r in enumerate(case['target']):
            page.fill(f'#r{i}', str(r) if r else '')
        page.click('#targets button')
        page.fill('#input', '\n'.join('D%d '%i + ' '.join(map(str,row))
                                     for i,row in enumerate(case['adc'],2)))
        page.click('#parse')
        with page.expect_download() as download:
            page.click('#report')
        report = json.loads(download.value.path().read_text(encoding='utf8'))
        assert report['adc'] == case['adc'] and report['tolerancePercent']==10
        results = report['results']
        assert [r['state'] for r in results] == case['states'], name
        values = [round(r['measuredKOhm'],3) for r in results if r['measuredKOhm']]
        assert values == case['estimates'], (name, values)
        guide = report['wiringGuide']
        assert page.is_visible('#coach') == bool(case['guide'])
        if guide and guide['kind']=='possible-lead':
            assert [guide[k] for k in ('shared','from','to')] == case['guide']
            assert guide['target']==(2.2 if name=='lead-2200' else 4.7)
        else:
            assert (guide and guide['kind']) == case['guide']
        print('PASS',name)

if __name__=='__main__':
    with sync_playwright() as p:
        browser = p.chromium.launch(executable_path=os.getenv('CHROMIUM_PATH'))
        run(browser.new_page())
        browser.close()
