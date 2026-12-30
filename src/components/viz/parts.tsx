"use client";
import { useGSAP } from "@gsap/react";
import gsap from "gsap";
import { AnimatePresence, motion } from "motion/react";
import { useMemo, useRef, useState } from "react";
import { cn } from "@/lib/utils";
import { fmt, isMap, isPair, isScalar, isSeq, num, same, used, type Seq, type Val } from "@/lib/values";

export type Mark = { idx: number[]; write: boolean };
export type Pointer = { name: string; i: number };
export type ViewProps = { v: Val; prev?: Val; marks?: Mark[]; pointers?: Pointer[]; cols?: Pointer[]; hot?: boolean };
export const spring = { type: "spring", stiffness: 420, damping: 32, mass: 0.7 } as const;
const PTR = [0, 1, 2, 3, 4, 5, 6, 7].map((k) => `var(--p${k})`);
export const ptrColor = (name: string) => { let h = 7; for (const c of name) h = (h * 33 + c.charCodeAt(0)) >>> 0; return PTR[h % PTR.length]; };

export const state = (o: { read?: boolean; write?: boolean; changed?: boolean }) =>
  o.changed ? "border-done bg-done/20"
  : o.write ? "border-write bg-write/15" : o.read ? "border-read bg-read/15" : "border-border bg-card";

const cellsOf = (v: Val | undefined): Val[] => (typeof v === "string" ? [...v].map((c) => ({ c })) : isSeq(v) ? v.a : []);
const count = (v: Val) => (typeof v === "string" ? v.length : isSeq(v) ? v.n : 0);

export function Pointers({ list }: { list: Pointer[] }) {
  return (
    <div className="flex min-h-5 flex-wrap items-start justify-center gap-0.5 pt-1">
      {list.map((p) => (
        <motion.span key={p.name} layoutId={undefined} initial={{ y: 6, opacity: 0 }} animate={{ y: 0, opacity: 1 }} transition={spring}
          className="rounded px-1 font-mono text-[10px] leading-4 font-semibold text-(--chip-ink)" style={{ background: ptrColor(p.name) }}>{p.name}</motion.span>
      ))}
    </div>
  );
}

/** A row of cells. Swapped values fly past each other. */
export function ArrayView({ v, prev, marks = [], pointers = [] }: ViewProps) {
  const ref = useRef<HTMLDivElement>(null);
  const cells = cellsOf(v), old = cellsOf(prev);
  const far = Math.max(-1, ...pointers.map((p) => p.i), ...marks.map((m) => m.idx[0] ?? -1).filter((x) => x < cells.length));
  const n = isSeq(v) ? used(v, far) : cells.length;
  const nums = cells.slice(0, n).map((c) => (typeof c === "number" ? c : NaN));
  const canBars = n > 2 && n <= 40 && nums.every((x) => x >= 0 && x < 1e6) && Math.max(...nums) > 1;
  const [bars, setBars] = useState(false);
  const max = Math.max(1, ...nums.filter((x) => !Number.isNaN(x)));
  const changed = useMemo(() => cells.map((c, i) => prev !== undefined && !same(c, old[i])), [v, prev]); // eslint-disable-line react-hooks/exhaustive-deps
  const diff = changed.flatMap((c, i) => (c && i < old.length ? [i] : []));
  const swap = diff.length === 2 && cells.length === old.length && same(cells[diff[0]], old[diff[1]]) && same(cells[diff[1]], old[diff[0]]) ? diff : null;
  const wide = Math.max(1, ...cells.slice(0, n).map((c) => fmt(c, true).length));

  useGSAP(() => {
    const el = ref.current; if (!el) return;
    const box = (i: number) => el.querySelector<HTMLElement>(`[data-i="${i}"]`);
    if (swap) {
      const [a, b] = swap.map(box); if (!a || !b) return;
      const ra = a.getBoundingClientRect(), rb = b.getBoundingClientRect(), dx = rb.left - ra.left, dy = rb.top - ra.top;
      gsap.timeline({ defaults: { duration: 0.5, ease: "power2.inOut" } })
        .fromTo(a, { x: dx, y: dy, zIndex: 20 }, { x: 0, y: 0, clearProps: "transform,zIndex" }, 0)
        .fromTo(b, { x: -dx, y: -dy, zIndex: 20 }, { x: 0, y: 0, clearProps: "transform,zIndex" }, 0)
        .fromTo([a.firstElementChild, b.firstElementChild], { y: 0 }, { keyframes: [{ y: (i: number) => (i ? 16 : -16), duration: 0.25 }, { y: 0, duration: 0.25 }] }, 0);
    } else {
      const t = changed.flatMap((c, i) => (c ? [box(i)] : [])).filter(Boolean).slice(0, 24);
      if (t.length) gsap.fromTo(t, { scale: 0.72, y: -6 }, { scale: 1, y: 0, duration: 0.42, ease: "back.out(2.4)", stagger: 0.015, clearProps: "transform" });
    }
  }, { dependencies: [v], scope: ref });

  if (!cells.length) return <Empty />;
  return (
    <div>
      {canBars && <button onClick={() => setBars(!bars)} className="absolute top-2 right-3 text-[11px] text-muted-foreground hover:text-foreground">{bars ? "Boxes" : "Bars"}</button>}
      <div ref={ref} className="flex flex-wrap items-end gap-x-1.5 gap-y-1">
        {cells.slice(0, n).map((c, i) => {
          const m = marks.filter((q) => q.idx[0] === i), ps = pointers.filter((p) => p.i === i);
          return (
            <div key={i} className="flex flex-col items-center">
              <span className="font-mono text-[10px] leading-4 text-muted-foreground tabular-nums">{i}</span>
              <div data-i={i} className="relative">
                <div style={bars && canBars ? { height: 22 + (nums[i] / max) * 96 } : undefined}
                  className={cn("cell flex h-10 items-center justify-center rounded-lg border px-1.5 font-mono font-semibold tabular-nums transition-colors duration-300", wide > 5 ? "min-w-14 text-xs" : "min-w-10 text-sm", bars && canBars && "items-end pb-0.5", state({ changed: changed[i], read: m.length > 0, write: m.some((q) => q.write) }))}>
                  {fmt(c, true)}
                </div>
              </div>
              <Pointers list={ps} />
            </div>
          );
        })}
        {pointers.some((p) => p.i === cells.length) && <div className="flex flex-col items-center"><span className="font-mono text-[10px] leading-4 text-muted-foreground">{cells.length}</span><div className="flex h-10 min-w-10 items-center justify-center rounded-lg border border-dashed text-[10px] text-muted-foreground">end</div><Pointers list={pointers.filter((p) => p.i === cells.length)} /></div>}
        {count(v) > n && <span className="self-center pb-3 text-xs text-muted-foreground">+{count(v) - n} more</span>}
      </div>
    </div>
  );
}

