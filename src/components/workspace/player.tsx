"use client";
import { useGSAP } from "@gsap/react";
import gsap from "gsap";
import { ChevronFirst, ChevronLast, Pause, Play, SkipForward, StepBack, StepForward, Undo2 } from "lucide-react";
import { AnimatePresence, motion } from "motion/react";
import { useCallback, useEffect, useMemo, useRef, useState } from "react";
import { Button } from "@/components/ui/button";
import { Stage } from "@/components/viz/stage";
import { explain, type Say } from "@/lib/explain";
import { useStore } from "@/lib/store";
import { buildTimeline, type Timeline } from "@/lib/timeline";
import type { TraceResult } from "@/lib/types";
import { fmt, isPtr, type Val } from "@/lib/values";
import { nodeText } from "@/components/viz/graphs";
import { Pick } from "@/components/site/pick";
import { cn } from "@/lib/utils";

export type Player = ReturnType<typeof usePlayer>;
export function usePlayer(trace: TraceResult | null, code: string) {
  const tl = useMemo(() => (trace && trace.events.length ? buildTimeline(trace) : null), [trace]);
  const lines = useMemo(() => code.split("\n"), [code]);
  const [st, set] = useState<{ t: Timeline | null; i: number; on: boolean }>({ t: null, i: 0, on: false });
  const speed = useStore((s) => s.speed), setSpeed = useStore((s) => s.setSpeed);
  const n = tl?.steps.length ?? 0; const i = st.t === tl ? Math.min(st.i, Math.max(0, n - 1)) : 0, playing = st.t === tl && st.on && i < n - 1;
  const go = useCallback((k: number, on = false) => set({ t: tl, i: Math.max(0, Math.min(n - 1, k)), on }), [tl, n]);
  const say = useMemo(() => (tl ? explain(tl.steps, i, lines, trace!.out) : null), [tl, i, lines, trace]);
  const over = useCallback((dir: 1 | -1) => { if (!tl) return; const d = tl.steps[i].depth; let k = i + dir; while (k > 0 && k < n - 1 && tl.steps[k].depth > d) k += dir; go(k); }, [tl, i, n, go]);
  const out = useCallback(() => { if (!tl) return; const d = tl.steps[i].depth; let k = i + 1; while (k < n - 1 && tl.steps[k].depth >= d) k++; go(k); }, [tl, i, n, go]);
  const toLine = useCallback((l: number) => { if (!tl) return; for (let q = 1; q <= n; q++) { const k = (i + q) % n; if (tl.steps[k].line === l) return go(k); } }, [tl, i, n, go]);
  useEffect(() => {
    if (!playing || !say) return;
    // longer sentences stay on screen longer
    const t = setTimeout(() => go(i + 1, true), Math.min(2600, 620 + (say.text.length + say.title.length) * 9) / speed);
    return () => clearTimeout(t);
  }, [playing, i, speed, say, go]);
  const toggle = useCallback(() => (playing ? go(i) : go(i >= n - 1 ? 0 : i, true)), [playing, i, n, go]);
  return { tl, lines, i, n, playing, go, say, over, out, toLine, toggle, speed, setSpeed, trace, step: tl?.steps[i] };
}

export function useKeys(p: Player, on: boolean) {
  useEffect(() => {
    if (!on) return;
    const h = (e: KeyboardEvent) => {
      const t = e.target as HTMLElement; if (t.closest("input,textarea,select,[contenteditable=true],[role=dialog],[role=slider],[role=listbox],[role=menu]") || e.ctrlKey || e.metaKey || e.altKey) return;
      if (e.key === "ArrowRight") { e.preventDefault(); if (e.shiftKey) p.over(1); else p.go(p.i + 1); }
      else if (e.key === "ArrowLeft") { e.preventDefault(); if (e.shiftKey) p.over(-1); else p.go(p.i - 1); }
      else if (e.key === " " && !t.closest("button,a")) { e.preventDefault(); p.toggle(); }
      else if (e.key === "Home") p.go(0); else if (e.key === "End") p.go(p.n - 1);
    };
    window.addEventListener("keydown", h); return () => window.removeEventListener("keydown", h);
  }, [p, on]);
}

