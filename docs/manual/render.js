// LoVE's manual: an HTML page printed to an A4 PDF with Chromium (build.py calls it).
// node render.js page.html out.pdf "footer text"
const { chromium } = require('playwright');
const path = require('path');

(async () => {
  const [src, out, foot] = process.argv.slice(2);
  const browser = await chromium.launch();
  const page = await browser.newPage();
  await page.goto('file://' + path.resolve(src), { waitUntil: 'load' });
  await page.evaluate(() => document.fonts.ready);
  const footer = `<div style="width:100%;font:600 7.5pt 'Barlow Condensed',Arial,sans-serif;letter-spacing:.08em;color:#7A7A86;
    padding:0 16mm;display:flex;justify-content:space-between"><span>${foot.toUpperCase()}</span>
    <span><span class="pageNumber"></span></span></div>`;
  await page.pdf({
    path: out, format: 'A4', printBackground: true, preferCSSPageSize: true,
    displayHeaderFooter: true, headerTemplate: '<span></span>', footerTemplate: footer,
    outline: true, tagged: true,
  });
  await browser.close();
})().catch(e => { console.error(e); process.exit(1); });
