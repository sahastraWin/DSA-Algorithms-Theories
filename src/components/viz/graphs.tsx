"use client";
import { AnimatePresence, motion } from "motion/react";
import { useMemo } from "react";
import { cn } from "@/lib/utils";
import { fmt, isMap, isObj, isPair, isPtr, isScalar, isSeq, num, type Seq, type Val } from "@/lib/values";
import { ptrColor, spring } from "./parts";

type Edge = { a: number; b: number; w?: string };
type P = { x: number; y: number };

export function adjacency(v: Seq): { n: number; edges: Edge[]; directed: boolean } | null {
  const lists = v.a; const edges: Edge[] = []; let top = -1;
  if (!lists.length) return null;
  const matrix = lists.length > 1 && lists.every((r) => isSeq(r) && r.n === lists.length && r.a.every((x) => typeof x === "number" || typeof x === "boolean"));
  const zero = matrix && lists.every((r, i) => { const d = (r as Seq).a[i]; return d === 0 || d === false; });
  for (let i = 0; i < lists.length; i++) {
    const r = lists[i]; if (!isSeq(r)) return null;
    if (matrix && zero) { r.a.forEach((x, j) => { const w = num(x)!; if (w && Math.abs(w) < 1e8 && i !== j) edges.push({ a: i, b: j, w: w === 1 ? undefined : fmt(x, true) }); }); top = lists.length - 1; continue; }
    if (matrix) return null;
    for (const x of r.a) {
      const to = isPair(x) ? num(x.a[0]) : isObj(x) ? num((x.f.find(([k]) => /^(to|v|node|dest)$/.test(k)) ?? x.f[0])?.[1]) : num(x);
      if (to === undefined || !Number.isInteger(to) || to < 0 || to >= v.n) return null;
      const w = isPair(x) ? fmt(x.a[1], true) : isObj(x) ? (() => { const q = x.f.find(([k]) => /^(w|wt|weight|cost|cap|c)$/.test(k)); return q ? fmt(q[1], true) : undefined; })() : undefined;
      edges.push({ a: i, b: to, w }); top = Math.max(top, i, to);
    }
  }
  if (!edges.length) return null;
  const has = new Set(edges.map((e) => `${e.a},${e.b}`)); const directed = !edges.every((e) => has.has(`${e.b},${e.a}`));
  return { n: top + 1, edges: directed ? edges : edges.filter((e) => e.a <= e.b), directed };
}

function layout(n: number, edges: Edge[], directed: boolean): P[] {
  const nb: number[][] = Array.from({ length: n }, () => []); const kids: number[][] = Array.from({ length: n }, () => []); const indeg = Array(n).fill(0);
  for (const e of edges) { nb[e.a].push(e.b); nb[e.b].push(e.a); kids[e.a].push(e.b); indeg[e.b]++; }
  const start = edges.length ? Math.min(...edges.flatMap((e) => [e.a, e.b])) : 0;
  const nodes = Array.from({ length: n }, (_, i) => i).filter((i) => nb[i].length);
  const root = directed ? nodes.find((i) => !indeg[i]) ?? start : start;
  const seen = new Set([root]); const lv: number[][] = [[root]];
  for (;;) { const nx: number[] = []; for (const u of lv.at(-1)!) for (const w of nb[u]) if (!seen.has(w)) { seen.add(w); nx.push(w); } if (!nx.length) break; lv.push(nx); }
  const uniq = new Set(edges.map((e) => [Math.min(e.a, e.b), Math.max(e.a, e.b)].join())).size;
  const pos: P[] = Array.from({ length: n }, () => ({ x: 0, y: 0 }));
  if (uniq === nodes.length - 1 && seen.size === nodes.length) { // a tree: draw it as one
    let x = 0; const done = new Set<number>();
    const go = (u: number, d: number): number => { done.add(u); const c = nb[u].filter((w) => !done.has(w)); c.forEach((w) => done.add(w)); const xs = c.map((w) => go(w, d + 1)); const X = xs.length ? (xs[0] + xs.at(-1)!) / 2 : x++; pos[u] = { x: X * 62, y: d * 66 }; return X; };
    go(root, 0); return pos;
  }
  // a fixed-seed force layout, so the picture never jumps between steps
  const R = 60 + n * 17; for (let i = 0; i < n; i++) pos[i] = { x: Math.cos((i / n) * 6.283 - 1.57) * R, y: Math.sin((i / n) * 6.283 - 1.57) * R * 0.75 };
  for (let it = 0; it < 260; it++) {
    const f = pos.map(() => ({ x: 0, y: 0 })), T = 14 * (1 - it / 260);
    for (let i = 0; i < n; i++) for (let j = i + 1; j < n; j++) { const dx = pos[i].x - pos[j].x, dy = pos[i].y - pos[j].y, d2 = Math.max(60, dx * dx + dy * dy), k = 7800 / d2, d = Math.sqrt(d2); f[i].x += (dx / d) * k; f[i].y += (dy / d) * k; f[j].x -= (dx / d) * k; f[j].y -= (dy / d) * k; }
    for (const e of edges) { const dx = pos[e.a].x - pos[e.b].x, dy = pos[e.a].y - pos[e.b].y, d = Math.max(1, Math.hypot(dx, dy)), k = (d - 105) * 0.05; f[e.a].x -= (dx / d) * k; f[e.a].y -= (dy / d) * k; f[e.b].x += (dx / d) * k; f[e.b].y += (dy / d) * k; }
    for (let i = 0; i < n; i++) { const m = Math.max(1, Math.hypot(f[i].x, f[i].y)); pos[i].x += (f[i].x / m) * Math.min(m, T); pos[i].y += (f[i].y / m) * Math.min(m, T) - pos[i].y * 0.002; }
  }
  return pos;
}

