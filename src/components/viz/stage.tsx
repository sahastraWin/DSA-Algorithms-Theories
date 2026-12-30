"use client";
import { AnimatePresence, motion } from "motion/react";
import { useMemo, type ReactNode } from "react";
import { cn } from "@/lib/utils";
import { touches } from "@/lib/explain";
import { envOf, visible, type Step } from "@/lib/timeline";
import { fmt, isBits, isMap, isObj, isPair, isPtr, isScalar, isSeq, num, same, type Seq, type Val } from "@/lib/values";
import { adjacency, GraphView, NodesView, nodeText } from "./graphs";
import { ArrayView, BitsView, HeapView, MapView, MatrixView, QueueView, RecordsView, Scalars, SetView, StackView, spring, type Mark, type Pointer } from "./parts";

const NODE_VAR = /^(u|v|node|cur|curr|src|source|start|root|neighbor|neighbour|nei|nbr|nb|next|nxt|to|x|city|child|from|vertex|s|dest|dst|target)$/;
const PAIR_IDX: Record<string, string[]> = { mid: ["lo", "hi", "low", "high", "l", "r", "left", "right", "start", "end", "beg"], m: ["lo", "hi", "l", "r"] };
const HEAPY = /heap|^pq$|^mh$/i, SEG = /^(seg|tree|segtree|st|t|lazy|bit_?tree)$/i, GRAPHY = /adj|graph|^g$|^gr$|children|^tree$|^edges?$|^dag$|^rev/i;

type Item = { key: string; name: string; v: Val; prev?: Val; hot: boolean };

function kindName(v: Val): string {
  if (typeof v === "string") return "string";
  if (isSeq(v)) return { vec: "vector", arr: "array", deque: "deque", list: "list", stack: "stack", queue: "queue", pq: "priority queue", set: "set", ref: "value" }[v.t] + (v.t === "ref" ? "" : ` · ${v.n}`);
  if (isMap(v)) return `map · ${v.n}`;
  return "";
}

export function Panel({ title, tag, hot, children }: { title: string; tag?: string; hot?: boolean; children: ReactNode }) {
  return (
    <motion.section layout="position" initial={{ opacity: 0, y: 12 }} animate={{ opacity: 1, y: 0 }} exit={{ opacity: 0, scale: 0.97 }} transition={spring}
      className={cn("relative min-w-0 rounded-2xl border bg-card/40 p-3 transition-colors duration-300", hot && "border-(--acc)/60")}>
      <h3 className="mb-2 flex items-baseline gap-2 font-mono text-sm font-semibold">{title}{tag && <span className="font-sans text-[11px] font-normal text-muted-foreground">{tag}</span>}</h3>
      {children}
    </motion.section>
  );
}