const TONE: Record<Say["tone"], string> = { call: "border-l-call", yes: "border-l-done", no: "border-l-miss", change: "border-l-read", ret: "border-l-write", plain: "border-l-border" };
export function SayCard({ p }: { p: Player }) {
  const ref = useRef<HTMLDivElement>(null);
  useGSAP(() => { if (!p.playing) gsap.fromTo("[data-say]", { y: 5, opacity: 0.3 }, { y: 0, opacity: 1, duration: 0.24, ease: "power2.out", stagger: 0.04 }); }, { dependencies: [p.i], scope: ref });
  if (!p.say || !p.step) return null;
  const s = p.step, src = (p.lines[s.line - 1] ?? "").trim();
  return (
    <div ref={ref} aria-live={p.playing ? "off" : "polite"} className={cn("min-h-[118px] max-sm:min-h-24 border-b border-l-4 bg-card px-5 py-3.5", TONE[p.say.tone])}>
      <div className="flex items-start justify-between gap-3">
        <h2 data-say className="font-display text-xl leading-snug font-semibold text-balance">{p.say.title}</h2>
        <span className="shrink-0 rounded-md bg-muted px-1.5 py-0.5 font-mono text-xs text-muted-foreground tabular-nums">line {s.line}</span>
      </div>
      <p data-say className="mt-1 font-mono text-sm leading-relaxed break-words">{p.say.text}</p>
      {p.say.detail && <p data-say className="mt-1 text-[13px] text-muted-foreground">💬 {p.say.detail}</p>}
      {!p.say.detail && src && <p className="mt-1 truncate font-mono text-xs text-muted-foreground">{src}</p>}
    </div>
  );
}

const KEY = [["bg-read", "reading"], ["bg-write", "writing"], ["bg-done", "changed"]];
export function CallStack({ p }: { p: Player }) {
  const f = p.step?.frames.slice(1) ?? [];
  const show = f.length > 6 ? [...f.slice(0, 2), null, ...f.slice(-3)] : f;
  return (
    <div className="flex items-center gap-4 border-b px-4 py-1.5 text-xs">
    <div className="flex min-w-0 flex-1 items-center gap-1 overflow-x-auto [scrollbar-width:none]" aria-label="Call stack">
      <span className="mr-1 shrink-0 text-muted-foreground">Call stack</span>
      <AnimatePresence initial={false} mode="popLayout">
        {show.map((x, k) => x ? (
          <motion.span layout key={x.id} initial={{ opacity: 0, x: 14 }} animate={{ opacity: 1, x: 0 }} exit={{ opacity: 0, x: 14 }} transition={{ duration: 0.2 }}
            className={cn("shrink-0 rounded-md border px-2 py-0.5 font-mono", k === show.length - 1 ? "border-call bg-call/15 font-semibold" : "text-muted-foreground")}>
            {x.fn}({(p.tl!.calls.get(x.id)?.args ?? []).filter((v) => typeof v.val === "number").slice(0, 3).map((v) => fmt(v.val)).join(", ")})
          </motion.span>) : <span key="gap" className="text-muted-foreground">… {f.length - 5} more …</span>)}
      </AnimatePresence>
    </div>
      <p className="hidden shrink-0 gap-3 text-muted-foreground xl:flex">{KEY.map(([c, n]) => <span key={n} className="flex items-center gap-1.5"><i aria-hidden className={cn("size-2 rounded-[2px]", c)} />{n}</span>)}</p>
    </div>
  );
}

const Ctl = ({ label, k, on, children, main }: { label: string; k?: string; on: () => void; children: React.ReactNode; main?: boolean }) => <Button variant={main ? "default" : "ghost"} size="icon-lg" aria-label={label} title={k ? `${label} (${k})` : label} onClick={on} className={main ? "mx-1 size-11 rounded-full [&_svg]:size-5" : "text-muted-foreground max-sm:size-10"}>{children}</Button>;
export function Controls({ p }: { p: Player }) {
  const marks = useMemo(() => { if (!p.tl) return ""; const n = p.n; const c: Record<string, string> = { call: "var(--call)", exit: "var(--write)", cond: "", step: "" }; const seg: string[] = []; const every = Math.max(1, Math.floor(n / 160)); for (let k = 0; k < n; k += every) { const s = p.tl.steps.slice(k, k + every).find((q) => c[q.kind]); const col = s ? c[s.kind] : "transparent"; seg.push(`${col} ${(k / n) * 100}% ${((k + every) / n) * 100}%`); } return `linear-gradient(90deg, ${seg.join(",")})`; }, [p.tl, p.n]);
  return (
    <div className="ledge border-t bg-background px-4 pt-2.5 pb-2.5">
      <div className="relative">
        <div className="pointer-events-none absolute inset-x-0 -top-0.5 h-1 rounded opacity-70" style={{ background: marks }} />
        <input type="range" min={0} max={Math.max(0, p.n - 1)} value={p.i} onChange={(e) => p.go(+e.target.value)} aria-label="Step" aria-valuetext={`Step ${p.i + 1} of ${p.n}`} className="timeline w-full" style={{ "--fill": `${p.n > 1 ? (p.i / (p.n - 1)) * 100 : 0}%` } as React.CSSProperties} />
      </div>
      <div className="mt-0.5 flex flex-wrap items-center justify-between gap-2">
        <span className="w-28 text-xs text-muted-foreground tabular-nums">Step <b className="font-mono text-sm font-semibold text-foreground">{p.i + 1}</b> / <span className="font-mono">{p.n}</span></span>
        <div className="flex items-center gap-1 max-sm:order-first max-sm:w-full max-sm:justify-center">
          <Ctl label="First step" k="Home" on={() => p.go(0)}><ChevronFirst /></Ctl>
          <Ctl label="Previous step" k="←" on={() => p.go(p.i - 1)}><StepBack /></Ctl>
          <Ctl main label={p.playing ? "Pause" : "Play"} k="Space" on={p.toggle}>{p.playing ? <Pause className="fill-current" /> : <Play className="translate-x-px fill-current" />}</Ctl>
          <Ctl label="Next step" k="→" on={() => p.go(p.i + 1)}><StepForward /></Ctl>
          <Ctl label="Step over the call" k="Shift + →" on={() => p.over(1)}><SkipForward /></Ctl>
          <Ctl label="Finish this call" on={p.out}><Undo2 className="rotate-180" /></Ctl>
          <Ctl label="Last step" k="End" on={() => p.go(p.n - 1)}><ChevronLast /></Ctl>
        </div>
        <div className="flex w-28 items-center justify-end gap-1.5 text-xs text-muted-foreground"><span aria-hidden>Speed</span><Pick label="Playback speed" value={String(p.speed)} on={(v) => p.setSpeed(+v)} items={[0.5, 0.75, 1, 1.5, 2, 4, 8].map((x) => ({ value: String(x), label: `${x}×` }))} /></div>
      </div>
    </div>
  );
}

