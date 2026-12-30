import "server-only";
import { instrument } from "./tracer/instrument.ts";

const TODO = "// ✍️ TODO: write your code here";

/** Practice versions of a program: function bodies removed, or the key lines removed. */
export function practice(code: string) {
  const { fns } = instrument(code);
  const real = fns.filter((f) => f.name !== "main");
  const outer = real.filter((f) => !real.some((g) => g !== f && g.bodyStart < f.bodyStart && g.bodyEnd > f.bodyEnd));
  const targets = outer.length ? outer : fns.filter((f) => f.name === "main");
  // the solution is explained in comments: keep only the ones above the code
  let blank = code;
  for (const f of [...targets].sort((a, b) => b.bodyStart - a.bodyStart)) {
    const ls = code.lastIndexOf("\n", f.bodyStart - 1) + 1, pad = code.slice(ls).match(/^[ \t]*/)![0], unit = pad + "    ";
    const ret = f.name === "main" && !f.lambda ? "\n" + unit + "return 0;" : !f.lambda && f.ret && !/\bvoid\b|\bauto\b|&\s*$/.test(f.ret) && !f.cls?.startsWith(f.name) ? "\n" + unit + "return {};" : "";
    blank = blank.slice(0, f.bodyStart) + "\n" + unit + TODO + ret + "\n" + pad + blank.slice(f.bodyEnd);
  }
  const lines = code.split("\n"); let k = 0, gaps = 0;
  const inFn = (n: number) => targets.some((f) => n > f.line && n < f.end);
  const gap = lines.map((l, i) => {
    const t = l.replace(/\/\/.*$/, "").trim();
    if (!inFn(i + 1) || !/;$/.test(t) || !/[=(]|return .{2,}/.test(t) || /^(for|while|if|else|cout|cin|case|})/.test(t) || /\{|\}/.test(t) || (t.match(/\(/g)?.length ?? 0) !== (t.match(/\)/g)?.length ?? 0)) return l;
    if (k++ % 3 !== 1) return l;
    gaps++; return l.match(/^\s*/)![0] + `/* ✍️ fill in this line */`;
  }).join("\n");
  // the header comment is already on the Problem tab; without it the editor opens at the code
  const lean = (c: string) => c.replace(/^\s*\/\*[\s\S]*?\*\/\s*/, "");
  return { blank: lean(blank), gaps: lean(gaps ? gap : blank), gapCount: gaps, targets: targets.map((f) => f.name) };
}
