// Records every program in DSA Patterns and checks that recording did not change its output.
// Usage: node scripts/test-traces.ts [shard/of] [path filter]
// Finished recordings stay in .cache, so the pages open instantly afterwards.
import fs from "node:fs";
import path from "node:path";
import { runCpp, traceCpp } from "../src/lib/tracer/run.ts";
import { ROOT } from "../src/lib/tracer/toolchain.ts";
const DIR = process.env.DSA_PATTERNS_DIR || path.join(ROOT, "DSA Patterns");
const [sh, of] = (process.argv[2] ?? "0/1").split("/").map(Number);
const re = new RegExp(process.argv[3] ?? "", "i");
const stdin = JSON.parse(fs.readFileSync(path.join(ROOT, "data/stdin.json"), "utf8")) as Record<string, string>;
const files = (fs.readdirSync(DIR, { recursive: true }) as string[]).map((f) => f.replaceAll("\\", "/")).filter((f) => f.endsWith(".cpp") && re.test(f)).sort().filter((_, i) => i % of === sh);
const t0 = Date.now(); const rows: string[] = []; let ok = 0, ev = 0, capped = 0;
await Promise.all(files.map(async (f) => {
  const code = fs.readFileSync(path.join(DIR, f), "utf8"), inp = stdin[f] ?? "";
  const [t, r] = await Promise.all([traceCpp(code, inp), runCpp(code, inp)]);
  const same = t.out === r.out.replace(/\r\n/g, "\n");
  ev += t.events.length; if (t.capped) capped++;
  if (t.ok && r.ok && same && !t.lost && t.events.length > 3) ok++;
  else rows.push(`${f} | trace ${t.stage} ${t.code}${t.timedOut ? " TIMEOUT" : ""} plain ${r.stage} ${r.code}${r.timedOut ? " TIMEOUT" : ""} same=${same} events=${t.events.length} tries=${t.tries} lost=${t.lost} ${t.ok ? "" : t.err.slice(0, 500).replace(/\n/g, " / ")}`);
}));
console.log(`${files.length} programs, ${ok} clean, ${capped} longer than the step limit, ${ev} steps, ${((Date.now() - t0) / 1000).toFixed(0)}s`);
for (const r of rows.sort()) console.log(r);