export function StageTab({ p, bits }: { p: Player; bits: boolean }) {
  if (!p.tl) return null;
  return <Stage steps={p.tl.steps} i={p.i} lines={p.lines} index={p.trace!.index} bits={bits} />;
}

/** The classic dry-run table: one row per executed line. */
export function DryRunTable({ p }: { p: Player }) {
  const box = useRef<HTMLDivElement>(null); const H = 34; const [top, setTop] = useState(0);
  useEffect(() => { const b = box.current; if (!b) return; const y = p.i * H; if (y < b.scrollTop + H || y > b.scrollTop + b.clientHeight - H * 3) b.scrollTop = y - b.clientHeight / 3; }, [p.i]);
  if (!p.tl) return null;
  const from = Math.max(0, Math.floor(top / H) - 8), rows = p.tl.steps.slice(from, from + 60);
  return (
    <div ref={box} onScroll={(e) => setTop(e.currentTarget.scrollTop)} className="h-full overflow-auto" role="table" aria-label="Dry-run table" aria-rowcount={p.n}>
      <div role="row" className="sticky top-0 z-10 grid min-w-[560px] grid-cols-[52px_48px_minmax(150px,1fr)_minmax(200px,1.5fr)] gap-2 border-b bg-background px-3 py-2 text-xs font-medium text-muted-foreground">{["Step", "Line", "Code", "What happens"].map((h) => <span role="columnheader" key={h}>{h}</span>)}</div>
      <div className="relative min-w-[560px]" style={{ height: p.n * H }}>
        {rows.map((s) => { const e = explain(p.tl!.steps, s.i, p.lines, p.trace!.out); return (
          <button role="row" key={s.i} onClick={() => p.go(s.i)} style={{ top: s.i * H, height: H }} className={cn("absolute inset-x-0 grid grid-cols-[52px_48px_minmax(150px,1fr)_minmax(200px,1.5fr)] items-center gap-2 border-b border-border/50 px-3 text-left font-mono text-xs hover:bg-muted/60", s.i === p.i && "bg-(--acc)/15 hover:bg-(--acc)/20")}>
            <span role="cell" className="text-muted-foreground tabular-nums">{s.i + 1}</span><span role="cell" className="text-muted-foreground tabular-nums">{s.line}</span>
            <span role="cell" className="truncate" style={{ paddingLeft: Math.min(s.depth - 1, 8) * 8 }}>{(p.lines[s.line - 1] ?? "").trim()}</span>
            <span role="cell" className="truncate" title={e.text}>{s.kind === "cond" || s.kind === "call" ? `${e.title} ` : ""}{e.text}</span>
          </button>); })}
      </div>
    </div>
  );
}

