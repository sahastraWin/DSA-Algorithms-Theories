"use client";
import { ArrowLeft, ArrowRight, Check, ChevronRight, Clapperboard, GitFork, Info, Play, RotateCcw, Sparkles, Table2 } from "lucide-react";
import { motion } from "motion/react";
import Link from "next/link";
import { usePathname, useRouter } from "next/navigation";
import { useCallback, useEffect, useRef, useState, type ReactNode } from "react";
import { toast } from "sonner";
import { ConceptAnimation } from "@/components/legacy/concept";
import { learnUrl } from "@/components/site/code-block";
import { Button, buttonVariants } from "@/components/ui/button";
import { ResizableHandle, ResizablePanel, ResizablePanelGroup } from "@/components/ui/resizable";
import { Skeleton } from "@/components/ui/skeleton";
import { Textarea } from "@/components/ui/textarea";
import { useMedia } from "@/hooks/use-media";
import { post } from "@/lib/api";
import { useStore } from "@/lib/store";
import type { Entry, TopicInfo, TraceResult } from "@/lib/types";
import { Pick } from "@/components/site/pick";
import { cn } from "@/lib/utils";
import { Editor } from "./editor";
import { CallStack, CallTree, Controls, DryRunTable, SayCard, StageTab, useKeys, usePlayer, type Player } from "./player";
import { PracticePanel, Reveal, type Level } from "./practice";

type Props = { entry: Entry; topic: TopicInfo & { slug: string }; code: string; stdin: string; concept: unknown; starts: Record<Level, string>; gapCount: number; prev: Entry | null; next: Entry | null; notes: ReactNode; brief: ReactNode; mode: Mode };
export type Mode = "visualize" | "practice" | "notes";
const MODES: [Mode, string][] = [["visualize", "Visualize"], ["practice", "Practice"], ["notes", "Notes"]];

function Tabs<T extends string>({ id, items, value, on }: { id: string; items: [T, string, ReactNode?][]; value: T; on: (v: T) => void }) {
  return <div role="tablist" className="flex gap-0.5 overflow-x-auto border-b px-2">{items.map(([k, n, ic]) => <button key={k} role="tab" aria-selected={value === k} onClick={() => on(k)} className={cn("relative flex shrink-0 items-center gap-1.5 px-3 py-2.5 text-[13px] font-medium text-muted-foreground transition-colors hover:text-foreground [&_svg]:size-3.5", value === k && "text-foreground")}>{ic}{n}{value === k && <motion.span layoutId={id} className="absolute inset-x-2 -bottom-px h-0.5 rounded bg-(--acc)" />}</button>)}</div>;
}

function VizPane({ p, busy, concept, bits, trace, onFocus, focus, id }: { p: Player; busy: boolean; concept: unknown; bits: boolean; trace: TraceResult | null; onFocus: (f: string) => void; focus: string; id: string }) {
  const [tab, setTab] = useState<"stage" | "table" | "tree" | "concept">("stage");
  const fns = [...new Set((trace?.fns ?? []).map((f) => f.name))].filter((f) => f !== "main");
  const items: [typeof tab, string, ReactNode][] = [["stage", "Animation", <Clapperboard key="a" />], ["table", "Dry-run table", <Table2 key="b" />], ["tree", "Call tree", <GitFork key="c" />]];
  if (concept) items.push(["concept", "Concept", <Sparkles key="d" />]);
  return (
    <div className="flex h-full min-w-0 flex-col">
      <div className="flex items-center justify-between border-b [&>div:first-child]:border-0">
        <Tabs id={id} items={items} value={tab} on={setTab} />
        {fns.length > 0 && tab !== "concept" && <div className="hidden shrink-0 items-center gap-2 pr-4 text-xs text-muted-foreground lg:flex"><span aria-hidden>Record</span><Pick label="Record" className="max-w-44" value={focus} on={onFocus} items={[{ value: "", label: "whole program" }, ...fns.map((f) => ({ value: f, label: `only ${f}()` }))]} /></div>}
      </div>
      {tab === "concept" ? <div className="min-h-0 flex-1"><ConceptAnimation anim={concept} dark /></div>
        : busy || !trace ? <div className="space-y-3 p-4" role="status"><p className="text-sm text-muted-foreground">Compiling and recording the dry run…</p><Skeleton className="h-16" /><div className="flex gap-2">{[1, 2, 3, 4, 5, 6].map((k) => <Skeleton key={k} className="size-11" />)}</div><Skeleton className="h-40" /></div>
        : !p.tl ? <div className="overflow-auto p-4"><h2 className="font-semibold text-miss">{trace.stage === "setup" ? "The compiler is missing" : trace.stage === "compile" ? "This code does not compile" : focus ? `${focus}() is never called in this run` : "Nothing was recorded"}</h2><pre className="mt-2 font-mono text-xs whitespace-pre-wrap text-muted-foreground">{trace.err || (focus ? "Choose the whole program in the Record menu." : "")}</pre></div>
        : <>
            {tab !== "table" && <SayCard p={p} />}
            {tab === "stage" && <CallStack p={p} />}
            <div className="min-h-0 flex-1 overflow-auto">{tab === "stage" ? <StageTab p={p} bits={bits} /> : tab === "table" ? <DryRunTable p={p} /> : <CallTree p={p} />}</div>
            {trace.timedOut && <p className="flex gap-2 border-t bg-miss/10 px-3 py-2 text-xs"><Info className="size-4 shrink-0" /> The program ran longer than 10 seconds and was stopped. The recorded steps are still shown.</p>}
            {trace.capped && <p className="flex gap-2 border-t bg-write/10 px-3 py-2 text-xs"><Info className="size-4 shrink-0 text-write" /> This run is long, so the first {p.n} steps are recorded.{fns.length ? " To see a later part, record only one function." : " Use a smaller input to see it all."}</p>}
            <Controls p={p} />
          </>}
    </div>
  );
}

