"use client";
import confetti from "canvas-confetti";
import { CheckCircle2, CircleX, Eye, FlaskConical, Lightbulb, Play, RotateCcw, Workflow } from "lucide-react";
import { motion } from "motion/react";
import { useState } from "react";
import { toast } from "sonner";
import { Button } from "@/components/ui/button";
import { ResizableHandle, ResizablePanel, ResizablePanelGroup } from "@/components/ui/resizable";
import { Textarea } from "@/components/ui/textarea";
import { post } from "@/lib/api";
import { useStore } from "@/lib/store";
import type { RunResult } from "@/lib/types";
import { cn } from "@/lib/utils";
import { Editor } from "./editor";

export type Level = "blank" | "gaps" | "scratch";
const clean = (s: string) => s.replace(/\r/g, "").split("\n").map((l) => l.trimEnd()).join("\n").trimEnd();

export function PracticePanel({ path, starts, gapCount, stdin, expected, onDry }: { path: string; starts: Record<Level, string>; gapCount: number; stdin: string; expected: string | null; onDry: (code: string, stdin: string) => void }) {
  const [level, setLevel] = useState<Level>("blank"); const [inp, setInp] = useState(stdin);
  const drafts = useStore((s) => s.drafts), draft = useStore((s) => s.draft), solve = useStore((s) => s.solve);
  const key = `${path}#${level}`, code = drafts[key] ?? starts[level];
  const [busy, setBusy] = useState<"run" | "check" | null>(null); const [res, setRes] = useState<{ r: RunResult; check: boolean; pass?: boolean; at?: number } | null>(null);
  const run = async (check: boolean) => {
    setBusy(check ? "check" : "run");
    try {
      const r = await post<RunResult>("/api/run", { code, stdin: check ? stdin : inp });
      const a = clean(r.out).split("\n"), b = clean(expected ?? "").split("\n"); const pass = check && r.ok && expected !== null && a.join("\n") === b.join("\n");
      setRes({ r, check, pass, at: check && r.ok && !pass ? b.findIndex((l, i) => l !== a[i]) : undefined });
      if (pass) { solve(path); toast.success("Correct! Marked as learned."); if (!matchMedia("(prefers-reduced-motion: reduce)").matches) confetti({ particleCount: 90, spread: 75, origin: { x: 0.75, y: 0.75 } }); }
    } catch (e) { toast.error(String((e as Error).message)); } finally { setBusy(null); }
  };
  const L: [Level, string, string][] = [["blank", "Write the functions", "The function bodies are empty. main() stays, so the tests are ready."], ["gaps", "Fill the gaps", `${gapCount} key lines are missing.`], ["scratch", "From scratch", "Only an empty main()."]];
  return (
    <ResizablePanelGroup orientation="vertical">
      <ResizablePanel defaultSize="66%" minSize="25%">
        <div className="flex h-full flex-col">
          <div className="flex flex-wrap items-center gap-1.5 border-b px-3 py-2">
            <div role="radiogroup" aria-label="Practice level" className="flex rounded-lg bg-muted p-0.5">{L.map(([k, n, t]) => <button key={k} role="radio" aria-checked={level === k} title={t} disabled={k === "gaps" && !gapCount} onClick={() => { setLevel(k); setRes(null); }} className={cn("relative rounded-md px-2.5 py-1 text-xs font-medium text-muted-foreground transition-colors disabled:opacity-40", level === k && "text-foreground")}>{level === k && <motion.span layoutId="lvl" className="absolute inset-0 rounded-md bg-background shadow-sm" transition={{ type: "spring", stiffness: 500, damping: 38 }} />}<span className="relative">{n}</span></button>)}</div>
            <span className="flex-1" />
            {drafts[key] !== undefined && <Button size="sm" variant="ghost" onClick={() => { draft(key, null); setRes(null); toast("Started again", { action: { label: "Undo", onClick: () => draft(key, code) } }); }}><RotateCcw /> Reset</Button>}
            <Button size="sm" variant="outline" onClick={() => onDry(code, inp)}><Workflow /> Dry run mine</Button>
            <Button size="sm" variant="outline" disabled={!!busy} onClick={() => run(false)}><Play /> {busy === "run" ? "Running…" : "Run"}</Button>
            <Button size="sm" disabled={!!busy || expected === null} onClick={() => run(true)}><FlaskConical /> {busy === "check" ? "Checking…" : "Check"}</Button>
          </div>
          <div className="min-h-0 flex-1"><Editor key={key} label="Your solution" value={code} onChange={(v) => draft(key, v)} /></div>
        </div>
      </ResizablePanel>
      <ResizableHandle withHandle />
      <ResizablePanel defaultSize="34%" minSize="12%">
        <div className="h-full overflow-auto p-3 text-sm">
          {!res ? <div className="space-y-2 text-muted-foreground"><p className="flex items-center gap-2"><Lightbulb className="size-4 text-write" /> {L.find(([k]) => k === level)![2]}</p><p>Run shows your output. Check compares it with the output of the original program.</p></div>
            : res.r.stage !== "run" ? <><h3 className="mb-2 flex items-center gap-2 font-semibold text-miss"><CircleX className="size-4" /> {res.r.stage === "setup" ? "The compiler is missing" : "It does not compile yet"}</h3><pre className="overflow-x-auto font-mono text-xs whitespace-pre-wrap">{res.r.err}</pre></>
            : <>
              {res.check && <h3 className={cn("mb-2 flex items-center gap-2 font-semibold", res.pass ? "text-done" : "text-miss")}>{res.pass ? <><CheckCircle2 className="size-4" /> Your output matches the original program</> : <><CircleX className="size-4" /> {res.r.ok ? `Different from line ${(res.at ?? 0) + 1} of the output` : "Your program stopped early"}</>}</h3>}
              {res.r.timedOut && <p className="mb-2 text-miss">Stopped after 10 seconds. Check for an endless loop.</p>}
              {!res.r.ok && !res.r.timedOut && <p className="mb-2 text-miss">The program crashed (exit code {res.r.code}).</p>}
              <div className={cn("grid gap-3", res.check && !res.pass && "sm:grid-cols-2")}>
                <Out title="Your output" text={res.r.out} bad={res.at} />
                {res.check && !res.pass && <Out title="Expected output" text={expected ?? ""} bad={res.at} />}
              </div>
            </>}
          {stdin && <details className="mt-3"><summary className="cursor-pointer text-xs text-muted-foreground">Input for Run</summary><Textarea aria-label="Program input" value={inp} onChange={(e) => setInp(e.target.value)} className="mt-1 font-mono text-xs" /></details>}
        </div>
      </ResizablePanel>
    </ResizablePanelGroup>
  );
}
function Out({ title, text, bad }: { title: string; text: string; bad?: number }) {
  return <div className="min-w-0"><div className="mb-1 text-xs text-muted-foreground">{title}</div><pre className="overflow-auto rounded-lg border bg-(--code-bg) p-2 font-mono text-xs leading-5">{clean(text).split("\n").slice(0, 400).map((l, i) => <div key={i} className={i === bad ? "bg-miss/20" : ""}>{l || " "}</div>)}</pre></div>;
}
export function Reveal({ children }: { children: React.ReactNode }) {
  const [on, set] = useState(false);
  if (on) return <>{children}</>;
  return <div className="flex h-full flex-col items-center justify-center gap-3 p-8 text-center"><Eye className="size-8 text-muted-foreground" /><p className="max-w-xs text-sm text-muted-foreground">Try it yourself first. Notes and the dry run can give you a hint without showing the code.</p><Button variant="outline" onClick={() => set(true)}>Show the solution</Button></div>;
}