/** Every call so far, drawn as a tree. */
export function CallTree({ p }: { p: Player }) {
  const step = p.step; const tl = p.tl;
  const [root, setRoot] = useState<number | null>(null);
  const big = useMemo(() => { if (!tl) return []; const size = (id: number): number => 1 + tl.calls.get(id)!.kids.reduce((a, k) => a + size(k), 0); return [...tl.calls.values()].filter((c) => c.fn !== tl.calls.get(c.parent)?.fn && c.fn !== "main").map((c) => ({ c, n: size(c.id) })).filter((x) => x.n > 1).slice(0, 40); }, [tl]);
  if (!tl || !step) return null;
  const pick = root !== null && tl.calls.has(root) ? root : big.find((b) => b.c.start <= p.i && b.c.end >= p.i)?.c.id ?? tl.roots[0];
  const pos = new Map<number, { x: number; y: number }>(); let x = 0, cut = false;
  const go = (id: number, d: number): number => { const c = tl.calls.get(id)!; const kids = c.kids.filter((k) => tl.calls.get(k)!.start <= p.i); let X: number; if (pos.size > 140) { cut = true; } const xs = pos.size > 140 ? [] : kids.map((k) => { pos.set(k, { x: 0, y: 0 }); return go(k, d + 1); }); if (xs.length) X = (xs[0] + xs.at(-1)!) / 2; else X = x++; pos.set(id, { x: X * 88, y: d * 74 }); return X; };
  if (pick !== undefined) go(pick, 0);
  const P = [...pos.values()], w = Math.max(...P.map((q) => q.x)) + 96, h = Math.max(...P.map((q) => q.y)) + 74;
  const show = (v: Val | undefined) => (isPtr(v) ? nodeText(step.heap[v.p]).main : fmt(v, true));
  return (
    <div className="flex h-full flex-col">
      {big.length > 1 && <div className="flex items-center gap-2 border-b px-4 py-2 text-xs text-muted-foreground"><span aria-hidden>Show calls of</span><Pick label="Show calls of" className="max-w-72" value={String(root ?? "")} on={(v) => setRoot(v ? +v : null)} items={[{ value: "", label: "the current run (automatic)" }, { value: String(tl.roots[0]), label: "the whole program" }, ...big.map(({ c, n }) => ({ value: String(c.id), label: `${c.fn}(${c.args.filter((a) => typeof a.val !== "object").slice(0, 3).map((a) => fmt(a.val)).join(", ")}) · ${n} calls` }))]} /></div>}
      <div className="min-h-0 flex-1 overflow-auto p-4">
        <svg width={w} height={h} viewBox={`-48 -26 ${w} ${h}`} className="mx-auto block">
          {[...pos].map(([id, q]) => { const c = tl.calls.get(id)!, a = pos.get(c.parent); return a && id !== pick ? <motion.line key={"l" + id} initial={{ pathLength: 0 }} animate={{ pathLength: 1, x1: a.x, y1: a.y + 15, x2: q.x, y2: q.y - 15 }} className="stroke-border" strokeWidth={1.5} /> : null; })}
          {[...pos].map(([id, q]) => {
            const c = tl.calls.get(id)!, done = c.end <= p.i, now = step.frames.at(-1)?.id === id, live = step.frames.some((f) => f.id === id);
            const args = c.args.filter((a) => a.name !== "this").map((a) => a.val).filter((v) => v === null || isPtr(v) || typeof v !== "object" || "c" in v || "n" in v && !("t" in v)).slice(0, 3).map(show).join(",");
            return (
              <motion.g key={id} initial={{ opacity: 0, scale: 0.5, x: q.x, y: q.y }} animate={{ opacity: 1, scale: 1, x: q.x, y: q.y }} onClick={() => p.go(c.start)} className="cursor-pointer">
                <title>{`${c.fn}(${args})`}</title>
                <rect x={-40} y={-15} width={80} height={30} rx={9} strokeWidth={now ? 2.4 : 1.4} className={cn("transition-colors duration-300", now ? "fill-(--acc)/30 stroke-(--acc)" : live ? "fill-call/15 stroke-call" : done ? "fill-done/12 stroke-done/60" : "fill-card stroke-border")} />
                <text textAnchor="middle" y={4} fontSize={10.5} className="fill-foreground font-mono font-semibold">{(() => { const t = pos.size > 1 && c.fn.length > 5 ? `${c.fn.slice(0, 4)}…(${args})` : `${c.fn}(${args})`; return t.length > 13 ? t.slice(0, 12) + "…" : t; })()}</text>
                {done && c.ret !== undefined && <text textAnchor="middle" y={28} fontSize={10} className="fill-done font-mono font-semibold">= {show(c.ret).slice(0, 12)}</text>}
              </motion.g>
            );
          })}
        </svg>
        {cut && <p className="text-center text-xs text-muted-foreground">Only the first 140 calls are drawn. Pick a smaller call above.</p>}
      </div>
    </div>
  );
}