export function Stage({ steps, i, lines, index, bits }: { steps: Step[]; i: number; lines: string[]; index: Record<string, string[]>; bits: boolean }) {
  const s = steps[i], p = steps[i - 1];
  const m = useMemo(() => {
    const vars = visible(s); const old = new Map((p ? p.frames.flatMap((f) => f.vars) : []).map((v) => [v.id, v.val]));
    const items: Item[] = [];
    const push = (key: string, name: string, v: Val, prev: Val | undefined, hot: boolean, d: number) => {
      if (isSeq(v) && v.t === "ref") return push(key, name, v.a[0], isSeq(prev) ? prev.a[0] : undefined, hot, d);
      if (isObj(v) && d < 3) { const o = isObj(prev) ? prev.f : []; for (const [k, x] of v.f) { const q = o.find((z) => z[0] === k)?.[1]; push(`${key}.${k}`, name === "this" ? k : `${name}.${k}`, x, q, hot && !same(x, q), d + 1); } return; }
      items.push({ key, name, v, prev, hot });
    };
    for (const v of vars) if (v.name[0] !== "#") push(v.name, v.name, v.val, old.get(v.id), s.changed.has(v.id), 0);
    const line = lines[s.line - 1] ?? "";
    // reads use the values from before the line ran
    const T = s.kind === "exit" || s.kind === "call" ? [] : touches(line, s.kind === "cond" || s.kind === "ret" || !p ? envOf(s) : new Map([...envOf(s), ...envOf(p)]), s.heap);
    const iters = vars.filter((v) => v.name[0] === "#").map((v) => ({ of: v.name.slice(1), i: num(v.val) ?? -1 }));
    return { vars, items, T, iters };
  }, [s, p, lines]);

  const base = (name: string) => name.split(".").at(-1)!;
  const marksOf = (name: string): Mark[] => m.T.filter((t) => t.name === base(name) || t.name === name);
  const ints = new Map(m.items.filter((x) => typeof x.v === "number" && Number.isInteger(x.v)).map((x) => [x.name, x.v as number]));
  const ptrs = (name: string, n: number, dim = 0): Pointer[] => {
    const names = new Set(index[dim ? `${base(name)}/${dim}` : base(name)] ?? []);
    for (const q of [...names]) for (const r of PAIR_IDX[q] ?? []) names.add(r);
    const out: Pointer[] = []; for (const q of names) { const x = ints.get(q); if (x !== undefined && x >= 0 && x < n) out.push({ name: q, i: x }); }
    if (!dim) for (const t of m.iters) if (t.of === base(name) && t.i >= 0) out.push({ name: "●", i: t.i });
    return out;
  };
  const label = (v: Val): string => (isPtr(v) ? (v.p ? nodeText(s.heap[v.p]).main : "?") : isPair(v) ? v.a.map(label).join(", ") : fmt(v, true));

  const scalars = m.items.filter((x) => isScalar(x.v) && !(typeof x.v === "string" && (index[base(x.name)] || marksOf(x.name).length)) && !isBits(x.v));
  const pointerVars = m.vars.filter((v) => isPtr(v.val)).map((v) => ({ name: v.name, p: (v.val as { p: number }).p }));
  const inner = m.items.filter((x) => isPtr(x.v) && x.name.includes(".") || (isPtr(x.v) && !pointerVars.some((q) => q.name === x.name))).map((x) => ({ name: x.name, p: (x.v as { p: number }).p }));
  // arrays of node pointers (tries, Huffman heaps) also keep their nodes on screen
  const held = m.items.flatMap((x) => (isSeq(x.v) ? x.v.a.filter((q) => isPtr(q) && q.p).slice(0, 20).map((q) => ({ name: "", p: (q as { p: number }).p })) : []));
  // callers keep the rest of the structure on screen while a call works on one part of it
  const callers = s.frames.slice(1, -1).flatMap((f) => f.vars.filter((v) => isPtr(v.val) && v.val.p).map((v) => ({ name: "", p: (v.val as { p: number }).p })));
  const ptrList = [...pointerVars, ...inner].filter((x) => x.p); const nodeVars = [...callers, ...ptrList, ...held];
  const rootKey = JSON.stringify(nodeVars);
  const roots = useMemo(() => JSON.parse(rootKey) as { name: string; p: number }[], [rootKey]);
  const showNodes = roots.some((r) => { const o = s.heap[r.p]; return isObj(o); });

  const views: { key: string; w: number; hot: boolean; el: ReactNode }[] = [];
  const add = (x: Item, w: number, el: ReactNode, tag = kindName(x.v)) => views.push({ key: x.key, w, hot: x.hot, el: <Panel key={x.key} title={x.name} tag={tag} hot={x.hot}>{el}</Panel> });

  for (const x of m.items) {
    const v = x.v, marks = marksOf(x.name);
    if (isBits(v)) { add(x, 1, <ArrayView v={v.b} prev={isBits(x.prev) ? x.prev.b : undefined} />, `bitset · highest bit first`); continue; }
    if (typeof v === "string") { if ((index[base(x.name)] || marks.length) && v.length) add(x, 1, <ArrayView v={v} prev={x.prev} marks={marks} pointers={ptrs(x.name, v.length + 1)} />); continue; }
    if (isMap(v)) { add(x, 1, <MapView v={v} prev={x.prev} marks={marks} name={label} />); continue; }
    if (isPair(v)) { scalars.push(x); continue; }
    if (!isSeq(v)) continue;
    const el = v.a[0];
    if (v.t === "stack") { add(x, 1, <StackView v={v} name={label} />); continue; }
    if (v.t === "queue") { add(x, 1, <QueueView v={v} name={label} />); continue; }
    if (v.t === "pq") { const flat: Seq = { ...v, t: "arr", a: v.a.map((q) => (isScalar(q) ? q : { n: label(q) })) }; add(x, 1, <HeapView v={flat} prev={isSeq(x.prev) ? { ...x.prev, t: "arr", a: x.prev.a.map((q) => (isScalar(q) ? q : { n: label(q) })) } : undefined} />, `priority queue · ${v.n} · top at the root`); continue; }
    if (v.t === "set" || v.t === "list") { add(x, 1, <SetView v={v} name={label} />); continue; }
    if (isSeq(el) || typeof el === "string") {
      const deep = isSeq(el) && isSeq(el.a[0]);
      if (deep) { // 3-D table: show the slice in use
        const k = marks[0]?.idx[0] ?? ptrs(x.name, v.a.length)[0]?.i ?? 0; const sl = v.a[Math.min(k, v.a.length - 1)], ps = isSeq(x.prev) ? x.prev.a[Math.min(k, v.a.length - 1)] : undefined;
        add(x, 2, <MatrixView v={sl} prev={ps} marks={marks.filter((q) => q.idx[0] === k).map((q) => ({ ...q, idx: q.idx.slice(1) }))} pointers={ptrs(x.name, 1e9, 1)} cols={ptrs(x.name, 1e9, 2)} />, `slice [${k}] of ${v.n}`); continue;
      }
      const g = (GRAPHY.test(base(x.name)) || (v.a.some((r) => isSeq(r) && r.a.some(isPair)) && !/dp|memo/i.test(x.name))) && !HEAPY.test(x.name) ? adjacency(v) : null;
      if (g && g.n <= 40) {
        const same_ = m.items.filter((q) => q !== x && isSeq(q.v) && q.v.n >= g.n && q.v.n <= Math.max(v.n + 2, g.n + 2) && q.v.a.every((z) => isScalar(z))) as (Item & { v: Seq })[];
        const vis = same_.find((q) => /^(vis|visited|seen|used|done|inmst|intree|processed|removed)/i.test(base(q.name))), dist = same_.find((q) => /^(dist|distance|d|level|depth|color|colour|indeg|indegree|in_?degree|key|disc|comp|size|sz|parent|par)$/i.test(base(q.name)));
        const wait = new Set(m.items.flatMap((q) => (isSeq(q.v) && ["queue", "pq", "stack", "deque"].includes(q.v.t) ? q.v.a.map((z) => num(isPair(z) ? z.a[z.a.length - 1] : z) ?? -1) : [])));
        const at = [...ints].filter(([k, n]) => NODE_VAR.test(k) && n >= 0 && n < g.n).map(([name, i]) => ({ name, i }));
        add(x, 2, <GraphView v={v} at={at} info={(k) => ({ done: vis ? !!num(vis.v.a[k]) : false, wait: wait.has(k), badge: dist && dist.v.a[k] !== undefined ? `${base(dist.name)}=${fmt(dist.v.a[k], true)}` : undefined })} />, `graph · ${g.edges.length} edges${g.directed ? " · directed" : ""}`);
        continue;
      }
      if (isSeq(el) && el.a.length && !isScalar(el.a[0]) || v.a.every((r) => isSeq(r) && !r.a.length)) { if (v.a.some((r) => isSeq(r) && r.a.length)) add(x, 2, <RecordsView v={{ ...v, a: v.a.map((r) => ({ t: "pair", a: isSeq(r) ? r.a.map((q) => ({ n: label(q) })) : [r] })) }} />); else add(x, 1, <span className="text-xs text-muted-foreground">{v.n} empty lists</span>); continue; }
      add(x, 2, <MatrixView v={v} prev={x.prev} marks={marks} pointers={ptrs(x.name, 1e9)} cols={ptrs(x.name, 1e9, 1)} />, `${v.n} rows`);
      continue;
    }
    if (el !== undefined && isPtr(el) || v.a.some(isPtr)) { add(x, 1, <ArrayView v={{ ...v, a: v.a.map((q) => (q === null ? null : { n: label(q) })) }} marks={marks} pointers={ptrs(x.name, v.n)} />, `${kindName(v)} of nodes`); continue; }
    if (isPair(el) || isObj(el)) { add(x, 1, <RecordsView v={v} prev={x.prev} marks={marks} pointers={ptrs(x.name, v.n)} />); continue; }
    const pt = ptrs(x.name, v.n + 1);
    const arr = <ArrayView v={v} prev={x.prev} marks={marks} pointers={pt} />;
    const asHeap = HEAPY.test(base(x.name)) && v.a.length > 1, asSeg = SEG.test(base(x.name)) && v.a.length > 6 && v.a.every((q) => typeof q === "number");
    add(x, 1, asHeap || asSeg ? <div className="space-y-3"><HeapView v={v} prev={x.prev} marks={marks} pointers={pt} base={asSeg && (v.a[0] === 0 || num(v.a[0]) === 0) ? 1 : 0} />{arr}</div> : arr);
  }
  const maskRows = scalars.filter((x) => typeof x.v === "number" && Number.isInteger(x.v) && (bits ? Math.abs(x.v) < 2 ** 32 : /mask|bits|^sub$|state/i.test(x.name))).slice(0, 7);

  return (
    <div className="flex flex-col gap-3 p-3">
      {scalars.length > 0 && <Scalars rows={scalars.map((x) => ({ name: x.name, v: x.v, prev: x.prev, fresh: x.prev === undefined, hot: x.hot }))} />}
      <AnimatePresence mode="popLayout" initial={false}>
        {maskRows.length > 0 && <Panel key="#bits" title="Bits" tag="binary form of the integers"><BitsView rows={maskRows.map((x) => ({ name: x.name, v: x.v, prev: x.prev }))} /></Panel>}
        {showNodes && <Panel key="#nodes" title="Nodes" tag="objects linked by pointers" hot={s.heapChanged.size > 0}><NodesView heap={s.heap} vars={roots.filter((r) => isObj(s.heap[r.p]))} changed={s.heapChanged} /></Panel>}
        {views.map((v) => v.el)}
      </AnimatePresence>
      {!scalars.length && !views.length && !showNodes && <div className="rounded-2xl border border-dashed p-8 text-center text-sm text-muted-foreground">No variables yet. Press play or the right arrow key to run the next line.</div>}
    </div>
  );
}
