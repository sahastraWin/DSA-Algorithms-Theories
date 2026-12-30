// Turns a recorded step into a sentence, and finds which cells the current line touches.
import { envOf, visible, type Step } from "./timeline.ts";
import { fmt, isMap, isObj, isPair, isPtr, isScalar, isSeq, num, same, type Val } from "./values.ts";

type Env = Map<string, Val>;
type R = { v: Val; } | null;
export type Touch = { name: string; idx: number[]; write: boolean };

const TOK = /\s*(->|::|<<|>>|<=|>=|==|!=|&&|\|\||\+\+|--|[A-Za-z_]\w*|0[xXbB][\da-fA-F]+[uUlL]*|\d+(?:\.\d+)?(?:[eE][+-]?\d+)?[uUlLfF]*|'(?:\\.|[^'])'|"(?:\\.|[^"])*"|[-+*/%&|^~!<>()[\].,?:={}])/y;
const toks = (s: string) => { const o: string[] = []; TOK.lastIndex = 0; for (;;) { const m = TOK.exec(s); if (!m) break; o.push(m[1]); } return o; };
const BIN: Record<string, number> = { "||": 1, "&&": 2, "|": 3, "^": 4, "&": 5, "==": 6, "!=": 6, "<": 7, ">": 7, "<=": 7, ">=": 7, "<<": 8, ">>": 8, "+": 9, "-": 9, "*": 10, "/": 10, "%": 10 };