export const Empty = ({ text = "empty" }: { text?: string }) => <div className="rounded-lg border border-dashed px-3 py-2 text-xs text-muted-foreground">{text}</div>;

export function MatrixView({ v, prev, marks = [], pointers = [], cols = [] }: ViewProps) {
  const ref = useRef<HTMLDivElement>(null);
  const rows = cellsOf(v), old = cellsOf(prev);
  const want = Math.max(-1, ...pointers.map((p) => p.i), ...marks.map((m) => m.idx[0] ?? -1).filter((x) => x < rows.length));
  const wantC = Math.max(-1, ...cols.map((p) => p.i), ...marks.map((m) => m.idx[1] ?? -1));
  const nr = isSeq(v) ? used(v, want) : rows.length;
  const nc = Math.max(0, ...rows.slice(0, nr).map((r) => (isSeq(r) ? used(r, wantC) : cellsOf(r).length)));
  useGSAP(() => { const t = ref.current?.querySelectorAll("[data-new]"); if (t?.length) gsap.fromTo([...t].slice(0, 30), { scale: 0.6 }, { scale: 1, duration: 0.4, ease: "back.out(2.6)", clearProps: "transform" }); }, { dependencies: [v], scope: ref });
  return (
    <div ref={ref} className="overflow-auto pb-1">
      <table className="border-separate border-spacing-1 font-mono text-xs tabular-nums">
        <thead><tr><th />{Array.from({ length: nc }, (_, j) => <th key={j} className="font-normal text-muted-foreground"><Pointers list={cols.filter((p) => p.i === j)} />{j}</th>)}</tr></thead>
        <tbody>
          {rows.slice(0, nr).map((r, i) => {
            const cs = cellsOf(r), o = cellsOf(old[i]);
            return (
              <tr key={i}>
                <th className="pr-1 text-right font-normal whitespace-nowrap text-muted-foreground"><span className="inline-flex items-center gap-1">{pointers.filter((p) => p.i === i).map((p) => <span key={p.name} className="rounded px-1 text-[10px] font-semibold text-(--chip-ink)" style={{ background: ptrColor(p.name) }}>{p.name}</span>)}{i}</span></th>
                {Array.from({ length: nc }, (_, j) => {
                  if (j >= cs.length) return <td key={j} />;
                  const ch = prev !== undefined && !same(cs[j], o[j]); const m = marks.filter((q) => q.idx[0] === i && q.idx[1] === j);
                  const cross = pointers.some((p) => p.i === i) && cols.some((p) => p.i === j);
                  return <td key={j} data-new={ch || undefined} className={cn("cell h-8 min-w-8 rounded-md border px-1.5 text-center font-medium transition-colors duration-300", state({ changed: ch, read: m.length > 0, write: m.some((q) => q.write) }), cross && !ch && !m.length && "border-foreground/40")}>{fmt(cs[j], true)}</td>;
                })}
              </tr>
            );
          })}
        </tbody>
      </table>
      {count(v) > nr && <div className="text-xs text-muted-foreground">+{count(v) - nr} more rows</div>}
    </div>
  );
}

