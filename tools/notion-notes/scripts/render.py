#!/usr/bin/env python3
"""Markdown -> Notion-style PDF. Usage: render.py notes.md [notes.pdf]"""
import base64, json, os, re, shutil, subprocess, sys, tempfile
from pathlib import Path

ASSETS = Path(__file__).resolve().parent.parent / "assets"

CSS = """
@page { size: A4; margin: 14mm 13mm 16mm; }
* { box-sizing: border-box; -webkit-print-color-adjust: exact; print-color-adjust: exact; }
body { font-family: 'Comic Sans MS','Comic Neue','Comic Relief',cursive,'Segoe UI Emoji','Apple Color Emoji','Noto Color Emoji';
       font-weight: 700; -webkit-text-stroke: 0.2px; font-size: 12pt; line-height: 1.55; color: #2f3437; margin: 0; }
h1 { font-size: 25pt; margin: 0 0 12px; padding: 18px 20px; border-radius: 14px;
     background: linear-gradient(120deg,#e8f0ff,#f5e9ff); }
h2 { font-size: 16.5pt; margin: 24px 0 10px; padding: 6px 12px; border-radius: 8px;
     background: #eef6f3; border-left: 6px solid #2f9e7a; }
strong { color: #1d4ed8; }
h3 { font-size: 13.5pt; color: #5b45b0; margin: 16px 0 6px; }
h1,h2,h3,h4 { break-after: avoid; line-height: 1.3; }
blockquote { margin: 10px 0; padding: 10px 14px; background: #fff7e0; border: 1px solid #f1dfa6;
             border-radius: 10px; break-inside: avoid; }
blockquote p { margin: 0; }
code { font-family: Consolas,Menlo,'DejaVu Sans Mono',monospace; font-size: 9.2pt;
       background: #f1f1ef; color: #b3364a; padding: 1px 5px; border-radius: 4px; }
pre { background: #f7f6f3; border: 1px solid #e4e2dd; border-radius: 10px; padding: 12px 14px;
      white-space: pre-wrap; overflow-wrap: anywhere; line-height: 1.45; }
pre code { background: none; color: #24292f; padding: 0; }
table { border-collapse: collapse; width: 100%; margin: 10px 0; font-size: 10.5pt; }
th,td { border: 1px solid #dcdad5; padding: 6px 9px; text-align: left; vertical-align: top; }
th { background: #eef0fb; }
tr, .diagram { break-inside: avoid; }
.diagram { text-align: center; margin: 12px 0; }
.diagram svg { max-width: 100%; max-height: 105mm; }
img { max-width: 100%; }
hr { border: 0; border-top: 2px dashed #ddd; }
"""

JS = """
(async () => {
  const errors = [];
  document.body.innerHTML = marked.parse(SOURCE, {breaks:true});
  document.querySelectorAll('code.language-mermaid').forEach(c => {
    const d = document.createElement('div');
    d.className = 'diagram'; d.textContent = c.textContent; c.parentElement.replaceWith(d);
  });
  await document.fonts.ready;
  const font = "'Comic Sans MS','Comic Neue','Comic Relief',cursive";
  mermaid.initialize({startOnLoad:false, theme:'base', fontFamily:font,
    themeVariables:{primaryColor:'#e8f0ff', primaryBorderColor:'#6b7fd7', lineColor:'#555',
                    primaryTextColor:'#2f3437', fontSize:'15px'}});
  let i = 0;
  for (const el of document.querySelectorAll('.diagram')) {
    try { el.innerHTML = (await mermaid.render('m' + (i++), el.textContent)).svg; }
    catch (e) { errors.push('diagram ' + i + ': ' + e.message.split('\\n')[0]); }
  }
  window.RESULT = errors;
})();
"""

def font_faces():
    out = []
    for f in sorted((ASSETS / "fonts").glob("*.woff2")):
        weight, style = f.stem.split("-")[-2:]
        data = base64.b64encode(f.read_bytes()).decode()
        out.append(f"@font-face{{font-family:'Comic Neue';font-weight:{weight};font-style:{style};"
                   f"src:url(data:font/woff2;base64,{data}) format('woff2')}}")
    return "".join(out)

def build_html(md_path):
    text = md_path.read_text(encoding="utf-8")
    # Escape raw "<" outside code so things like vector<int> are not read as HTML
    parts = re.split(r"(```.*?```|`[^`\n]*`)", text, flags=re.S)
    text = "".join(p if i % 2 else p.replace("<", "&lt;") for i, p in enumerate(parts))
    source = json.dumps(text).replace("</", "<\\/")
    lib = lambda n: (ASSETS / n).read_text(encoding="utf-8").replace("</script", "<\\/script")
    base = md_path.parent.as_uri() + "/"
    return (f"<!doctype html><html><head><meta charset='utf-8'><base href='{base}'>"
            f"<style>{font_faces()}{CSS}</style></head><body>"
            f"<script>{lib('marked.min.js')}</script><script>{lib('mermaid.min.js')}</script>"
            f"<script>const SOURCE={source};{JS}</script></body></html>")

def with_playwright(html_file, pdf):
    from playwright.sync_api import sync_playwright
    with sync_playwright() as p:
        browser = None
        for opts in ({}, {"channel": "chrome"}, {"channel": "msedge"}):
            try:
                browser = p.chromium.launch(**opts); break
            except Exception:
                pass
        if browser is None:
            raise RuntimeError("no browser for Playwright")
        page = browser.new_page()
        page.goto(html_file.as_uri())
        page.wait_for_function("window.RESULT !== undefined", timeout=90000)
        errors = page.evaluate("window.RESULT")
        page.pdf(path=str(pdf), format="A4", print_background=True, prefer_css_page_size=True,
                 display_header_footer=True, header_template="<span></span>",
                 footer_template="<div style='width:100%;font-size:8px;text-align:center;color:#999'>"
                                 "<span class='pageNumber'></span> / <span class='totalPages'></span></div>")
        browser.close()
    return errors

def with_system_browser(html_file, pdf):
    names = ["google-chrome", "chromium", "chromium-browser", "chrome", "msedge"]
    paths = [shutil.which(n) for n in names] + [
        r"C:\Program Files\Google\Chrome\Application\chrome.exe",
        r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe",
        "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"]
    exe = next((x for x in paths if x and os.path.exists(x)), None)
    if not exe:
        sys.exit("No browser found. Run: pip install playwright && playwright install chromium")
    subprocess.run([exe, "--headless=new", "--disable-gpu", "--no-pdf-header-footer",
                    "--virtual-time-budget=60000", f"--print-to-pdf={pdf}", html_file.as_uri()],
                   check=True, timeout=180)
    print("Note: used system browser; check diagrams visually.")
    return []

def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    md = Path(sys.argv[1]).resolve()
    pdf = Path(sys.argv[2] if len(sys.argv) > 2 else md.with_suffix(".pdf")).resolve()
    with tempfile.TemporaryDirectory() as tmp:
        html_file = Path(tmp) / "notes.html"
        html_file.write_text(build_html(md), encoding="utf-8")
        try:
            errors = with_playwright(html_file, pdf)
        except Exception as e:
            print(f"Playwright unavailable ({str(e).splitlines()[0]}); trying system browser.")
            errors = with_system_browser(html_file, pdf)
    print("PDF written:", pdf)
    for e in errors:
        print("MERMAID ERROR:", e)
    sys.exit(2 if errors else 0)

if __name__ == "__main__":
    main()
