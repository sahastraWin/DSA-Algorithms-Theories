// Draws sampled steps of every recorded program on the server, to catch views that would crash.
// Run after test-traces. Usage: npx tsx scripts/test-views.tsx [shard/of]
import fs from "node:fs"; import path from "node:path";
import { renderToString } from "react-dom/server";
import { Stage } from "../src/components/viz/stage";
import { explain } from "../src/lib/explain";
import { buildTimeline } from "../src/lib/timeline";
import { traceCpp } from "../src/lib/tracer/run";
const root = path.join(import.meta.dirname, ".."), DIR = process.env.DSA_PATTERNS_DIR || path.join(root, "DSA Patterns"); const [sh, of] = (process.argv[2] ?? "0/1").split("/").map(Number);
const stdin = JSON.parse(fs.readFileSync(path.join(root, "data/stdin.json"), "utf8"));
const files = (fs.readdirSync(DIR, { recursive: true }) as string[]).map((f) => f.replaceAll("\\", "/")).filter((f) => f.endsWith(".cpp")).sort().filter((_, i) => i % of === sh);
let steps = 0, bad = 0, only = 0, slow = 0; const seen: Record<string, number> = {}, weak: string[] = [];
for (const f of files) {
  const code = fs.readFileSync(path.join(DIR, f), "utf8").replace(/^\uFEFF/, "").replace(/\r\n/g, "\n"); const t = await traceCpp(code, stdin[f] ?? "");
  const tl = buildTimeline(t), L = code.split("\n"); let rich = 0; const every = Math.max(1, Math.floor(tl.steps.length / 14));
  try {
    for (let i = 0; i < tl.steps.length; i++) { const s = explain(tl.steps, i, L, t.out); if (!s.title || /undefined|\[object/.test(s.title + s.text)) { bad++; if (bad < 8) console.log("TEXT", f, i, s); } }
    for (let i = 0; i < tl.steps.length; i += every) { const a = performance.now(); const h = renderToString(<Stage steps={tl.steps} i={i} lines={L} index={t.index} bits={false} />); slow = Math.max(slow, performance.now() - a); steps++; if (/NaN|Infinity(?!<)|\[object/.test(h)) { bad++; if (bad < 8) console.log("HTML", f, i, h.match(/.{60}(NaN|Infinity|\[object).{40}/)?.[0]); } if (h.includes("<section")) rich++; for (const k of ["graph ·", "objects linked", "priority queue ·", "stack ·", "queue ·", "map ·", " rows<", "string<", "slice "]) if (h.includes(k)) seen[k] = (seen[k] ?? 0) + 1; }
  } catch (e) { bad++; console.log("CRASH", f, String(e).slice(0, 200)); }
  if (!rich) { only++; weak.push(f); }
}
console.log(files.length, "programs,", steps, "pictures,", bad, "problems,", only, "with numbers only, slowest", slow.toFixed(0), "ms", JSON.stringify(seen)); console.log(weak.join(" | ").slice(0, 900));