/** Small evaluator for index expressions such as `arr[mid - 1]`. Anything it does not know gives null. */
class Eval {
  i = 0; touches: Touch[] = []; t: string[]; env: Env; heap: Record<string, Val>;
  constructor(t: string[], env: Env, heap: Record<string, Val>) { this.t = t; this.env = env; this.heap = heap; }
  peek() { return this.t[this.i]; }
  bin(min = 0): R {
    let l = this.un();
    for (;;) {
      const op = this.peek(), p = BIN[op]; if (!p || p <= min) return l;
      this.i++; const r = this.bin(p); const a = num(l?.v), b = num(r?.v);
      if (a === undefined || b === undefined) { l = null; continue; }
      const int = Number.isInteger(a) && Number.isInteger(b); let v: number | boolean;
      switch (op) { case "+": v = a + b; break; case "-": v = a - b; break; case "*": v = a * b; break; case "/": if (!b) return null; v = int ? Math.trunc(a / b) : a / b; break; case "%": if (!b) return null; v = a % b; break; case "<<": v = a * 2 ** b; break; case ">>": v = Math.floor(a / 2 ** b); break; case "&": v = Number(BigInt(Math.trunc(a)) & BigInt(Math.trunc(b))); break; case "|": v = Number(BigInt(Math.trunc(a)) | BigInt(Math.trunc(b))); break; case "^": v = Number(BigInt(Math.trunc(a)) ^ BigInt(Math.trunc(b))); break; case "==": v = a === b; break; case "!=": v = a !== b; break; case "<": v = a < b; break; case ">": v = a > b; break; case "<=": v = a <= b; break; case ">=": v = a >= b; break; case "&&": v = !!a && !!b; break; default: v = !!a || !!b; }
      l = { v };
    }
  }
  un(): R {
    const x = this.peek();
    if (x === "-" || x === "!" || x === "+" || x === "~") { this.i++; const r = this.un(), a = num(r?.v); return a === undefined ? null : { v: x === "-" ? -a : x === "!" ? !a : x === "~" ? ~a : a }; }
    if (x === "++" || x === "--") { this.i++; const r = this.un(), a = num(r?.v); return a === undefined ? null : { v: x === "++" ? a + 1 : a - 1 }; }
    if (x === "*") { this.i++; return this.un(); }
    if (x === "(" && /^(int|long|double|char|unsigned|size_t|ll)$/.test(this.t[this.i + 1] ?? "")) { let k = this.i + 1; while (/^(int|long|double|char|unsigned|size_t|ll)$/.test(this.t[k] ?? "")) k++; if (this.t[k] === ")") { this.i = k + 1; const r = this.un(); return r; } }
    return this.post(this.prim());
  }
  name = ""; idx: number[] = [];
  prim(): R {
    const x = this.t[this.i++]; if (x === undefined) return null;
    if (x === "(") { const r = this.bin(); if (this.peek() === ")") this.i++; return r; }
    if (/^\d/.test(x)) return { v: Number(x.replace(/[uUlLfF]+$/, "")) };
    if (x[0] === "'") return { v: { c: x.slice(1, -1).replace("\\0", "\0").replace("\\n", "\n") } };
    if (x === "true" || x === "false") return { v: x === "true" };
    if (x === "nullptr" || x === "NULL") return { v: null };
    if (/^[A-Za-z_]/.test(x)) {
      this.name = x; this.idx = [];
      if (this.env.has(x)) return { v: this.env.get(x)! };
      const th = this.env.get("this"); if (isObj(th)) { const f = th.f.find((q) => q[0] === x); if (f) return { v: f[1] }; }
    }
    return null;
  }
  post(r: R): R {
    let name = this.name, idx = this.idx;
    for (;;) {
      const x = this.peek();
      if (x === "[") {
        this.i++; const k = this.bin(); if (this.peek() === "]") this.i++;
        const n = num(k?.v);
        if (r && isMap(r.v) && k) { const e = r.v.m.find((q) => same(q[0], k.v) || (typeof k.v === "number" && num(q[0]) === k.v)); if (n !== undefined || typeof k.v === "string") this.touches.push({ name, idx: [e ? r.v.m.indexOf(e) : -1], write: false }); r = e ? { v: e[1] } : null; name = ""; continue; }
        if (n === undefined) { r = null; name = ""; continue; }
        idx = [...idx, n];
        if (name) this.touches.push({ name, idx, write: false });
        r = r && isSeq(r.v) ? (n in r.v.a ? { v: r.v.a[n] } : null) : r && typeof r.v === "string" ? (r.v[n] !== undefined ? { v: { c: r.v[n] } } : null) : null;
        continue;
      }
      if (x === "." || x === "->") {
        const f = this.t[this.i + 1]; this.i += 2;
        if (this.peek() === "(") {
          const from = this.i; const v = r?.v; this.args();
          const n = isSeq(v) ? v.n : isMap(v) ? v.n : typeof v === "string" ? v.length : undefined;
          if (f === "size" || f === "length") r = n === undefined ? null : { v: n };
          else if (f === "empty") r = n === undefined ? null : { v: n === 0 };
          else if (isSeq(v) && (f === "top" || f === "front" || f === "back")) r = v.a.length === v.n && v.n ? { v: v.t === "pq" || f === "front" ? v.a[0] : v.a[v.n - 1] } : null;
          else if (isSeq(v) && f === "at") { this.i = from + 1; const k = num(this.bin()?.v); if (this.peek() === ")") this.i++; r = k !== undefined && v.a[k] !== undefined ? { v: v.a[k] } : null; }
          else r = null;
          name = ""; continue;
        }
        let v = r?.v; if (isPtr(v)) v = this.heap[v.p]; 
        const q = isObj(v) ? v.f.find((q) => q[0] === f)?.[1] : isPair(v) ? v.a[f === "first" ? 0 : 1] : undefined;
        r = q === undefined ? null : { v: q }; name = ""; continue;
      }
      if (x === "(") { this.args(); r = null; name = ""; continue; }
      if (x === "++" || x === "--") { this.i++; continue; }
      return r;
    }
  }
  args() { let d = 0; do { const y = this.t[this.i++]; if (y === undefined) return; if (y === "(") d++; else if (y === ")") d--; else if (y === "[" ) { /* index inside a call */ const s = this.i - 2; if (/^[A-Za-z_]/.test(this.t[s] ?? "")) { this.i = s; const save = this.i; this.post(this.prim()); if (this.i <= save) this.i = save + 2; } } } while (d > 0); }
}

