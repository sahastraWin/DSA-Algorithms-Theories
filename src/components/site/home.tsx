"use client";
import { useGSAP } from "@gsap/react";
import gsap from "gsap";
import { ArrowRight, Check, Play } from "lucide-react";
import Link from "next/link";
import { useRef } from "react";
import { useStore } from "@/lib/store";
import type { TopicInfo } from "@/lib/types";
import { learnUrl } from "./code-block";

// colours switch by CSS transition, so they follow the theme while the timeline runs
const DATA = [34, 78, 22, 91, 55, 13, 67, 46];
/** A real bubble sort, played by a GSAP timeline. */
function SortHero() {
  const ref = useRef<HTMLDivElement>(null), say = useRef<HTMLParagraphElement>(null);
  useGSAP(() => {
    const bars = gsap.utils.toArray<HTMLElement>("[data-bar]", ref.current); const W = 100 / DATA.length; const at = DATA.map((v, i) => ({ v, el: bars[i] }));
    gsap.set(bars, { left: (i) => `${i * W}%` });
    if (matchMedia("(prefers-reduced-motion: reduce)").matches) return;
    const tl = gsap.timeline({ repeat: -1, repeatDelay: 2.2, defaults: { ease: "power2.inOut" } }); const n = at.length;
    tl.from(bars, { scaleY: 0, transformOrigin: "bottom", stagger: 0.05, duration: 0.5, ease: "back.out(1.6)" });
    const tell = (s: string) => tl.call(() => { if (say.current) say.current.textContent = s; });
    for (let i = 0; i < n - 1; i++) { let sw = false; for (let j = 0; j < n - i - 1; j++) { const a = at[j], b = at[j + 1]; tell(`a[${j}] > a[${j + 1}]  →  ${a.v} > ${b.v}  →  ${a.v > b.v}`); tl.to([a.el, b.el], { "--c": "var(--read)", duration: 0.14 }); if (a.v > b.v) { sw = true; tl.to(a.el, { left: `${(j + 1) * W}%`, duration: 0.3 }).to(b.el, { left: `${j * W}%`, duration: 0.3 }, "<"); at[j] = b; at[j + 1] = a; } tl.to([a.el, b.el], { "--c": "var(--bar)", duration: 0.12 }); } tl.to(at[n - i - 1].el, { "--c": "var(--done)", duration: 0.2 }); if (!sw) { tl.to(at.slice(0, n - i - 1).map((x) => x.el), { "--c": "var(--done)", stagger: 0.04, duration: 0.2 }); break; } }
    tell("No swaps left. The array is sorted."); tl.to({}, { duration: 1.6 }).to(bars, { scaleY: 0, duration: 0.35, stagger: 0.03, transformOrigin: "bottom" });
  }, { scope: ref });
  return (
    <div ref={ref} aria-hidden className="rounded-2xl border bg-card p-5" style={{ "--bar": "var(--primary)" } as React.CSSProperties}>
      <div className="relative h-52">{DATA.map((v) => <div key={v} data-bar className="absolute bottom-0 flex justify-center px-1" style={{ width: `${100 / DATA.length}%`, height: `${v * 1.02}%`, "--c": "var(--bar)" } as React.CSSProperties}><div className="flex w-full justify-center rounded-t-md pt-1.5 font-mono text-sm font-bold text-(--on-acc) transition-colors duration-200" style={{ background: "var(--c)" }}>{v}</div></div>)}</div>
      <p ref={say} className="mt-3 h-5 border-t pt-3 font-mono text-sm text-muted-foreground">Bubble sort</p>
    </div>
  );
}

