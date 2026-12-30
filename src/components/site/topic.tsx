"use client";
import { BookOpen, Check, ChevronDown, Play, Search, Sparkles, Swords } from "lucide-react";
import { AnimatePresence, motion } from "motion/react";
import Link from "next/link";
import { useMemo, useState } from "react";
import { buttonVariants } from "@/components/ui/button";
import { Input } from "@/components/ui/input";
import { useStore } from "@/lib/store";
import type { Entry, TopicInfo } from "@/lib/types";
import { cn } from "@/lib/utils";
import { learnUrl } from "./code-block";

export type Cat = { name: string; tip?: string; items: (Entry & { color: string })[] };
export function Topic({ topic, cats, notes }: { topic: TopicInfo; cats: Cat[]; notes: { slug: string; title: string }[] }) {
  const [q, setQ] = useState(""), [shut, setShut] = useState<Record<string, boolean>>({}); const learned = useStore((s) => s.learned), toggle = useStore((s) => s.toggle);
  const list = useMemo(() => cats.map((c) => ({ ...c, items: c.items.filter((e) => !q || `${e.title} ${e.summary} ${e.type}`.toLowerCase().includes(q.toLowerCase())) })).filter((c) => c.items.length), [cats, q]);
  const n = cats.flatMap((c) => c.items).filter((e) => learned[e.path]).length;
  return (
    <div className="mx-auto max-w-5xl topic px-5 py-10" style={{ "--hue": topic.color } as React.CSSProperties}>
      <div className="flex flex-wrap items-start gap-5">
        <span className="flex size-16 items-center justify-center cell rounded-xl border border-topic/45 bg-topic/12 font-mono text-2xl font-bold text-topic">{topic.icon}</span>
        <div className="min-w-0 flex-1 basis-72"><h1 className="font-display text-3xl font-bold tracking-tight">{topic.name}</h1><p className="mt-1 text-muted-foreground">{topic.count} programs, {n} learned</p>{topic.tip && <p className="mt-3 max-w-2xl border-l-2 border-topic pl-3 text-sm text-pretty">{topic.tip}</p>}</div>
        <div className="flex flex-col gap-1.5">{notes.map((x) => <Link key={x.slug} href={`/notes/${x.slug}`} className={cn(buttonVariants({ variant: "outline", size: "sm" }), "justify-start")}><BookOpen /> <span className="max-w-60 truncate">{x.title}</span></Link>)}</div>
      </div>
      <div className="relative mt-7"><Search className="absolute top-1/2 left-3 size-4 -translate-y-1/2 text-muted-foreground" /><Input aria-label={`Search in ${topic.name}`} value={q} onChange={(e) => setQ(e.target.value)} placeholder={`Search in ${topic.name}`} className="h-10 bg-field pl-9 dark:bg-field" /></div>
      <div className="mt-5 space-y-3">
        {!list.length && <p className="rounded-2xl border border-dashed p-8 text-center text-muted-foreground">No program matches “{q}”.</p>}
        {list.map((c) => { const open = !shut[c.name] || !!q; const d = c.items.filter((e) => learned[e.path]).length; return (
          <section key={c.name} className="overflow-hidden rounded-xl border bg-card">
            <h2><button aria-expanded={open} onClick={() => setShut({ ...shut, [c.name]: open })} className="flex w-full items-center gap-3 px-4 py-3.5 text-left hover:bg-muted/40"><span className="font-display font-semibold">{c.name}</span><span className="font-mono text-xs text-muted-foreground">{d ? `${d} / ` : ""}{c.items.length}</span><ChevronDown className={cn("ml-auto size-4 text-muted-foreground transition-transform", open && "rotate-180")} /></button></h2>
            <AnimatePresence initial={false}>{open && <motion.div initial={{ height: 0 }} animate={{ height: "auto" }} exit={{ height: 0 }} transition={{ duration: 0.25, ease: [0.3, 0.8, 0.3, 1] }} className="overflow-hidden">
              {c.tip && <p className="px-4 pb-3 text-[13px] text-pretty text-muted-foreground">{c.tip}</p>}
              <ul>{c.items.map((e) => { const ok = !!learned[e.path]; return (
                <li key={e.path} className="group flex items-start gap-3 border-t px-4 py-3 transition-colors hover:bg-muted/40">
                  <button aria-pressed={ok} aria-label={ok ? `${e.title}: learned` : `Mark ${e.title} as learned`} onClick={() => toggle(e.path)} className={cn("relative mt-0.5 flex size-5.5 after:absolute after:-inset-2.5 shrink-0 items-center justify-center rounded-md border-2 transition-colors", ok ? "border-done bg-done text-background" : "border-input hover:border-done")}>{ok && <Check className="size-3.5" strokeWidth={3} />}</button>
                  <Link href={learnUrl(e.path)} className="min-w-0 flex-1"><span className="flex flex-wrap items-center gap-x-2 gap-y-1"><span className="font-medium group-hover:underline underline-offset-4">{e.title}</span>{e.type && <span className="rounded px-1.5 py-px font-mono text-[10.5px]" style={{ background: `color-mix(in oklab, ${e.color} 18%, transparent)`, color: `color-mix(in oklab, ${e.color} 50%, var(--foreground))` }}>{e.type}</span>}{e.concept && <span className="flex items-center gap-1 text-[11px] text-muted-foreground"><Sparkles className="size-3" /> concept animation</span>}</span>{e.summary && <span className="mt-0.5 line-clamp-2 block text-[13px] text-muted-foreground">{e.summary}</span>}{e.tc && <span className="mt-1 block font-mono text-[11px] text-muted-foreground">Time {e.tc}{e.sc ? `, space ${e.sc}` : ""}</span>}</Link>
                  <span className="flex shrink-0 gap-1"><Link aria-label={`Visualize ${e.title}`} title="Visualize" href={learnUrl(e.path)} className={cn(buttonVariants({ variant: "ghost", size: "icon-lg" }), "text-primary")}><Play /></Link><Link aria-label={`Practise ${e.title}`} title="Practice" href={learnUrl(e.path, "practice")} className={cn(buttonVariants({ variant: "ghost", size: "icon-lg" }), "text-muted-foreground")}><Swords /></Link></span>
                </li>); })}</ul>
            </motion.div>}</AnimatePresence>
          </section>); })}
      </div>
    </div>
  );
}