const label = (v: Val, name?: (v: Val) => string) => (name ? name(v) : isPair(v) ? v.a.map((x) => fmt(x, true)).join(", ") : fmt(v, true));

export function StackView({ v, name }: { v: Seq; name?: (v: Val) => string }) {
  const items = v.a;
  return (
    <div className="flex w-fit min-w-28 flex-col">
      <div className="text-center text-[10px] text-muted-foreground">top ↓</div>
      <div className="flex min-h-16 flex-col-reverse justify-start gap-1 rounded-b-xl border-x-2 border-b-2 border-border p-1.5">
        <AnimatePresence initial={false} mode="popLayout">
          {items.map((x, i) => (
            <motion.div key={i} layout initial={{ y: -46, opacity: 0 }} animate={{ y: 0, opacity: 1 }} exit={{ y: -46, opacity: 0, scale: 0.9 }} transition={spring}
              className={cn("rounded-md border px-3 py-1.5 text-center font-mono text-sm font-semibold", i === items.length - 1 ? "border-(--acc) bg-(--acc)/20" : "bg-card")}>{label(x, name)}</motion.div>
          ))}
        </AnimatePresence>
        {!items.length && <span className="m-auto text-xs text-muted-foreground">empty</span>}
      </div>
    </div>
  );
}

export function QueueView({ v, name }: { v: Seq; name?: (v: Val) => string }) {
  // give each entry an id that survives a pop at the front
  const [st, setSt] = useState<{ v: Seq | null; ids: number[]; next: number }>({ v: null, ids: [], next: 0 });
  let ids = st.ids;
  if (st.v !== v) {
    const a = st.v?.a ?? [], shift = a.length && v.a.length < a.length && same(v.a[0], a[1]) ? 1 : 0; let next = st.next;
    const r = v.a.map((x, i) => (same(x, a[i + shift]) && st.ids[i + shift] !== undefined ? st.ids[i + shift] : next++));
    ids = r; setSt({ v, ids: r, next });
  }
  return (
    <div className="flex items-center gap-2">
      <span className="text-[10px] text-muted-foreground">front</span>
      <div className="flex min-h-12 min-w-24 flex-wrap items-center gap-1 rounded-lg border-y-2 border-border px-2 py-1">
        <AnimatePresence initial={false} mode="popLayout">
          {v.a.map((x, i) => (
            <motion.div key={ids[i]} layout initial={{ x: 40, opacity: 0 }} animate={{ x: 0, opacity: 1 }} exit={{ x: -40, opacity: 0 }} transition={spring}
              className={cn("rounded-md border px-3 py-1.5 font-mono text-sm font-semibold", i === 0 ? "border-(--acc) bg-(--acc)/20" : "bg-card")}>{label(x, name)}</motion.div>
          ))}
        </AnimatePresence>
        {!v.a.length && <span className="m-auto text-xs text-muted-foreground">empty</span>}
      </div>
      <span className="text-[10px] text-muted-foreground">back</span>
    </div>
  );
}

