// Puts the current code of DSA Patterns into the PDFs of "DSA Theory and Algorithms".
//   npm run notes:pdf           rebuild the notes whose text or code changed, then the combined PDFs
//   npm run notes:check         only list what is out of date
//   npm run notes:pdf -- --all  rebuild everything
import { execFile } from "node:child_process";
import { createHash } from "node:crypto";
import fs from "node:fs";
import path from "node:path";
import { PDFDocument, PDFHexString, PDFName, PDFNumber, type PDFRef } from "pdf-lib";
import { CODE_DIR, NOTES_DIR, PDF_DIR, ROOT } from "../src/lib/config.ts";
import { expand, index } from "../src/lib/notes-core.ts";
import type { NoteMeta } from "../src/lib/types.ts";

const args = process.argv.slice(2), check = args.includes("--check"), all = args.includes("--all");
const STATE = path.join(ROOT, "content", "pdf-state.json"), TMP = path.join(ROOT, ".cache", "pdf");
const metas = JSON.parse(fs.readFileSync(path.join(ROOT, "content/notes.json"), "utf8")) as NoteMeta[];
const state: Record<string, string> = fs.existsSync(STATE) ? JSON.parse(fs.readFileSync(STATE, "utf8")) : {};
const pdfOf = (m: NoteMeta) => path.join(PDF_DIR, m.group, m.file + ".pdf");

const files = (fs.readdirSync(CODE_DIR, { recursive: true }) as string[]).map((f) => f.replaceAll("\\", "/")).filter((f) => f.endsWith(".cpp")).sort((a, b) => a.localeCompare(b, "en", { numeric: true }));
if (!files.length) throw new Error("No .cpp files in " + CODE_DIR);
const read = (f: string) => { try { return fs.readFileSync(path.join(CODE_DIR, f), "utf8").replace(/^\uFEFF/, "").replace(/\r\n/g, "\n"); } catch { return null; } };
const raw = metas.map((m) => ({ meta: m, md: fs.readFileSync(path.join(NOTES_DIR, m.file + ".md"), "utf8").replace(/\r\n/g, "\n") }));
const { extra } = index(raw, files.map((file) => { const p = file.split("/"); return { file, topic: p[0] === "Templates" ? p[1] : p[0] }; }));

const notes = raw.map(({ meta, md }) => {
  const text = expand(md, read, extra.get(meta.slug) ?? []).replace(/^```cpp file="[^"]+"$/gm, "```cpp");
  return { meta, text, hash: createHash("sha256").update(text).digest("hex").slice(0, 16), title: text.split("\n")[0].replace(/^#\s*(📘\s*)?/u, "") };
});
const stale = notes.filter((n) => all || state[n.meta.slug] !== n.hash || !fs.existsSync(pdfOf(n.meta)));
if (check || !stale.length) {
  console.log(stale.length ? `${stale.length} PDF(s) are older than the code or notes:\n` + stale.map((n) => "  " + n.meta.file).join("\n") + "\nRun: npm run notes:pdf" : "All PDFs match DSA Patterns.");
  process.exit(check && stale.length ? 1 : 0);
}

fs.rmSync(TMP, { recursive: true, force: true }); fs.mkdirSync(TMP, { recursive: true });
const python = process.env.PYTHON || (process.platform === "win32" ? "python" : "python3");
const render = (n: (typeof notes)[number]) => new Promise<void>((ok, bad) => {
  const md = path.join(TMP, n.meta.slug + ".md"), pdf = path.join(TMP, n.meta.slug + ".pdf"); fs.writeFileSync(md, n.text);
  execFile(python, [path.join(ROOT, "tools/notion-notes/scripts/render.py"), md, pdf], { env: { ...process.env, PYTHONIOENCODING: "utf-8" }, maxBuffer: 1e7 }, (e, out, err) => {
    if (e || !fs.existsSync(pdf)) return bad(new Error(`${n.meta.file}: ${(out + err).trim().slice(-600) || e?.message}`));
    console.log("  built " + n.meta.file); ok();
  });
});
console.log(`Building ${stale.length} of ${notes.length} notes...`);
const queue = [...stale].sort((a, b) => b.text.length - a.text.length);
await Promise.all([0, 1, 2, 3].map(async () => { for (let n; (n = queue.shift()); ) await render(n); }));

/** Joins the notes of one group into one PDF with a bookmark for each note. */
async function combine(list: typeof notes, to: string) {
  const out = await PDFDocument.create(), marks: { title: string; page: PDFRef }[] = [];
  for (const n of list) {
    const made = path.join(TMP, n.meta.slug + ".pdf"), src = await PDFDocument.load(fs.readFileSync(fs.existsSync(made) ? made : pdfOf(n.meta)));
    const pages = await out.copyPages(src, src.getPageIndices()); pages.forEach((p) => out.addPage(p)); marks.push({ title: n.title, page: pages[0].ref });
  }
  const c = out.context, root = c.nextRef(), refs = marks.map(() => c.nextRef());
  marks.forEach((m, i) => c.assign(refs[i], c.obj({ Title: PDFHexString.fromText(m.title), Parent: root, Dest: [m.page, PDFName.of("Fit")], ...(i ? { Prev: refs[i - 1] } : {}), ...(refs[i + 1] ? { Next: refs[i + 1] } : {}) })));
  c.assign(root, c.obj({ Type: "Outlines", First: refs[0], Last: refs.at(-1)!, Count: PDFNumber.of(refs.length) }));
  out.catalog.set(PDFName.of("Outlines"), root); out.catalog.set(PDFName.of("PageMode"), PDFName.of("UseOutlines"));
  fs.writeFileSync(to, await out.save({ useObjectStreams: true }));
}
const put: [string, string][] = stale.map((n) => [path.join(TMP, n.meta.slug + ".pdf"), pdfOf(n.meta)]);
for (const name of new Set(stale.map((n) => n.meta.combined))) {
  const list = notes.filter((n) => n.meta.combined === name), tmp = path.join(TMP, `_${name}.pdf`);
  await combine(list, tmp); put.push([tmp, path.join(PDF_DIR, list[0].meta.group, name + ".pdf")]); console.log("  joined " + name);
}
// everything is built, so replace the old files; the previous version of each is kept in .cache/pdf-previous
for (const [from, to] of put) {
  const old = path.join(ROOT, ".cache", "pdf-previous", path.relative(PDF_DIR, to));
  try { if (fs.existsSync(to)) { fs.mkdirSync(path.dirname(old), { recursive: true }); fs.copyFileSync(to, old); } fs.mkdirSync(path.dirname(to), { recursive: true }); fs.copyFileSync(from, to); }
  catch (e) { console.error(`Could not write ${to}. Close it in your PDF reader and run this again.\n${(e as Error).message}`); process.exit(1); }
}
for (const n of stale) state[n.meta.slug] = n.hash;
fs.writeFileSync(STATE, JSON.stringify(state, null, 1) + "\n");
console.log(`Done. ${put.length} PDFs updated in ${PDF_DIR}`);