export function evalText(s: string, env: Env, heap: Record<string, Val>): Val | undefined { const e = new Eval(toks(s), env, heap); const r = e.bin(); return e.i >= e.t.length && r ? r.v : undefined; }

/** Cells such as arr[i-1] or dp[i][j] mentioned on a line, with their real indexes. */
export function touches(line: string, env: Env, heap: Record<string, Val>): Touch[] {
  const t = toks(line.replace(/\/\/.*$/, "")), out: Touch[] = [];
  for (let i = 0; i < t.length; i++) {
    if (!/^[A-Za-z_]/.test(t[i]) || t[i + 1] !== "[" || t[i - 1] === "." || t[i - 1] === "->") continue;
    const e = new Eval(t, env, heap); e.i = i; e.post(e.prim());
    const nx = t[e.i]; const write = nx === "=" || (/^[-+*/%&|^]$|^<<$|^>>$/.test(nx ?? "") && t[e.i + 1] === "=");
    // keep the longest index path of this name (dp[i][j], not dp[i])
    const own = e.touches.filter((q) => q.name === t[i]); const best = own.sort((a, b) => b.idx.length - a.idx.length)[0];
    if (best) out.push({ ...best, write });
    for (const q of e.touches) if (q.name !== t[i]) out.push(q);
  }
  const seen = new Set<string>(); return out.filter((q) => { const k = q.name + q.idx; if (seen.has(k)) return false; seen.add(k); return true; });
}