export type NodeInfo = { badge?: string; done?: boolean; wait?: boolean };
export function GraphView({ v, at, info }: { v: Seq; at: { name: string; i: number }[]; info: (i: number) => NodeInfo }) {
  const key = JSON.stringify(v.a);
  const g = useMemo(() => adjacency(v), [key]); // eslint-disable-line react-hooks/exhaustive-deps
  const pos = useMemo(() => (g && g.n <= 40 ? layout(g.n, g.edges, g.directed) : null), [g]);
  if (!g || !pos) return null;
  const on = new Set(g.edges.flatMap((e) => [e.a, e.b])); const nodes = pos.map((_, i) => i).filter((i) => on.has(i));
  const xs = nodes.map((i) => pos[i].x), ys = nodes.map((i) => pos[i].y); const x0 = Math.min(...xs) - 34, y0 = Math.min(...ys) - 36, w = Math.max(...xs) - x0 + 34, h = Math.max(...ys) - y0 + 38;
  const cur = new Map<number, string[]>(); for (const p of at) cur.set(p.i, [...(cur.get(p.i) ?? []), p.name]);
  const hotEdge = (e: Edge) => at.length > 1 && cur.has(e.a) && cur.has(e.b);
  return (
    <svg viewBox={`${x0} ${y0} ${w} ${h}`} className="mx-auto w-full" style={{ maxWidth: w * 1.3, maxHeight: 360 }}>
      <defs><marker id="arr" viewBox="0 0 8 8" refX="7" refY="4" markerWidth="7" markerHeight="7" orient="auto"><path d="M0,0 L8,4 L0,8 z" className="fill-muted-foreground" /></marker></defs>
      {g.edges.map((e, k) => {
        const a = pos[e.a], b = pos[e.b], d = Math.max(1, Math.hypot(b.x - a.x, b.y - a.y)), ux = (b.x - a.x) / d, uy = (b.y - a.y) / d, two = g.directed && g.edges.some((q) => q.a === e.b && q.b === e.a), o = two ? 5 : 0;
        const hot = hotEdge(e);
        return (
          <g key={k}>
            <motion.line x1={a.x + ux * 18 - uy * o} y1={a.y + uy * 18 + ux * o} x2={b.x - ux * 19 - uy * o} y2={b.y - uy * 19 + ux * o} markerEnd={g.directed ? "url(#arr)" : undefined} className={cn("transition-colors", hot ? "stroke-(--acc)" : "stroke-border")} strokeWidth={hot ? 3 : 1.6} />
            {e.w !== undefined && <text x={(a.x + b.x) / 2 - uy * (9 + o)} y={(a.y + b.y) / 2 + ux * (9 + o) + 3} textAnchor="middle" fontSize={10} className="fill-muted-foreground font-mono">{e.w}</text>}
          </g>
        );
      })}
      {nodes.map((i) => {
        const p = pos[i], c = cur.get(i), f = info(i);
        return (
          <g key={i} transform={`translate(${p.x},${p.y})`}>
            {c && <motion.circle initial={{ r: 14, opacity: 0.9 }} animate={{ r: 27, opacity: 0 }} transition={{ repeat: Infinity, duration: 1.3 }} fill="none" stroke={ptrColor(c[0])} strokeWidth={2} />}
            <circle r={17} strokeWidth={c ? 2.6 : 1.6} style={c ? { stroke: ptrColor(c[0]) } : undefined} className={cn("transition-colors duration-300", f.done ? "fill-done/30 stroke-done" : f.wait ? "fill-write/25 stroke-write" : "fill-card stroke-muted-foreground/60")} />
            <text textAnchor="middle" y={4.5} fontSize={13} className="fill-foreground font-mono font-semibold">{i}</text>
            {f.badge && <text textAnchor="middle" y={31} fontSize={9.5} className="fill-done font-mono font-semibold">{f.badge}</text>}
            {c && <text textAnchor="middle" y={-22} fontSize={10.5} fontWeight={700} fill={ptrColor(c[0])}>{c.join(" ")}</text>}
          </g>
        );
      })}
    </svg>
  );
}