/** An array drawn as a binary tree: heaps and segment trees. */
export function HeapView({ v, prev, base = 0, marks = [], pointers = [] }: ViewProps & { base?: 0 | 1 }) {
  const cells = cellsOf(v), old = cellsOf(prev); const n = Math.min(isSeq(v) ? used(v) : 0, 63 + base);
  const m = n - base; if (m <= 0) return <Empty />;
  const levels = Math.floor(Math.log2(m)) + 1, W = Math.max(260, 2 ** (levels - 1) * 46), H = levels * 58;
  const pos = (i: number) => { const k = i - base + 1, d = Math.floor(Math.log2(k)), o = k - 2 ** d; return { x: ((o + 0.5) / 2 ** d) * W, y: d * 58 + 26 }; };
  return (
    <svg viewBox={`0 0 ${W} ${H}`} className="mx-auto w-full" style={{ maxWidth: W * 1.15, maxHeight: 330 }}>
      {Array.from({ length: m }, (_, k) => k + base).slice(1).map((i) => { const a = pos(i), b = pos(base ? i >> 1 : (i - 1) >> 1); return <line key={i} x1={b.x} y1={b.y} x2={a.x} y2={a.y} className="stroke-border" strokeWidth={1.5} />; })}
      {Array.from({ length: m }, (_, k) => k + base).map((i) => {
        const { x, y } = pos(i), ch = prev !== undefined && !same(cells[i], old[i]), mk = marks.some((q) => q.idx[0] === i), t = label(cells[i]);
        return (
          <g key={i}>
            <motion.circle cx={x} cy={y} animate={{ r: ch ? [13, 21, 18] : 18 }} transition={{ duration: 0.4 }} className={cn("transition-colors", ch ? "fill-done/30 stroke-done" : mk ? "fill-read/25 stroke-read" : i === base ? "fill-(--acc)/20 stroke-(--acc)" : "fill-card stroke-border")} strokeWidth={1.6} />
            <text x={x} y={y + 4} textAnchor="middle" className="fill-foreground font-mono font-semibold" fontSize={t.length > 5 ? 8 : t.length > 3 ? 10 : 12}>{t}</text>
            <text x={x + 20} y={y - 12} className="fill-muted-foreground font-mono" fontSize={8}>{i}</text>
            {pointers.filter((p) => p.i === i).map((p, k) => <text key={p.name} x={x} y={y + 30 + k * 9} textAnchor="middle" fontSize={9} fontWeight={700} fill={ptrColor(p.name)}>{p.name}</text>)}
          </g>
        );
      })}
    </svg>
  );
}

export function MapView({ v, prev, marks = [], name }: { v: Val; prev?: Val; marks?: Mark[]; name?: (v: Val) => string }) {
  if (!isMap(v)) return null;
  const old = isMap(prev) ? prev.m : [];
  if (!v.m.length) return <Empty />;
  return (
    <motion.div layout className="flex flex-wrap gap-1.5">
      <AnimatePresence initial={false}>
        {v.m.map(([k, x], i) => {
          const o = old.find((q) => same(q[0], k)); const ch = prev !== undefined && (!o || !same(o[1], x));
          return (
            <motion.div layout key={JSON.stringify(k)} initial={{ scale: 0.6, opacity: 0 }} animate={{ scale: 1, opacity: 1 }} exit={{ scale: 0.6, opacity: 0 }} transition={spring}
              className={cn("flex overflow-hidden rounded-lg border font-mono text-sm transition-colors", state({ changed: ch, read: marks.some((m) => m.idx[0] === i) }))}>
              <span className="border-r bg-muted px-2 py-1 font-semibold">{label(k, name)}</span><span className="px-2 py-1">{isScalar(x) ? fmt(x, true) : name && !isSeq(x) ? label(x, name) : fmt(x, true)}</span>
            </motion.div>
          );
        })}
      </AnimatePresence>
      {v.n > v.m.length && <span className="self-center text-xs text-muted-foreground">+{v.n - v.m.length} more</span>}
    </motion.div>
  );
}

export function SetView({ v, name }: { v: Seq; name?: (v: Val) => string }) {
  if (!v.a.length) return <Empty />;
  return (
    <motion.div layout className="flex flex-wrap items-center gap-1.5">
      <AnimatePresence initial={false}>
        {v.a.map((x, i) => (
          <motion.span layout key={JSON.stringify(x) + (v.t === "list" ? i : "")} initial={{ scale: 0.5, opacity: 0 }} animate={{ scale: 1, opacity: 1 }} exit={{ scale: 0.5, opacity: 0 }} transition={spring}
            className="rounded-full border bg-card px-3 py-1 font-mono text-sm font-semibold">{label(x, name)}</motion.span>
        ))}
      </AnimatePresence>
    </motion.div>
  );
}

