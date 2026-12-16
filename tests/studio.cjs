// Run with Playwright and Chrome installed. Uses an isolated, offline draft.
const { chromium } = require('playwright');
const assert = require('node:assert/strict');
const { pathToFileURL } = require('node:url');

(async () => {
  const browser = await chromium.launch({channel:'chrome'});
  try {
    const page = await browser.newPage();
    page.setDefaultTimeout(4000);
    const errors = [];
    page.on('pageerror', e => errors.push(e.message));
    await page.goto(pathToFileURL('docs/index.html').href);
    for (const m of [0,1,2,3,4,5,6,7,8]){
      await page.selectOption('#model',String(m));
      const left=m===1||m===7;
      const [y,x,b,a]=left?[19,17,16,18]:[0,1,2,3];
      const value=i=>page.inputValue('#r'+i+' select');
      for(const i of [x,y,b])assert.equal(await value(i),'0');
      assert.equal(await value(a),'1');
      for(const i of [8,9])if(await page.locator('#r'+i).count())assert.equal(await value(i),'31');
      for(const i of [12,13])if(await page.locator('#r'+i).count())assert.equal(await value(i),'0');
      const trigger=left?23:7;
      assert.equal(await value(trigger),'32');
      for(const stick of [10,11])if(await page.locator('#r'+stick).count()){
        assert.equal(await value(stick),'26');
        assert.equal(await page.innerText('#r'+stick+' option:checked'),'⌨ Tab');
        assert.deepEqual(await page.evaluate(i=>JSON.parse(localStorage.getItem('jg4.draft')).buttons[i],stick),[48,0,'Tab']);
      }
      await page.selectOption('#r'+trigger+' select','4');
      assert.equal(await value(trigger),'4');
      await page.selectOption('#r'+trigger+' select','32');
      await page.click('#layers button:nth-child(4)');
      assert.equal(await page.inputValue('#modifier'),left?'22':'6');
      for(const i of [8,9])if(await page.locator('#r'+i).count())assert.equal(await value(i),'6');
      assert.equal(await value(x),'29');
      assert.equal(await value(b),'30');
      await page.click('#layers button:first-child');
    }
    await page.selectOption('#model','2');
    await page.selectOption('#r0 select','25');
    await page.keyboard.press('Control+Shift+K');
    await page.click('#confirmKey');
    for (const lang of ['ja','en']) {
      await page.selectOption('#language',lang);
      await page.reload();
      assert.equal(await page.getAttribute('html','lang'),lang);
      assert.equal(await page.innerText('#apply'),lang==='ja'?'Macに反映':'Apply to Mac');
      assert.equal(await page.inputValue('#r0 select'),'26');
      assert.equal(await page.locator('.row').count(),23);
      await page.selectOption('#r0 select','25');
      await page.click('#manual summary');
      await page.click('#keyMods input[value="262144"]');
      await page.click('#useSpace');
      await page.click('#abort');
      assert.equal(await page.inputValue('#r0 select'),'26');
      for (const width of [1280,1024,390]) {
        await page.setViewportSize({width,height:800});
        for (const mode of [0,1,3,4,5,6,7,8,2]) {
          await page.selectOption('#model',String(mode));
          assert(await page.evaluate(() => document.body.scrollWidth<=innerWidth &&
            [...document.querySelectorAll('.row')].every(row =>
              document.querySelector('.hot[data-k="'+row.dataset.k+'"]'))));
        }
      }
    }
    assert.deepEqual(errors,[]);
  } finally { await browser.close(); }
})();