export type HomeEntry = { p: string; t: string; topic: string };
export type HomeGroup = { name: string; about: string; topics: (TopicInfo & { slug: string })[] };
export function Home({ groups, entries }: { groups: HomeGroup[]; entries: HomeEntry[] }) {
  const learned = useStore((s) => s.learned), recent = useStore((s) => s.recent); const by = new Map(entries.map((e) => [e.p, e])); const names = new Map(groups.flatMap((g) => g.topics.map((t) => [t.id, t.name])));
  const done = entries.filter((e) => learned[e.p]).length; const doneIn = (id: string) => entries.filter((e) => e.topic === id && learned[e.p]).length;
  const last = recent.map((r) => by.get(r)).filter((x): x is HomeEntry => !!x).slice(0, 4), start = last[0] ?? by.get("Binary Search/Exercises/01_standard_binary_search") ?? entries[0];
  return (
    <div className="mx-auto max-w-6xl px-5 pt-10 pb-20">
      <section className="grid items-stretch gap-x-12 gap-y-8 lg:grid-cols-[1fr_440px]">
        <div className="flex flex-col">
          <h1 className="font-display text-3xl leading-tight font-bold text-balance sm:text-[2.6rem]">{last[0] ? "Pick up where you left off" : "Watch a pattern run, then write it yourself"}</h1>
          {start && <Link href={learnUrl(start.p)} className="group mt-6 flex items-center gap-4 rounded-2xl bg-primary p-4 text-primary-foreground transition-[scale,opacity] duration-150 hover:opacity-90 active:scale-[0.985]">
            <span className="flex size-12 shrink-0 items-center justify-center rounded-full bg-(--on-acc)/15"><Play className="size-5 translate-x-px fill-current" /></span>
            <span className="min-w-0"><span className="block truncate font-display text-xl font-semibold">{start.t}</span><span className="block text-sm opacity-80">{last[0] ? "Continue in" : "Start with"} {names.get(start.topic)}</span></span>
            <ArrowRight className="ml-auto size-5 shrink-0 transition-transform group-hover:translate-x-1" />
          </Link>}
          {last.length > 1 && <ul className="mt-2">{last.slice(1).map((e) => <li key={e.p}><Link href={learnUrl(e.p)} className="flex min-h-10 items-center gap-3 rounded-lg px-4 text-sm hover:bg-muted"><span className="truncate font-medium">{e.t}</span><span className="ml-auto shrink-0 text-xs text-muted-foreground">{names.get(e.topic)}</span></Link></li>)}</ul>}
          <p className="mt-auto pt-6 text-sm text-muted-foreground"><b className="font-mono text-base font-semibold text-foreground tabular-nums">{done}</b> of {entries.length} programs learned. <Link href="/guide" className="underline underline-offset-4 hover:text-foreground">How to use this</Link></p>
        </div>
        <SortHero />
      </section>
      {groups.map((g) => { const total = g.topics.reduce((a, t) => a + t.count, 0), n = g.topics.reduce((a, t) => a + doneIn(t.id), 0); return (
        <section key={g.name} className="mt-14 grid gap-x-12 gap-y-4 border-t pt-6 lg:grid-cols-[220px_1fr]">
          <div><h2 className="font-display text-xl leading-snug font-semibold text-balance">{g.name}</h2><p className="mt-1 text-sm text-pretty text-muted-foreground">{g.about}</p><p className="mt-3 text-xs text-muted-foreground tabular-nums">{n > 0 && `${n} of `}{total} programs{n > 0 && " learned"}</p></div>
          <ul className="grid content-start gap-x-6 sm:grid-cols-2">{g.topics.map((t) => { const k = doneIn(t.id); return (
            <li key={t.id} className="topic" style={{ "--hue": t.color } as React.CSSProperties}>
              <Link href={`/topic/${t.slug}`} className="group flex items-center gap-3.5 rounded-xl p-2.5 transition-colors hover:bg-muted">
                <span aria-hidden className="cell flex size-11 shrink-0 items-center justify-center rounded-lg border border-topic/45 bg-topic/12 font-mono text-base font-bold text-topic">{t.icon}</span>
                <span className="min-w-0 flex-1"><span className="block truncate font-medium">{t.name}</span><span className="mt-1.5 block h-1 overflow-hidden rounded-full bg-secondary"><span className="block h-full origin-left rounded-full bg-topic transition-transform duration-500" style={{ transform: `scaleX(${k / t.count})` }} /></span></span>
                <span className="w-14 shrink-0 text-right font-mono text-xs text-muted-foreground tabular-nums">{k === t.count ? <Check aria-label="All learned" className="ml-auto size-4 text-done" /> : k ? `${k}/${t.count}` : t.count}</span>
              </Link>
            </li>); })}</ul>
        </section>); })}
    </div>
  );
}
