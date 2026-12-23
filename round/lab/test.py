from playwright.sync_api import sync_playwright
from pathlib import Path
import shutil
with sync_playwright() as p:
    browser=p.chromium.launch(executable_path=shutil.which("chromium"),args=['--no-sandbox'])
    for width,height in [(1320,900),(390,844)]:
        page=browser.new_page(viewport=dict(width=width,height=height))
        errors=[]
        page.on('pageerror',lambda e: errors.append(str(e)))
        page.goto(Path('compare.html').resolve().as_uri())
        page.wait_for_function('document.querySelector("#right").naturalWidth===480')
        page.screenshot(path='/tmp/demo'+str(width)+'.png',full_page=True)
        assert page.evaluate('document.documentElement.scrollWidth<=innerWidth')
        page.click('#play')
        page.wait_for_function('Number(document.querySelector("#tilt").value)>0')
        page.click('#zero')
        page.click('#dome')
        page.select_option('#pick','balance')
        page.focus('#tilt')
        page.keyboard.press('ArrowRight')
        assert page.locator('#readout').inner_text()=='0.5°'
        for key in ['ref','balance','bright','flash','eight']:
            page.select_option('#geometry',key)
            page.click('#bottom')
            page.locator('#mesh').press('ArrowDown')
            for ext in ['obj','csv']:
                with page.expect_download() as h:page.click('#'+ext)
                assert h.value.path().read_bytes()==Path(('results/' if ext=='csv' else '')+h.value.suggested_filename).read_bytes()
        for test in ['axial','tilted','shadow','small','fine','validation']:
            page.select_option('#scenario',test)
            assert page.locator('tbody tr').count()==5
        print(width,errors)
        assert not errors
        page.close()
    browser.close()
