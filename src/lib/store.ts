"use client";
import { create } from "zustand";
import { persist } from "zustand/middleware";
type S = {
  learned: Record<string, boolean>; solved: Record<string, number>; drafts: Record<string, string>; recent: string[]; speed: number;
  toggle: (p: string) => void; solve: (p: string) => void; draft: (k: string, v: string | null) => void; visit: (p: string) => void; setSpeed: (n: number) => void;
};
export const useStore = create<S>()(persist((set) => ({
  learned: {}, solved: {}, drafts: {}, recent: [], speed: 1,
  toggle: (p) => set((s) => ({ learned: { ...s.learned, [p]: !s.learned[p] } })),
  solve: (p) => set((s) => ({ solved: { ...s.solved, [p]: Date.now() }, learned: { ...s.learned, [p]: true } })),
  draft: (k, v) => set((s) => { const d = { ...s.drafts }; if (v === null) delete d[k]; else d[k] = v; return { drafts: d }; }),
  visit: (p) => set((s) => ({ recent: [p, ...s.recent.filter((x) => x !== p)].slice(0, 8) })),
  setSpeed: (speed) => set({ speed }),
}), { name: "dsa-visualizer", skipHydration: true }));
