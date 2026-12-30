// Shared by the site and by scripts/build-pdf.mjs. No server-only imports here.
import type { Heading, NoteMeta, NoteRef } from "./types.ts";

export const slug = (s: string) => s.toLowerCase().replace(/[`*_~]/g, "").replace(/[^\p{L}\p{N}]+/gu, "-").replace(/^-+|-+$/g, "") || "section";
export const plain = (s: string) => s.replace(/[`*]/g, "").replace(/\\([*_<>|])/g, "$1").trim();

export function headings(md: string, all = false): (Heading & { line: number })[] {
  const out: (Heading & { line: number })[] = [], seen = new Map<string, number>(); let f = false;
  md.split("\n").forEach((l, line) => {
    if (/^\s*```/.test(l)) { f = !f; return; }
    const m = !f && l.match(/^(#{1,6})\s+(.+?)\s*$/);
    if (!m) return;
    const text = plain(m[2]); let id = slug(text); const n = seen.get(id) ?? 0; seen.set(id, n + 1); if (n) id += "-" + n;
    if (all || (m[1].length > 1 && m[1].length < 4)) out.push({ id, text, level: m[1].length, line });
  });
  return out;
}

const more = (files: string[]) => files.length ? "\n\n## 📁 More programs from the code folder\n\n> 💡 These programs are in `DSA Patterns` and complete this topic. The code below is read from that folder.\n" + files.map((f) => `\n### ${f.split("/").at(-1)!.replace(/\.cpp$/, "").replace(/^\d+_/, "").replace(/_/g, " ")}\n\n> 📁 \`DSA Patterns/${f}\`\n\n\`\`\`cpp file="${f}"\n\`\`\`\n`).join("") : "";

/** Puts the current code from DSA Patterns into every program block, so notes and code cannot drift apart. */
export function expand(md: string, read: (f: string) => string | null, extra: string[], keepMissing = false) {
  return (md.trimEnd() + more(extra) + "\n").replace(/^```cpp file="([^"]+)"\n```$/gm, (all, f: string) => {
    const c = read(f);
    return c === null ? (keepMissing ? all : "> ⚠️ This program is no longer in `DSA Patterns/" + f + "`.") : `\`\`\`cpp file="${f}"\n${c.trim()}\n\`\`\``;
  });
}

/** Finds where each program is discussed, and which programs no note mentions yet. */
export function index(notes: { meta: NoteMeta; md: string }[], files: { file: string; topic: string }[]) {
  const refs = new Map<string, NoteRef[]>(), known = new Set(files.map((f) => f.file));
  const add = (f: string, r: NoteRef) => { const l = refs.get(f) ?? []; if (!l.some((x) => x.id === r.id && x.slug === r.slug)) l.push(r); refs.set(f, l); };
  for (const { meta, md } of notes) {
    const hs = headings(md, true); const lines = md.split("\n");
    lines.forEach((l, i) => {
      for (const m of l.matchAll(/file="([^"]+\.cpp)"|`DSA Patterns\/([^`]+\.cpp)`/g)) {
        const f = m[1] ?? m[2]; if (!known.has(f)) continue;
        const before = hs.filter((h) => h.line < i); let h = before.at(-1); if (!h) continue;
        // a program block sits in a small heading; the topic heading above it holds the theory
        while (h && h.level > 3) { const lv: number = h.level, ln: number = h.line; const up = before.filter((x) => x.line < ln && x.level < lv).at(-1); if (!up) break; h = up; }
        add(f, { slug: meta.slug, title: meta.title, id: h!.id, heading: h!.text });
      }
    });
  }
  const extra = new Map<string, string[]>();
  for (const { file, topic } of files) {
    if (refs.has(file)) continue;
    const m = notes.find((n) => n.meta.topic === topic && n.meta.kind === "algorithms") ?? notes.find((n) => n.meta.topic === topic);
    if (!m) continue;
    const l = extra.get(m.meta.slug) ?? []; l.push(file); extra.set(m.meta.slug, l);
    const t = file.split("/").at(-1)!.replace(/\.cpp$/, "").replace(/^\d+_/, "").replace(/_/g, " ");
    add(file, { slug: m.meta.slug, title: m.meta.title, id: slug(t), heading: t });
  }
  return { refs, extra };
}
