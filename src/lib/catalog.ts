import "server-only";
import fs from "node:fs";
import path from "node:path";
import { CODE_DIR, ROOT } from "./config";
import { complexity, readDocs } from "./docs";
import type { Entry, TopicInfo } from "./types";

type Meta = { algorithm: string; category: string; function: string; type: string };
const json = <T,>(f: string) => JSON.parse(fs.readFileSync(path.join(ROOT, "data", f), "utf8")) as T;
const topicsFile = json<{ meta: Record<string, { name: string; icon: string; color: string; tip: string }>; tips: Record<string, string>; types: Record<string, string> }>("topics.json");
const jsx = json<Record<string, Meta>>("jsx-meta.json");
const concepts = json<Record<string, unknown>>("concepts.json");
const stdin = json<Record<string, string>>("stdin.json");

const TOPICS: Record<string, { name: string; icon: string; color: string; tip: string }> = {
  ...topicsFile.meta,
  Sorting: { name: "Sorting", icon: "⇅", color: "#fb7185", tip: "Know why each sort works: swaps, merges, partitions or counting. Stability and extra memory decide which one to pick." },
};
const ORDER = ["Array", "String", "LL", "Stack and Queue", "Binary Search", "Sorting", "Recursion and Backtracking", "Bit Manipulation", "Maths", "Greedy", "Heap", "Tree", "Tries", "Graph", "FSTrees", "DP"];
const CAT: Record<string, string> = { "Segment and Fenwick Trees": "Segment & Fenwick Tree DP", Patterns: "Core Patterns", Trees: "DP on Trees", Graphs: "DP on Graphs", Strings: "DP on Strings", Greedy: "Greedy vs DP" };
const TIPS: Record<string, string> = { "Theory programs": "Short, runnable versions of the ideas explained in the notes. Start here if the topic is new to you.", Templates: "Clean templates to memorise and adapt in contests." };

const pretty = (f: string) => f.replace(/^\d+[_\s-]*/, "").replace(/([a-z])([A-Z])/g, "$1 $2").replace(/_/g, " ").replace(/\s+/g, " ").trim().replace(/\b[a-z]/, (c) => c.toUpperCase());

function read(rel: string): Entry {
  const code = fs.readFileSync(path.join(CODE_DIR, rel), "utf8");
  const p = rel.split("/"), file = p.at(-1)!.replace(/\.cpp$/, "");
  const isTpl = p[0] === "Templates";
  const topic = isTpl ? p[1] : p[0];
  const m = jsx[rel];
  let category = m?.category ?? (isTpl ? "Templates" : p.includes("Theory") ? (p.length > 3 ? `${p[2]} theory programs` : "Theory programs") : p.length > 2 ? (p[1] === "Exercises" ? "More exercises" : CAT[p[1]] ?? p[1]) : topic === "Sorting" ? "Sorting algorithms" : "Programs");
  if (topic === "DP" && !m && !isTpl && p.length > 2 && p[1] !== "Theory" && p[1] !== "Exercises") category = CAT[p[1]] ?? `${p[1]} DP`;
  const docs = readDocs(code);
  const pick = docs.find((d) => /question|problem|intuition|idea/i.test(d.title) && d.text) ?? docs.find((d) => d.text.length > 30);
  const summary = m?.function ?? (pick?.text.split(/\n\s*\n/)[0].replace(/\s+/g, " ").replace(/^(.{40,170}?[.!?])\s.*$/, "$1").slice(0, 190) || "");
  const { tc, sc } = complexity(code);
  return { path: rel.replace(/\.cpp$/, ""), topic, category, title: m?.algorithm ?? pretty(file), summary, type: m?.type ?? "", tc, sc, lines: code.split("\n").length, concept: rel in concepts, input: rel in stdin };
}

type Snap = { version: string; entries: Entry[]; at: number };
const cache = new Map<string, { m: number; e: Entry }>();
let snap: Snap | undefined;

/** Reads DSA Patterns live, so an edited, added or removed file shows up without a rebuild. */
export function catalog(): Snap {
  if (snap && Date.now() - snap.at < 1500) return snap;
  const files: [string, number][] = [];
  const walk = (d: string) => {
    for (const f of fs.readdirSync(path.join(CODE_DIR, d), { withFileTypes: true })) {
      const r = d ? `${d}/${f.name}` : f.name;
      if (f.isDirectory()) walk(r); else if (f.name.endsWith(".cpp")) files.push([r, fs.statSync(path.join(CODE_DIR, r)).mtimeMs]);
    }
  };
  if (fs.existsSync(CODE_DIR)) walk("");
  files.sort((a, b) => a[0].localeCompare(b[0], "en", { numeric: true }));
  const entries = files.map(([r, m]) => { const c = cache.get(r); if (c && c.m === m) return c.e; const e = read(r); cache.set(r, { m, e }); return e; });
  // exercises first, then the rest, templates and theory last
  const rank = (e: Entry) => (e.category === "Templates" ? 3 : /theory programs/i.test(e.category) ? 2 : e.path.includes("/Exercises/") ? 0 : 1);
  entries.sort((a, b) => rank(a) - rank(b));
  let h = 0; for (const [r, m] of files) for (const ch of r + m) h = (h * 31 + ch.charCodeAt(0)) | 0;
  return (snap = { version: `${files.length}-${(h >>> 0).toString(36)}`, entries, at: Date.now() });
}

export function topics(): TopicInfo[] {
  const { entries } = catalog();
  const ids = [...new Set(entries.map((e) => e.topic))].sort((a, b) => (ORDER.indexOf(a) + 99) % 99 - (ORDER.indexOf(b) + 99) % 99);
  return ids.map((id) => { const l = entries.filter((e) => e.topic === id); const t = TOPICS[id] ?? { name: id, icon: "◆", color: "#8b5cf6", tip: "" }; return { id, ...t, count: l.length, categories: new Set(l.map((e) => e.category)).size }; });
}
export const slugOf = (id: string) => id.toLowerCase().replace(/[^a-z0-9]+/g, "-");
export const findTopic = (slug: string) => topics().find((t) => slugOf(t.id) === slug);
export const tipFor = (cat: string) => topicsFile.tips[cat] ?? TIPS[cat] ?? (/theory programs/.test(cat) ? TIPS["Theory programs"] : undefined);
export const typeColor = (t: string) => Object.entries(topicsFile.types).find(([k]) => t.includes(k))?.[1] ?? "#94a3b8";

export function program(p: string) {
  const { entries } = catalog();
  const entry = entries.find((e) => e.path === p);
  if (!entry) return null; // only files listed in the catalogue can be opened
  const rel = entry.path + ".cpp";
  const code = fs.readFileSync(path.join(CODE_DIR, rel), "utf8").replace(/^\uFEFF/, "").replace(/\r\n/g, "\n");
  const same = entries.filter((e) => e.topic === entry.topic), i = same.indexOf(entry);
  return { entry, code, stdin: stdin[rel] ?? "", concept: concepts[rel] ?? null, docs: readDocs(code), prev: same[i - 1] ?? null, next: same[i + 1] ?? null };
}