function Output({ p, trace }: { p: Player; trace: TraceResult | null }) {
  const ref = useRef<HTMLPreElement>(null); const [all, setAll] = useState(false);
  const txt = trace ? (all || !p.step || p.i === p.n - 1 ? trace.out : trace.out.slice(0, p.step.out)) : "";
  useEffect(() => { ref.current?.scrollTo({ top: 1e9 }); }, [txt]);
  return <div className="flex h-full flex-col"><div className="flex items-center justify-between px-3 pt-2 text-xs text-muted-foreground"><span>Output up to this step</span><button className="hover:text-foreground" onClick={() => setAll(!all)}>{all ? "Follow the steps" : "Show all output"}</button></div><pre ref={ref} className="min-h-0 flex-1 overflow-auto px-3 py-1.5 font-mono text-xs leading-5" tabIndex={0} aria-label="Program output">{txt || <span className="text-muted-foreground">Nothing printed yet.</span>}</pre></div>;
}

export function Workspace(q: Props) {
  const { entry } = q; const router = useRouter(), path = usePathname(); const [mode, setMode] = useState<Mode>(q.mode); const wide = useMedia("(min-width: 900px)");
  const [code, setCode] = useState(q.code), [stdin, setStdin] = useState(q.stdin), [focus, setFocus] = useState("");
  const [trace, setTrace] = useState<TraceResult | null>(null), [shown, setShown] = useState(q.code), [shownIn, setShownIn] = useState(q.stdin), [busy, setBusy] = useState(true), [expected, setExpected] = useState<string | null>(null);
  const [mine, setMine] = useState<{ code: string; trace: TraceResult | null } | null>(null);
  const [left, setLeft] = useState<"code" | "notes">("code"), [ptab, setPtab] = useState<"brief" | "notes" | "dry" | "mine" | "solution">("brief");
  const learned = useStore((s) => s.learned[entry.path]), toggle = useStore((s) => s.toggle), visit = useStore((s) => s.visit);
  const seq = useRef(0);
  const record = useCallback(async (c: string, i: string, f: string) => {
    const n = ++seq.current; setBusy(true);
    try { const r = await post<TraceResult>("/api/trace", { code: c, stdin: i, focus: f }); if (n !== seq.current) return; setTrace(r); setShown(c); setShownIn(i); if (r.stage === "run" && c === q.code && i === q.stdin) setExpected(r.out); }
    catch (e) { if (n === seq.current) toast.error((e as Error).message); } finally { if (n === seq.current) setBusy(false); }
  }, [q.code, q.stdin]);
  useEffect(() => { const t = setTimeout(() => record(q.code, q.stdin, "")); visit(entry.path); return () => clearTimeout(t); }, [record, q.code, q.stdin, entry.path, visit]);
  const p = usePlayer(trace, shown), mp = usePlayer(mine?.trace ?? null, mine?.code ?? "");
  useKeys(mode === "practice" && ptab === "mine" ? mp : p, mode !== "notes");
  const change = (m: Mode) => { setMode(m); router.replace(m === "visualize" ? path : `${path}?mode=${m}`, { scroll: false }); };
  const dirty = code !== shown || stdin !== shownIn; const edited = code !== q.code || stdin !== q.stdin;
  const bits = entry.topic === "Bit Manipulation" || /bitmask|SOS/i.test(entry.path);
  const needsIn = /\bcin\s*>>|getline\s*\(\s*cin|\bscanf\b/.test(code);
  const s = p.step;
  const viz = (pp: Player, tr: TraceResult | null, b: boolean, id: string) => <VizPane id={id} p={pp} trace={tr} busy={b} concept={id === "mine" ? null : q.concept} bits={bits} focus={id === "mine" ? "" : focus} onFocus={(f) => { setFocus(f); record(code, stdin, f); }} />;
  const dir = wide ? "horizontal" : "vertical";

  return (
    <div className="flex h-[calc(100dvh-3.5rem)] flex-col" >
      <div className="flex flex-wrap items-center gap-x-3 gap-y-2 border-b px-3 py-2">
        <nav aria-label="Breadcrumb" className="flex min-w-0 flex-1 items-center gap-1 text-sm max-sm:basis-full">
          <Link href={`/topic/${q.topic.slug}`} style={{ "--hue": q.topic.color } as React.CSSProperties} className="topic flex shrink-0 items-center gap-2 rounded-md text-muted-foreground hover:text-foreground"><span aria-hidden className="flex size-7 items-center justify-center rounded-md bg-topic/15 font-mono text-xs font-bold text-topic">{q.topic.icon}</span><span className="max-lg:sr-only">{q.topic.name}</span></Link><ChevronRight className="size-3.5 shrink-0 text-muted-foreground max-sm:hidden" />
          <h1 className="truncate font-display text-lg font-semibold">{entry.title}</h1>
          {entry.tc && <span className="ml-1 hidden shrink-0 rounded-md bg-muted px-1.5 py-0.5 font-mono text-[11px] text-muted-foreground lg:inline">Time {entry.tc}</span>}
          {entry.sc && <span className="hidden shrink-0 rounded-md bg-muted px-1.5 py-0.5 font-mono text-[11px] text-muted-foreground lg:inline">Space {entry.sc}</span>}
        </nav>
        <div role="radiogroup" aria-label="Mode" className="flex rounded-[calc(var(--radius-lg)+4px)] bg-muted p-1">{MODES.map(([k, n]) => <button key={k} role="radio" aria-checked={mode === k} onClick={() => change(k)} className={cn("relative rounded-lg px-4 py-1.5 text-sm font-medium text-muted-foreground transition-colors", mode === k ? "text-(--on-acc)" : "hover:text-foreground")}>{mode === k && <motion.span layoutId="mode" className="absolute inset-0 rounded-lg bg-(--acc)" transition={{ type: "spring", stiffness: 480, damping: 36 }} />}<span className="relative">{n}</span></button>)}</div>
        <div className="flex items-center gap-1">
          <Button size="sm" variant={learned ? "secondary" : "outline"} aria-pressed={!!learned} onClick={() => toggle(entry.path)}><Check className={learned ? "text-done" : ""} /> {learned ? "Learned" : "Mark learned"}</Button>
          {q.prev && <Link aria-label={`Previous: ${q.prev.title}`} title={q.prev.title} href={learnUrl(q.prev.path, mode === "visualize" ? undefined : mode)} className={buttonVariants({ variant: "ghost", size: "icon-sm" })}><ArrowLeft /></Link>}
          {q.next && <Link aria-label={`Next: ${q.next.title}`} title={q.next.title} href={learnUrl(q.next.path, mode === "visualize" ? undefined : mode)} className={buttonVariants({ variant: "ghost", size: "icon-sm" })}><ArrowRight /></Link>}
        </div>
      </div>

      {mode === "notes" ? <div className="flex-1 overflow-auto"><div className="mx-auto max-w-3xl px-5 py-8">{q.brief}<div className="mt-8">{q.notes}</div></div></div>
      : mode === "practice" ? (
        <ResizablePanelGroup key={"p" + dir} orientation={dir} className="min-h-0 flex-1">
          <ResizablePanel defaultSize="46%" minSize="22%">
            <div className="flex h-full flex-col">
              <Tabs id="pt" items={[["brief", "Problem"], ["notes", "Notes"], ["dry", "Dry run"], ...(mine ? [["mine", "My dry run"] as ["mine", string]] : []), ["solution", "Solution"]]} value={ptab} on={setPtab} />
              <div className="min-h-0 flex-1 overflow-auto">{ptab === "brief" ? <div className="p-5">{q.brief}</div> : ptab === "notes" ? <div className="p-5">{q.notes}</div> : ptab === "dry" ? viz(p, trace, busy, "dry") : ptab === "mine" ? viz(mp, mine!.trace, !mine!.trace, "mine") : <Reveal><Editor label="Solution" value={q.code} readOnly /></Reveal>}</div>
            </div>
          </ResizablePanel>
          <ResizableHandle withHandle />
          <ResizablePanel defaultSize="54%" minSize="25%"><PracticePanel path={entry.path} starts={q.starts} gapCount={q.gapCount} stdin={q.stdin} expected={expected} onDry={async (c, i) => { setMine({ code: c, trace: null }); setPtab("mine"); try { const r = await post<TraceResult>("/api/trace", { code: c, stdin: i }); setMine({ code: c, trace: r }); } catch (e) { toast.error((e as Error).message); } }} /></ResizablePanel>
        </ResizablePanelGroup>
      ) : (
        <ResizablePanelGroup key={"v" + dir} orientation={dir} className="min-h-0 flex-1">
          <ResizablePanel defaultSize={wide ? "44%" : "38%"} minSize="18%">
            <ResizablePanelGroup orientation="vertical">
              <ResizablePanel defaultSize={wide ? "74%" : "100%"} minSize="20%">
                <div className="flex h-full flex-col">
                  <div className="flex items-center justify-between border-b [&>div:first-child]:border-0">
                    <Tabs id="lt" items={[["code", "Code"], ["notes", "Notes"]]} value={left} on={setLeft} />
                    <div className="flex items-center gap-1 pr-2">
                      {edited && <Button size="sm" variant="ghost" onClick={() => { setCode(q.code); setStdin(q.stdin); record(q.code, q.stdin, focus); }}><RotateCcw /> Original</Button>}
                      <Button size="sm" variant={dirty ? "default" : "outline"} disabled={busy} onClick={() => record(code, stdin, focus)} title="Compile this code and record it again" ><Play /> {busy ? "Running…" : "Run"}</Button>
                    </div>
                  </div>
                  <div className="min-h-0 flex-1">{left === "code" ? <Editor label="Program" value={code} onChange={setCode} now={dirty ? 0 : s?.line} tone={p.say?.tone} call={s?.frames.at(-1)?.callLine} onLine={p.toLine} /> : <div className="h-full overflow-auto p-5">{q.brief}<div className="mt-6">{q.notes}</div></div>}</div>
                </div>
              </ResizablePanel>
              {wide && <><ResizableHandle withHandle /><ResizablePanel defaultSize="26%" minSize="8%"><div className="flex h-full"><div className="min-w-0 flex-1"><Output p={p} trace={trace} /></div>{needsIn && <label className="flex w-2/5 flex-col border-l px-3 pt-2 text-xs text-muted-foreground">Input<Textarea value={stdin} onChange={(e) => setStdin(e.target.value)} spellCheck={false} className="my-1.5 min-h-0 flex-1 resize-none font-mono text-xs text-foreground" /></label>}</div></ResizablePanel></>}
            </ResizablePanelGroup>
          </ResizablePanel>
          <ResizableHandle withHandle />
          <ResizablePanel defaultSize={wide ? "56%" : "62%"} minSize="28%">{viz(p, trace, busy, "viz")}</ResizablePanel>
        </ResizablePanelGroup>
      )}
      {mode === "visualize" && wide && <p className="flex items-center gap-4 border-t px-4 py-1.5 text-xs text-muted-foreground [&_kbd]:mr-1 [&_kbd]:rounded [&_kbd]:border [&_kbd]:bg-muted [&_kbd]:px-1.5 [&_kbd]:font-mono [&_kbd]:text-[11px] [&_kbd]:text-foreground"><span><kbd>←</kbd><kbd>→</kbd>step</span><span><kbd>Shift →</kbd>skip a call</span><span><kbd>Space</kbd>play</span><span className="ml-auto max-xl:hidden">Click a line number to jump there. Edit the code and press Run to see your version.</span></p>}
    </div>
  );
}