// ---------- linked nodes: lists, trees and tries ----------
const BACK = /^(prev|parent|par|p|fail|link|suf|suffix|suffixlink|dict|out|output|up|back|root|child_back)$/i;
type Link = { to: number; label: string; back: boolean };
function links(o: Val | undefined): Link[] {
  const out: Link[] = []; if (!isObj(o)) return out;
  for (const [k, v] of o.f) {
    const back = BACK.test(k);
    if (isPtr(v) && v.p) out.push({ to: v.p, label: k, back });
    else if (isSeq(v)) v.a.forEach((x, i) => { if (isPtr(x) && x.p) out.push({ to: x.p, label: v.n === 26 ? String.fromCharCode(97 + i) : String(i), back }); });
    else if (isMap(v)) for (const [a, b] of v.m) if (isPtr(b) && b.p) out.push({ to: b.p, label: fmt(a, true), back });
  }
  return out;
}
export const nodeText = (o: Val | undefined) => {
  if (!isObj(o)) return { main: "?", rest: "" };
  const f = o.f.filter(([k, v]) => (isScalar(v) && v !== null || isPair(v)) && !/^(left|right|next|prev|parent)$/.test(k));
  const i = Math.max(0, f.findIndex(([k]) => /^(val|value|data|key|x|ch|c|sum|id|freq|name)$/i.test(k)));
  const flag = f[i] && typeof f[i][1] === "boolean"; // a trie node has no value of its own, only an end-of-word mark
  const main = !f[i] ? "•" : flag ? (f[i][1] ? "✓" : "") : fmt(f[i][1], true);
  return { main: main.length > 9 ? main.slice(0, 8) + "…" : main, rest: f.filter((_, j) => j !== i).slice(0, 3).map(([k, v]) => `${k.length > 9 ? k.slice(0, 8) + "…" : k}:${typeof v === "boolean" ? (v ? "✓" : "✗") : fmt(v, true)}`).join(" ") };
};