/** Rows of records: pairs, tuples and small structs. */
export function RecordsView({ v, prev, marks = [], pointers = [] }: ViewProps) {
  if (!isSeq(v)) return null;
  const old = cellsOf(prev); const n = used(v, Math.max(-1, ...pointers.map((p) => p.i)));
  const parts = (x: Val): [string, Val][] => (isPair(x) ? x.a.map((q, i) => ["", q] as [string, Val]) : x && typeof x === "object" && "f" in x ? x.f : [["", x]]);
  const head = parts(v.a[0]).map((q) => q[0]);
  return (
    <div className="overflow-auto">
      <table className="border-separate border-spacing-1 font-mono text-xs">
        {head.some(Boolean) && <thead><tr><th />{head.map((h, i) => <th key={i} className="px-2 text-left font-normal text-muted-foreground">{h}</th>)}</tr></thead>}
        <tbody>
          {v.a.slice(0, n).map((x, i) => {
            const ch = prev !== undefined && !same(x, old[i]), st = state({ changed: ch, read: marks.some((m) => m.idx[0] === i) });
            return <motion.tr layout key={i}><th className="pr-1 text-right font-normal whitespace-nowrap text-muted-foreground">{pointers.filter((p) => p.i === i).map((p) => <span key={p.name} className="mr-1 rounded px-1 text-[10px] font-semibold text-(--chip-ink)" style={{ background: ptrColor(p.name) }}>{p.name}</span>)}{i}</th>
              {parts(x).map(([k, q], j) => <td key={k + j} className={cn("h-7 rounded-md border px-2 transition-colors duration-300", st)}>{fmt(q, true)}</td>)}</motion.tr>;
          })}
        </tbody>
      </table>
      {v.n > n && <div className="text-xs text-muted-foreground">+{v.n - n} more</div>}
    </div>
  );
}

export function BitsView({ rows }: { rows: { name: string; v: Val; prev?: Val }[] }) {
  const vals = rows.map((r) => ({ ...r, x: typeof r.v === "object" && r.v && "b" in r.v ? null : num(r.v) }));
  const big = Math.max(0, ...vals.map((r) => (r.x == null ? 0 : r.x < 0 ? 2 ** 31 : r.x)));
  const w = Math.min(32, Math.max(8, Math.ceil((Math.floor(Math.log2(Math.max(1, big))) + 1) / 4) * 4));
  const bits = (x: number) => (BigInt.asUintN(w, BigInt(Math.trunc(x)))).toString(2).padStart(w, "0");
  return (
    <div className="overflow-auto">
      <table className="border-separate border-spacing-x-0.5 border-spacing-y-1 font-mono text-xs">
        <thead><tr><th />{Array.from({ length: w }, (_, i) => <th key={i} className="font-normal text-[9px] text-muted-foreground">{w - 1 - i}</th>)}<th /></tr></thead>
        <tbody>{vals.map((r) => {
          if (r.x == null || !Number.isInteger(r.x)) return null;
          const b = bits(r.x), px = num(r.prev), o = px !== undefined && Number.isInteger(px) ? bits(px) : null;
          return <tr key={r.name}><th className="pr-2 text-right font-semibold">{r.name}</th>{[...b].map((c, i) => <td key={i}><motion.span key={c} initial={o && o[i] !== c ? { rotateX: 90 } : false} animate={{ rotateX: 0 }} className={cn("flex size-6 items-center justify-center rounded border font-semibold", o && o[i] !== c ? "border-done bg-done/25" : c === "1" ? "border-(--acc) bg-(--acc)/25" : "bg-card text-muted-foreground")}>{c}</motion.span></td>)}<td className="pl-2 text-muted-foreground">{fmt(r.v)}</td></tr>;
        })}</tbody>
      </table>
    </div>
  );
}

export function Scalars({ rows }: { rows: { name: string; v: Val; prev?: Val; fresh: boolean; hot: boolean }[] }) {
  return (
    <div className="flex flex-wrap gap-2">
      <AnimatePresence initial={false} mode="popLayout">
        {rows.map((r) => (
          <motion.div layout key={r.name} initial={{ opacity: 0, scale: 0.8 }} animate={{ opacity: 1, scale: 1 }} exit={{ opacity: 0, scale: 0.8 }} transition={spring}
            className={cn("cell min-w-16 rounded-lg border px-3 py-1.5 transition-colors duration-300", r.hot ? state({ changed: true }) : "bg-card")}>
            <div className="font-mono text-[11px] text-muted-foreground">{r.name}</div>
            <div className="flex items-baseline gap-1.5 font-mono text-base font-semibold tabular-nums">
              {r.hot && !r.fresh && r.prev !== undefined && <span className="text-xs font-normal text-muted-foreground line-through">{fmt(r.prev)}</span>}
              <motion.span key={fmt(r.v)} initial={{ y: -10, opacity: 0 }} animate={{ y: 0, opacity: 1 }} className="max-w-72 truncate">{fmt(r.v)}</motion.span>
            </div>
          </motion.div>
        ))}
      </AnimatePresence>
    </div>
  );
}
