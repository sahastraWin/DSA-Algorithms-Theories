import type { TraceEvent, TraceResult } from "./tracer/run.ts";
import type { Val } from "./values.ts";

export type VarView = { id: number; name: string; val: Val };
export type FrameView = { id: number; fn: string; line: number; callLine: number; lam: boolean; vars: VarView[] };
export type CallNode = { id: number; fn: string; args: VarView[]; parent: number; start: number; end: number; ret?: Val; kids: number[]; depth: number };
export type Step = {
  i: number; ev: TraceEvent; line: number; kind: TraceEvent["k"]; depth: number; out: number;
  frames: FrameView[]; // globals are frame 0, then the call stack
  heap: Record<string, Val>;
  changed: Set<number>; // variables changed in this step
  heapChanged: Set<number>;
  call: number; // id of the active call
};
export type Timeline = { steps: Step[]; calls: Map<number, CallNode>; roots: number[]; capped: boolean };

export function buildTimeline(t: TraceResult): Timeline {
  const steps: Step[] = []; const calls = new Map<number, CallNode>(); const roots: number[] = [];
  let frames: FrameView[] = [{ id: 0, fn: "globals", line: 0, callLine: 0, lam: false, vars: [] }];
  let heap: Record<string, Val> = {};
  const at = new Map<number, number>(); // variable id -> frame id
  t.events.forEach((ev, i) => {
    const changed = new Set<number>(), heapChanged = new Set<number>();
    if (ev.k === "call") {
      while (frames.length > 1 && frames.length > ev.d) frames = frames.slice(0, -1);
      frames = [...frames, { id: ev.fr, fn: ev.fn!, line: ev.l, callLine: ev.cl ?? 0, lam: !!ev.lam, vars: [] }];
    } else if (ev.fr) {
      const k = frames.findIndex((f) => f.id === ev.fr);
      if (k < 0) frames = [...frames, { id: ev.fr, fn: "…", line: ev.l, callLine: 0, lam: false, vars: [] }];
      else if (k < frames.length - 1) frames = frames.slice(0, k + 1);
    }
    const edit = (id: number, f: (v: VarView[]) => VarView[]) => { const k = frames.findIndex((x) => x.id === id); if (k >= 0) { frames = frames.slice(); frames[k] = { ...frames[k], vars: f(frames[k].vars) }; } };
    if (ev.x) for (const id of ev.x) { const f = at.get(id); if (f !== undefined) { edit(f, (v) => v.filter((q) => q.id !== id)); at.delete(id); } }
    if (ev.n) for (const [id, name, fr] of ev.n) { at.set(id, fr); edit(fr, (v) => [...v, { id, name, val: null }]); }
    if (ev.s) for (const [k, val] of Object.entries(ev.s)) { const id = +k, f = at.get(id); changed.add(id); if (f !== undefined) edit(f, (v) => v.map((q) => (q.id === id ? { ...q, val: val as Val } : q))); }
    if (ev.h) { heap = { ...heap, ...(ev.h as Record<string, Val>) }; for (const k of Object.keys(ev.h)) heapChanged.add(+k); }
    if (ev.k === "call") {
      const parent = frames.length > 2 ? frames[frames.length - 2].id : 0;
      const p = calls.get(parent);
      calls.set(ev.fr, { id: ev.fr, fn: ev.fn!, args: frames.at(-1)!.vars, parent: p ? parent : 0, start: i, end: Infinity, kids: [], depth: p ? p.depth + 1 : 0 });
      if (p) p.kids.push(ev.fr); else roots.push(ev.fr);
    }
    if (ev.k === "exit") { const c = calls.get(ev.fr); if (c) { c.end = i; c.ret = ev.r as Val; } }
    steps.push({ i, ev, line: ev.l, kind: ev.k, depth: ev.d, out: ev.o, frames, heap, changed, heapChanged, call: ev.fr });
  });
  return { steps, calls, roots, capped: t.capped };
}

/** Variables the current line can see: locals, captured locals of enclosing calls, then globals. */
export function visible(s: Step): VarView[] {
  const out: VarView[] = [], seen = new Set<string>();
  for (let k = s.frames.length - 1; k > 0; k--) {
    const f = s.frames[k];
    for (let j = f.vars.length - 1; j >= 0; j--) { const v = f.vars[j]; if (!seen.has(v.name)) { seen.add(v.name); out.push(v); } }
    if (!f.lam) break;
  }
  out.reverse();
  for (const v of s.frames[0]?.vars ?? []) if (!seen.has(v.name)) out.push(v);
  return out;
}
export const envOf = (s: Step | undefined) => { const m = new Map<string, Val>(); if (s) for (const v of visible(s)) m.set(v.name, v.val); return m; };
