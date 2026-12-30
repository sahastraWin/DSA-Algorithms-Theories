// Finds a C++17 compiler and prepares precompiled headers.
import { execFile, spawn } from "node:child_process";
import fs from "node:fs";
import os from "node:os";
import path from "node:path";
import { createHash } from "node:crypto";

export const ROOT = process.env.VZ_ROOT || /* turbopackIgnore: true */ process.cwd();
export const CACHE = path.join(ROOT, ".cache");
const win = process.platform === "win32";

export type Proc = { code: number | null; out: string; err: string; timedOut: boolean; ms: number };
export function sh(cmd: string, args: string[], o: { cwd?: string; env?: NodeJS.ProcessEnv; input?: string; timeout?: number; outFile?: string; max?: number } = {}): Promise<Proc> {
  return new Promise((res) => {
    const t = Date.now();
    const fd = o.outFile ? fs.openSync(o.outFile, "w") : -1;
    const p = spawn(cmd, args, { cwd: o.cwd, env: o.env, windowsHide: true, stdio: ["pipe", fd >= 0 ? fd : "pipe", "pipe"] });
    const max = o.max ?? 400_000;
    const out: Buffer[] = [], err: Buffer[] = []; let no = 0, ne = 0, timedOut = false;
    p.stdout?.on("data", (d: Buffer) => { if (no < max) out.push(d); no += d.length; if (no > max * 4) p.kill("SIGKILL"); });
    p.stderr!.on("data", (d: Buffer) => { if (ne < max) err.push(d); ne += d.length; });
    p.stdin!.on("error", () => {});
    p.stdin!.end(o.input ?? "");
    const tm = setTimeout(() => { timedOut = true; p.kill("SIGKILL"); }, o.timeout ?? 60_000);
    // a program that prints forever must not fill the disk
    const watch = fd >= 0 ? setInterval(() => { try { if (fs.fstatSync(fd).size > 20_000_000) { timedOut = true; p.kill("SIGKILL"); } } catch {} }, 200) : undefined;
    let done = false;
    const fin = (code: number | null, extra = "") => {
      if (done) return; done = true;
      clearTimeout(tm); clearInterval(watch); if (fd >= 0) fs.closeSync(fd);
      res({ code, out: Buffer.concat(out).toString("utf8"), err: Buffer.concat(err).toString("utf8") + extra, timedOut, ms: Date.now() - t });
    };
    p.on("error", (e) => fin(-1, String(e)));
    p.on("close", (c) => fin(c));
  });
}

function candidates(): string[] {
  const out: string[] = [];
  if (process.env.CXX) out.push(process.env.CXX);
  if (win) {
    const roots = ["C:/msys64/ucrt64/bin", "C:/msys64/mingw64/bin", "C:/mingw64/bin", "C:/TDM-GCC-64/bin", "C:/MinGW/bin"];
    for (const d of ["C", "D", "E"].flatMap((x) => [`${x}:/CLion`, `${x}:/Program Files/JetBrains`])) {
      try { for (const f of fs.readdirSync(d)) roots.push(`${d}/${f}/bin/mingw/bin`); } catch {}
    }
    for (const p of (process.env.PATH ?? "").split(";")) if (p) roots.push(p.replace(/\\/g, "/"));
    for (const r of roots) { const f = `${r}/g++.exe`; if (fs.existsSync(/* turbopackIgnore: true */ f)) out.push(f); }
  } else out.push("g++", "/opt/homebrew/bin/g++-14", "/opt/homebrew/bin/g++-13", "/usr/local/bin/g++-14", "/usr/local/bin/g++-13");
  return [...new Set(out)];
}

export type Tool = { cxx: string; version: string; env: NodeJS.ProcessEnv; inc: string; err?: undefined } | { err: string };
let tool: Promise<Tool> | undefined;

export function toolchain(): Promise<Tool> {
  return (tool ??= find().then((t) => { if (t.err !== undefined) tool = undefined; return t; }));
}

async function find(): Promise<Tool> {
  const got = await Promise.all(candidates().map((c) => new Promise<{ c: string; v: number; full: string } | null>((r) => execFile(c, ["-dumpfullversion", "-dumpversion"], { windowsHide: true }, (e, so) => r(e ? null : { c, v: parseInt(so), full: so.trim() })))));
  const best = got.filter((x) => x && x.v >= 8).sort((a, b) => b!.v - a!.v)[0];
  if (!best) return { err: "No C++17 compiler found. Install GCC 8 or newer (for example MSYS2 MinGW-w64), or set the CXX environment variable to your g++." };
  const env: NodeJS.ProcessEnv = { ...process.env };
  if (win) { const key = Object.keys(env).find((k) => k.toLowerCase() === "path") ?? "PATH"; env[key] = path.dirname(best.c) + ";C:\\Windows\\System32;C:\\Windows"; }
  const src = path.join(ROOT, "tracer", "vz.hpp");
  const hash = createHash("sha1").update(fs.readFileSync(src)).update(best.full + best.c).digest("hex").slice(0, 10);
  const inc = path.join(CACHE, "inc-" + hash);
  if (!fs.existsSync(path.join(inc, "ok"))) {
    fs.mkdirSync(path.join(inc, "bits"), { recursive: true });
    fs.copyFileSync(src, path.join(inc, "vz.hpp"));
    fs.writeFileSync(path.join(inc, "all.hpp"), "#include <bits/stdc++.h>\n");
    const r = await Promise.all([
      sh(best.c, [...FLAGS, "-x", "c++-header", "vz.hpp", "-o", "vz.hpp.gch"], { cwd: inc, env }),
      sh(best.c, [...FLAGS, "-x", "c++-header", "all.hpp", "-o", "bits/stdc++.h.gch"], { cwd: inc, env }),
    ]);
    const bad = r.find((x) => x.code !== 0);
    if (bad) return { err: "The compiler could not build the headers:\n" + bad.err.slice(0, 3000) };
    fs.writeFileSync(path.join(inc, "ok"), "");
  }
  return { cxx: best.c, version: best.full, env, inc };
}

export const FLAGS = ["-std=c++17", "-O0", "-w", "-fmax-errors=60", "-fdiagnostics-color=never"];
export const LINK = win ? ["-static", "-Wl,--stack,67108864"] : [];

// compile and run jobs at the same time; each compile maps about 200 MB of headers
const MAX = Math.max(2, Math.min(6, Math.floor(os.cpus().length / 2), Math.floor(os.totalmem() / 3e9)));
let running = 0; const wait: (() => void)[] = [];
export async function slot<T>(f: () => Promise<T>): Promise<T> {
  if (running >= MAX) await new Promise<void>((r) => wait.push(r)); else running++;
  try { return await f(); } finally { const n = wait.shift(); if (n) n(); else running--; }
}