export function NodesView({ heap, vars, changed }: { heap: Record<string, Val>; vars: { name: string; p: number }[]; changed: Set<number> }) {
  const m = useMemo(() => {
    // everything reachable from the visible variables
    const seen = new Set<number>(), q = vars.map((v) => v.p).filter((p) => p && heap[p]); q.forEach((x) => seen.add(x));
    for (let i = 0; i < q.length && seen.size < 80; i++) for (const l of links(heap[q[i]])) if (!seen.has(l.to) && heap[l.to]) { seen.add(l.to); q.push(l.to); }
    const ids = [...seen]; const L = new Map(ids.map((i) => [i, links(heap[i]).filter((l) => seen.has(l.to))]));
    const into = new Set<number>(); for (const i of ids) for (const l of L.get(i)!) if (!l.back && l.to !== i) into.add(l.to);
    const pos = new Map<number, P>(), done = new Set<number>();
    const list = ids.every((i) => L.get(i)!.filter((l) => !l.back).length <= 1) && ids.every((i) => { const o = heap[i]; return !isObj(o) || !o.f.some(([k]) => /^(left|right|child|children|l|r)$/i.test(k)); });
    const roots = [...ids.filter((i) => !into.has(i)), ...ids]; let row = 0, x = 0;
    if (list) for (const r of roots) { if (done.has(r)) continue; let c: number | undefined = r, k = 0; while (c !== undefined && !done.has(c)) { done.add(c); pos.set(c, { x: (k % 9) * 96, y: row * 92 + Math.floor(k / 9) * 84 }); k++; c = L.get(c)!.find((l) => !l.back)?.to; } row += 1 + Math.floor((k - 1) / 9); }
    else {
      const go = (u: number, d: number): number => {
        done.add(u); const o = heap[u]; const bin = isObj(o) && o.f.some(([k]) => /^(left|l|lc)$/i.test(k)) && o.f.some(([k]) => /^(right|r|rc)$/i.test(k));
        const kids = L.get(u)!.filter((l) => !l.back && !done.has(l.to)); const uq = kids.filter((l, i) => kids.findIndex((q) => q.to === l.to) === i); uq.forEach((l) => done.add(l.to));
        let X: number;
        if (!uq.length) X = x++;
        else if (bin && uq.length === 1) { const left = /^l/i.test(uq[0].label); if (!left) { X = x + 0; x += 0.55; const c = go(uq[0].to, d + 1); X = Math.min(X, c - 0.55); } else { const c = go(uq[0].to, d + 1); X = c + 0.55; x = Math.max(x, X + 0.6); } }
        else { const xs = uq.map((l) => go(l.to, d + 1)); X = (xs[0] + xs.at(-1)!) / 2; }
        pos.set(u, { x: X * 58, y: d * 66 }); return X;
      };
      for (const r of roots) if (!done.has(r)) { go(r, 0); x += 0.6; }
    }
    return { ids, L, pos, list, into };
  }, [heap, vars]);
  if (!m.ids.length) return null;
  const P = [...m.pos.values()], side = 40, x0 = Math.min(...P.map((p) => p.x)) - side, y0 = Math.min(...P.map((p) => p.y)) - 48, w = Math.max(...P.map((p) => p.x)) - x0 + side, h = Math.max(...P.map((p) => p.y)) - y0 + 50;
  const by = new Map<number, string[]>(); for (const v of vars) if (v.p && v.name) by.set(v.p, [...(by.get(v.p) ?? []), v.name]);
  return (
    <svg viewBox={`${x0} ${y0} ${w} ${h}`} className="mx-auto w-full" style={{ maxWidth: w * 1.3, maxHeight: 420 }}>
      <defs><marker id="arn" viewBox="0 0 8 8" refX="7" refY="4" markerWidth="7" markerHeight="7" orient="auto"><path d="M0,0 L8,4 L0,8 z" className="fill-muted-foreground" /></marker></defs>
      {m.ids.flatMap((i) => m.L.get(i)!.map((l, k) => {
        const a = m.pos.get(i)!, b = m.pos.get(l.to)!, d = Math.max(1, Math.hypot(b.x - a.x, b.y - a.y)), ux = (b.x - a.x) / d, uy = (b.y - a.y) / d;
        const far = m.list && !l.back && (b.x <= a.x || b.y !== a.y), bend = l.back ? 13 : far ? 40 : 0, r = m.list ? 24 : 18;
        const mx = (a.x + b.x) / 2 - uy * bend * 2, my = (a.y + b.y) / 2 + ux * bend * 2;
        if (l.to === i) return null;
        return (
          <g key={`${i}-${l.label}-${k}`}>
            <motion.path initial={{ pathLength: 0, opacity: 0 }} animate={{ pathLength: 1, opacity: l.back ? 0.45 : 1, d: bend ? `M${a.x + ux * r},${a.y + uy * r} Q${mx},${my} ${b.x - ux * r},${b.y - uy * r}` : `M${a.x + ux * r},${a.y + uy * r} L${b.x - ux * (r + 1)},${b.y - uy * (r + 1)}` }} transition={{ duration: 0.35 }} fill="none" strokeDasharray={l.back ? "3 3" : undefined} className="stroke-muted-foreground" strokeWidth={1.5} markerEnd="url(#arn)" />
            {!/^(left|right|next|prev|parent|l|r)$/i.test(l.label) && !l.back && <text x={(a.x + b.x) / 2 + 7} y={(a.y + b.y) / 2 + 2} fontSize={11} fontWeight={700} className="fill-(--acc) font-mono">{l.label}</text>}
          </g>
        );
      }))}
      <AnimatePresence>
        {m.ids.map((i) => {
          const p = m.pos.get(i)!, t = nodeText(heap[i]), c = by.get(i), hot = changed.has(i);
          return (
            <motion.g key={i} initial={{ x: p.x, y: p.y - 22, opacity: 0, scale: 0.6 }} animate={{ x: p.x, y: p.y, opacity: 1, scale: 1 }} exit={{ opacity: 0, scale: 0.3 }} transition={spring}>
              {m.list ? <rect x={-24} y={-17} width={48} height={34} rx={9} className={cn("transition-colors", hot ? "fill-done/30 stroke-done" : "fill-card stroke-muted-foreground/60")} strokeWidth={1.6} style={c ? { stroke: ptrColor(c[0]), strokeWidth: 2.4 } : undefined} />
                : <circle r={17} className={cn("transition-colors", hot ? "fill-done/30 stroke-done" : "fill-card stroke-muted-foreground/60")} strokeWidth={1.6} style={c ? { stroke: ptrColor(c[0]), strokeWidth: 2.6 } : undefined} />}
              <text textAnchor="middle" y={4.5} fontSize={t.main.length > 4 ? 9 : 13} className="fill-foreground font-mono font-semibold">{t.main}</text>
              {t.rest && <text textAnchor="middle" y={29} fontSize={7.5} className="fill-muted-foreground font-mono">{t.rest}</text>}
              {c && <text textAnchor="middle" y={m.list || !m.into.has(i) ? -23 : t.rest ? 41 : 31} paintOrder="stroke" stroke="var(--card)" strokeWidth={4} fontSize={10.5} fontWeight={700} fill={ptrColor(c[0])}>{c.slice(0, 3).join(", ")}</text>}
            </motion.g>
          );
        })}
      </AnimatePresence>
    </svg>
  );
}
