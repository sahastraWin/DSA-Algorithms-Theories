import "server-only";
import fs from "node:fs";
import path from "node:path";
import { NOTES_DIR, PDF_DIR, ROOT } from "./config";
import { catalog } from "./catalog";
import { expand, headings, index } from "./notes-core";
import type { NoteMeta, NoteRef } from "./types";

const metas = JSON.parse(fs.readFileSync(path.join(ROOT, "content/notes.json"), "utf8")) as NoteMeta[];
export const allNotes = () => metas;
const raw = (m: NoteMeta) => fs.readFileSync(path.join(NOTES_DIR, m.file + ".md"), "utf8");
// program blocks stay as references; the page loads the current file from DSA Patterns when it is shown
const keep = () => null;

let memo: { v: string; refs: Map<string, NoteRef[]>; extra: Map<string, string[]> } | undefined;
function refs() {
  const c = catalog();
  if (memo?.v === c.version) return memo;
  const idx = index(metas.map((m) => ({ meta: m, md: raw(m) })), c.entries.map((e) => ({ file: e.path + ".cpp", topic: e.topic })));
  return (memo = { v: c.version, ...idx });
}

export function note(slug: string) {
  const m = metas.find((x) => x.slug === slug);
  if (!m) return null;
  const md = expand(raw(m), keep, refs().extra.get(slug) ?? [], true);
  return { meta: m, md, headings: headings(md), pdf: fs.existsSync(path.join(PDF_DIR, m.group, m.file + ".pdf")) };
}
export function pdfPath(slug: string) { const m = metas.find((x) => x.slug === slug); return m && path.join(PDF_DIR, m.group, m.file + ".pdf"); }

/** The part of the notes that covers one program. */
export function noteFor(file: string): { ref: NoteRef; md: string } | null {
  const r = refs().refs.get(file)?.[0];
  if (!r) return null;
  const m = metas.find((x) => x.slug === r.slug)!;
  const lines = expand(raw(m), keep, refs().extra.get(m.slug) ?? [], true).split("\n");
  const hs = headings(lines.join("\n"), true);
  const i = hs.findIndex((h) => h.id === r.id);
  if (i < 0) return { ref: r, md: "" };
  const end = hs.slice(i + 1).find((h) => h.level <= hs[i].level);
  let md = lines.slice(hs[i].line, end ? end.line : undefined).join("\n");
  if (md.length > 60_000) md = md.slice(0, 60_000).replace(/\n[^\n]*$/, "") + ((md.slice(0, 60_000).match(/^```/gm)?.length ?? 0) % 2 ? "\n```" : "") + "\n\n> 💡 This section is long. Open the full note to read on.";
  return { ref: r, md };
}
