import fs from "node:fs";
import path from "node:path";
import zlib from "node:zlib";
import { createHash, randomUUID } from "node:crypto";
import { apply, instrument, type FnInfo } from "./instrument.ts";
import { CACHE, FLAGS, LINK, ROOT, sh, slot, toolchain } from "./toolchain.ts";

export type RunResult = { ok: boolean; stage: "setup" | "compile" | "run"; out: string; err: string; code: number | null; timedOut: boolean; ms: number };
export type TraceEvent = { k: "call" | "exit" | "step" | "cond" | "ret" | "cap" | "crash"; l: number; d: number; o: number; fr: number; fn?: string; cl?: number; lam?: 1; r?: unknown; sig?: number; n?: [number, string, number][]; x?: number[]; s?: Record<string, unknown>; h?: Record<string, unknown> };
export type TraceResult = RunResult & { events: TraceEvent[]; fns: Pick<FnInfo, "name" | "line" | "end" | "params" | "lambda" | "cls">[]; index: Record<string, string[]>; capped: boolean; tries: number; lost: number };

const work = () => { const d = path.join(CACHE, "tmp", randomUUID()); fs.mkdirSync(d, { recursive: true }); return d; };
const drop = (d: string) => { try { fs.rmSync(d, { recursive: true, force: true, maxRetries: 3 }); } catch {} };
const RUN_MS = 10_000;
const cleanErr = (s: string) => s.replace(/[A-Za-z]:[^\s:]*[\\/](?=prog\.cpp)/g, "").slice(0, 12_000);
const fail = (stage: RunResult["stage"], err: string): RunResult => ({ ok: false, stage, out: "", err, code: null, timedOut: false, ms: 0 });

function finish(r: Awaited<ReturnType<typeof sh>>, out: string): RunResult {
  const cut = out.length > 300_000 ? out.slice(0, 300_000) + "\n… output cut" : out;
  return { ok: r.code === 0 && !r.timedOut, stage: "run", out: cut, err: r.err, code: r.code, timedOut: r.timedOut, ms: r.ms };
}

/** Compiles and runs a program exactly as written. */
export async function runCpp(code: string, stdin = ""): Promise<RunResult> {
  const t = await toolchain();
  if (t.err !== undefined) return fail("setup", t.err);
  return slot(async () => {
    const d = work();
    try {
      fs.writeFileSync(path.join(d, "prog.cpp"), code);
      const c = await sh(t.cxx, [...FLAGS, "-I", t.inc, "prog.cpp", "-o", "prog.exe", ...LINK], { cwd: d, env: t.env });
      if (c.code !== 0) return fail("compile", cleanErr(c.err));
      const r = await sh(path.join(d, "prog.exe"), [], { cwd: d, env: t.env, input: stdin, timeout: RUN_MS });
      return finish(r, r.out);
    } finally { drop(d); }
  });
}

export const VERSION = createHash("sha1").update(["tracer/vz.hpp", "src/lib/tracer/instrument.ts"].map((f) => { try { return fs.readFileSync(path.join(ROOT, f), "utf8"); } catch { return ""; } }).join("")).digest("hex").slice(0, 8);
const keyOf = (code: string, stdin: string, focus: string, max: number) => createHash("sha1").update([VERSION, code, stdin, focus, max].join("\u0000")).digest("hex");

/** Runs a program with recording on. Results are cached by content. */
export async function traceCpp(code: string, stdin = "", focus = "", max = 1500): Promise<TraceResult> {
  code = code.replace(/^\uFEFF/, "");
  const file = path.join(CACHE, "traces", keyOf(code, stdin, focus, max) + ".json.gz");
  try { return JSON.parse(zlib.gunzipSync(fs.readFileSync(file)).toString("utf8")); } catch {}
  const empty = { events: [], fns: [], index: {}, capped: false, tries: 0, lost: 0 };
  const t = await toolchain();
  if (t.err !== undefined) return { ...fail("setup", t.err), ...empty };
  const a = instrument(code);
  const fns = a.fns.map(({ name, line, end, params, lambda, cls }) => ({ name, line, end, params, lambda, cls }));
  const res = await slot(async (): Promise<TraceResult> => {
    const d = work();
    try {
      const dropped = new Set<number>();
      let tries = 0, last = "";
      for (; tries < 9; tries++) {
        const { code: c2, at } = apply(code, a, dropped);
        fs.writeFileSync(path.join(d, "prog.cpp"), c2);
        const c = await sh(t.cxx, [...FLAGS, "-I", t.inc, "prog.cpp", "-o", "prog.exe", ...LINK], { cwd: d, env: t.env });
        if (c.code === 0) { last = ""; break; }
        last = c.err;
        const before = dropped.size;
        if (tries === 0) { // the program itself may be wrong: check it before removing anything
          fs.writeFileSync(path.join(d, "orig.cpp"), code);
          const o = await sh(t.cxx, [...FLAGS, "-fsyntax-only", "-I", t.inc, "orig.cpp"], { cwd: d, env: t.env });
          if (o.code !== 0) return { ...fail("compile", cleanErr(o.err).replaceAll("orig.cpp", "prog.cpp")), ...empty, fns };
        }
        for (const m of c.err.matchAll(/prog\.cpp:(\d+):(\d+):\s+(error|required from|note)/g)) {
          if (m[3] === "note") continue;
          const L = +m[1], C = +m[2];
          const line = at.filter((x) => x.line === L && a.groups[x.g].kind !== "brace" && a.groups[x.g].kind !== "frame");
          const hit = line.filter((x) => C >= x.col && C < x.end);
          for (const x of hit.length ? hit : tries < 2 ? line.filter((x) => a.groups[x.g].kind !== "step") : line) dropped.add(x.g);
        }
        if (dropped.size === before) for (const m of c.err.matchAll(/prog\.cpp:(\d+):/g)) a.groups.forEach((g, i) => { if (Math.abs(g.line - +m[1]) <= 1 && g.kind !== "brace") dropped.add(i); });
        if (dropped.size === before) break;
      }
      if (last) return { ...fail("compile", "The dry-run copy did not compile:\n" + cleanErr(last)), ...empty, fns, tries };
      const of = path.join(d, "out.txt"), tf = path.join(d, "trace.txt");
      const r = await sh(path.join(d, "prog.exe"), [], { cwd: d, env: { ...t.env, VZ_TRACE: tf, VZ_MAX: String(max), VZ_FOCUS: focus }, input: stdin, timeout: RUN_MS, outFile: of });
      const buf = fs.readFileSync(of);
      const events: TraceEvent[] = []; let capped = false;
      for (const l of (fs.existsSync(tf) ? fs.readFileSync(tf, "utf8") : "").split("\n")) {
        if (!l) continue;
        try { const e = JSON.parse(l) as TraceEvent; if (e.k === "cap") { capped = true; break; } events.push(e); } catch { /* a line cut short by a kill */ }
      }
      // positions are bytes; the page needs characters
      let b = 0, ch = 0;
      for (const e of events) { if (e.o > b) { ch += buf.subarray(b, e.o).toString("utf8").length; b = e.o; } e.o = ch; }
      return { ...finish(r, buf.subarray(0, 1_000_000).toString("utf8")), events, fns, index: a.index, capped, tries, lost: [...dropped].filter((g) => a.groups[g].kind !== "ret").length };
    } finally { drop(d); }
  });
  if (res.stage === "run" && !res.timedOut) { fs.mkdirSync(path.dirname(file), { recursive: true }); fs.writeFileSync(file, zlib.gzipSync(JSON.stringify(res))); }
  return res;
}