/** Text between the brackets of if/while/for on a line, across lines when needed. */
export function condText(lines: string[], line: number): { kw: string; text: string } | null {
  const src = lines.slice(line - 1, line + 5).join("\n").replace(/\/\/.*$/gm, "");
  const m = src.match(/\b(if|while|for)\s*(?:constexpr\s*)?\(/); if (!m) return null;
  let d = 0, k = m.index! + m[0].length - 1; const s = k + 1;
  for (; k < src.length; k++) { if (src[k] === "(") d++; else if (src[k] === ")" && --d === 0) break; }
  let text = src.slice(s, k);
  if (m[1] === "for") { let q = 0; const p: string[] = [""]; for (const c of text) { if ("([{".includes(c)) q++; if (")]}".includes(c)) q--; if (c === ";" && !q) p.push(""); else p[p.length - 1] += c; } text = p[1] ?? text; }
  return { kw: m[1], text: text.replace(/\s+/g, " ").trim() };
}

/** Replaces names and cells in an expression by their current values. */
export function substitute(expr: string, env: Env, heap: Record<string, Val>): string {
  let out = "", i = 0;
  const re = /[A-Za-z_]\w*/y;
  while (i < expr.length) {
    if (expr[i] === '"' || expr[i] === "'") { const e = expr.indexOf(expr[i], i + 1); if (e < 0) break; out += expr.slice(i, e + 1); i = e + 1; continue; }
    re.lastIndex = i; const m = re.exec(expr);
    if (!m) { out += expr[i++]; continue; }
    // longest suffix chain: a[i][j], v.size(), p->val
    let k = i + m[0].length, best = -1, bv: Val | undefined;
    const tryAt = (e: number) => { const v = evalText(expr.slice(i, e), env, heap); if (v !== undefined && (isScalar(v) || isPtr(v))) { best = e; bv = v; } };
    if (!/^(true|false|nullptr|NULL|int|long)$/.test(m[0])) tryAt(k);
    for (;;) {
      if (expr[k] === "[" || expr[k] === "(") { const cl = expr[k] === "[" ? "]" : ")", op = expr[k]; let d = 0, q = k; for (; q < expr.length; q++) { if (expr[q] === op) d++; else if (expr[q] === cl && --d === 0) break; } if (q >= expr.length) break; k = q + 1; tryAt(k); continue; }
      const f = expr.slice(k).match(/^(\.|->)\w+/); if (f) { k += f[0].length; tryAt(k); continue; }
      break;
    }
    if (best > 0) { out += isPtr(bv) ? nodeName(bv, heap) : fmt(bv); i = best; } else { out += m[0]; i += m[0].length; }
  }
  return out;
}

export type Say = { title: string; text: string; detail?: string; tone: "call" | "yes" | "no" | "change" | "ret" | "plain" };

function diff(name: string, a: Val | undefined, b: Val, fresh: boolean): string {
  if (fresh || a === undefined) return `${name} = ${fmt(b)}`;
  if (isSeq(a) && isSeq(b)) {
    if (b.n === a.n + 1 && ["stack", "queue", "deque", "vec", "list"].includes(b.t) && b.a.length === b.n) {
      if (same(b.a.at(-1), a.a[0]) && !same(b.a[0], a.a[0])) return `${name}: ${fmt(b.a[0])} added at the front`;
      return `${name}: ${b.t === "stack" ? "push" : "add"} ${fmt(b.a.at(-1))}`;
    }
    if (b.n === a.n + 1 && (b.t === "pq" || b.t === "set")) { const x = b.a.find((q) => !a.a.some((r) => same(q, r))); return `${name}: add ${x === undefined ? "a value" : fmt(x)}`; }
    if (b.n === a.n - 1) { const x = b.t === "queue" || b.t === "pq" ? a.a[0] : b.t === "set" ? a.a.find((q) => !b.a.some((r) => same(q, r))) : same(b.a[0], a.a[0]) || b.n === 0 ? a.a.at(-1) : a.a[0]; return `${name}: ${b.t === "stack" || b.t === "vec" ? "pop" : "remove"} ${fmt(x)}`; }
    if (a.n === b.n) {
      const at: number[] = []; for (let i = 0; i < b.a.length; i++) if (!same(a.a[i], b.a[i])) at.push(i);
      if (at.length === 2 && same(a.a[at[0]], b.a[at[1]]) && same(a.a[at[1]], b.a[at[0]])) return `${name}: swap positions ${at[0]} and ${at[1]} (${fmt(a.a[at[0]], true)} ↔ ${fmt(a.a[at[1]], true)})`;
      if (at.length && at.length <= 2) return at.map((i) => { const x = a.a[i], y = b.a[i]; return isSeq(x) && isSeq(y) ? diff(`${name}[${i}]`, x, y, false) : `${name}[${i}]: ${fmt(x, true)} → ${fmt(y, true)}`; }).join(", ");
      if (at.length) return `${name}: ${at.length} cells updated`;
    }
    return `${name} is now ${fmt(b)}`;
  }
  if (isMap(a) && isMap(b)) { const x = b.m.find(([k, v]) => { const o = a.m.find((q) => same(q[0], k)); return !o || !same(o[1], v); }); if (x) return `${name}[${fmt(x[0])}] = ${fmt(x[1])}`; return b.n < a.n ? `${name}: one key removed` : `${name} updated`; }
  if (isObj(a) && isObj(b)) { const c = b.f.filter(([k, v]) => !same(a.f.find((q) => q[0] === k)?.[1], v)); return c.slice(0, 3).map(([k, v]) => diff(`${name === "this" ? "" : name + "."}${k}`, a.f.find((q) => q[0] === k)?.[1], v, false)).join(", "); }
  if (isPtr(b) || isPtr(a)) return `${name} moves to ${isPtr(b) ? "another node" : fmt(b)}`;
  return `${name}: ${fmt(a)} → ${fmt(b)}`;
}

const nodeName = (v: Val, heap: Record<string, Val>) => { if (!isPtr(v)) return fmt(v); const o = heap[v.p]; const f = isObj(o) ? o.f.find((q) => isScalar(q[1]) && q[1] !== null) : undefined; return f ? `node ${fmt(f[1], true)}` : "a node"; };

export function explain(steps: Step[], i: number, lines: string[], out: string): Say {
  const s = steps[i], p = steps[i - 1]; const src = (lines[s.line - 1] ?? "").trim();
  const note = src.match(/\/\/\s*(.+)$/)?.[1];
  const printed = p && s.out > p.out ? out.slice(p.out, s.out) : "";
  if (s.kind === "call") { const f = s.frames.at(-1)!; return { tone: "call", title: `Call ${f.fn}()`, text: f.vars.filter((v) => v.name !== "this").length ? "with " + f.vars.filter((v) => v.name !== "this").map((v) => `${v.name} = ${nodeName(v.val, s.heap)}`).join(", ") : f.fn === "main" ? "The program starts here." : "with no arguments", detail: note }; }
  if (s.kind === "exit") { const c = s.ev.r as Val | undefined, f = s.ev.fn; return { tone: "ret", title: `${f}() is done`, text: c !== undefined ? `It gives back ${nodeName(c, s.heap)} to ${s.frames.length > 2 ? s.frames.at(-2)!.fn + "()" : "the system"}.` : s.frames.length > 2 ? `Control goes back to ${s.frames.at(-2)!.fn}().` : "The program ends." }; }
  if (s.kind === "crash") return { tone: "no", title: "The program stopped with an error", text: `It crashed after line ${s.line}. Check array indexes, null pointers and endless recursion.` };
  if (s.kind === "ret") return { tone: "ret", title: "Return", text: s.ev.r !== undefined ? `The answer of this call is ${nodeName(s.ev.r as Val, s.heap)}.` : "This call ends here.", detail: note };
  if (s.kind === "cond") {
    const c = condText(lines, s.line), r = !!s.ev.r; const env = envOf(s);
    const sub = c ? substitute(c.text, env, s.heap) : "";
    const loop = c?.kw === "for" || c?.kw === "while" || !c;
    return { tone: r ? "yes" : "no", title: c ? `Is ${c.text} ?` : "Check the loop condition", text: `${sub && sub !== c?.text ? sub + "  →  " : ""}${r ? "true" : "false"}. ${loop ? (r ? "The loop runs once more." : "The loop ends.") : r ? "Go inside the if." : "Skip the if."}`, detail: note };
  }
  const now = visible(s); const old = new Map((p ? p.frames.flatMap((f) => f.vars) : []).map((v) => [v.id, v.val]));
  const ch = now.filter((v) => s.changed.has(v.id));
  const parts: string[] = [];
  const it = ch.find((v) => v.name[0] === "#");
  for (const v of ch) if (v.name[0] !== "#") parts.push(isPtr(v.val) ? `${v.name} → ${nodeName(v.val, s.heap)}` : diff(v.name, old.get(v.id), v.val, !old.has(v.id)));
  if (s.heapChanged.size && p) for (const id of [...s.heapChanged].slice(0, 2)) { const a = p.heap[id], b = s.heap[id]; if (isObj(b)) { const nm = nodeName({ p: id }, s.heap); if (!a) { parts.push(`new ${nm} is created`); continue; } if (isObj(a)) for (const [k, v] of b.f) { const o = a.f.find((q) => q[0] === k)?.[1]; if (!same(o, v)) parts.push(isScalar(v) && v !== null ? diff(`${nm}.${k}`, o, v, false) : isSeq(v) || isMap(v) ? `${nm}: ${k} links change` : `${nm}: ${k} → ${nodeName(v, s.heap)}`); } } }
  if (printed.trim()) parts.push(`prints ${JSON.stringify(printed.trim().slice(0, 80))}`);
  const word = it ? `Next item of ${it.name.slice(1)}` : /^\s*(break|continue)\b/.test(src) ? (src.startsWith("break") ? "Leave the loop" : "Skip to the next round") : printed.trim() ? "Print" : ch.some((v) => !old.has(v.id)) ? "Create" : parts.length ? "Update" : "Run this line";
  return { tone: parts.length ? "change" : "plain", title: word, text: parts.length ? [...new Set(parts)].slice(0, 5).join("  ·  ") : note ? "" : "Nothing visible changes.", detail: note };
}
