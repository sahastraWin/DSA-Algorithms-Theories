"use client";
import { Check, Copy, Maximize2, Play, Swords } from "lucide-react";
import { useTheme } from "next-themes";
import Link from "next/link";
import { useEffect, useId, useRef, useState } from "react";
import { Button, buttonVariants } from "@/components/ui/button";
import { Skeleton } from "@/components/ui/skeleton";
import { cn } from "@/lib/utils";

export const learnUrl = (p: string, mode?: string) => "/learn/" + p.split("/").map(encodeURIComponent).join("/") + (mode ? `?mode=${mode}` : "");

export function CopyButton({ text }: { text: string }) {
  const [ok, set] = useState(false);
  return <Button variant="ghost" size="icon-sm" aria-label={ok ? "Copied" : "Copy code"} onClick={() => navigator.clipboard.writeText(text).then(() => { set(true); setTimeout(() => set(false), 1500); })}>{ok ? <Check className="text-done" /> : <Copy />}</Button>;
}

export function CodeBox({ code, html, lang }: { code: string; html?: string; lang?: string }) {
  return (
    <div className="group relative my-4 overflow-hidden rounded-xl border bg-(--code-bg)">
      <div className="absolute top-1.5 right-1.5 opacity-0 transition-opacity group-hover:opacity-100 focus-within:opacity-100"><CopyButton text={code} /></div>
      <pre className="overflow-x-auto p-4 font-mono text-[13px] leading-relaxed" tabIndex={0} aria-label={lang === "cpp" ? "C++ code" : "Text block"}>{html ? <code className="hl" dangerouslySetInnerHTML={{ __html: html }} /> : <code>{code}</code>}</pre>
    </div>
  );
}

/** A full program inside the notes. It always shows the file as it is now in DSA Patterns. */
export function ProgramBlock({ file }: { file: string }) {
  const ref = useRef<HTMLDivElement>(null); const [d, set] = useState<{ code: string; html: string; title: string } | "gone" | null>(null); const [all, setAll] = useState(false);
  useEffect(() => {
    const el = ref.current; if (!el) return;
    const o = new IntersectionObserver((e) => { if (!e[0].isIntersecting) return; o.disconnect(); fetch(`/api/code?p=${encodeURIComponent(file)}`).then((r) => (r.ok ? r.json() : "gone")).then(set).catch(() => set("gone")); }, { rootMargin: "900px" });
    o.observe(el); return () => o.disconnect();
  }, [file]);
  return (
    <div ref={ref} className="my-5 overflow-hidden rounded-2xl border">
      <div className="flex flex-wrap items-center justify-between gap-2 border-b bg-muted/40 px-3 py-2">
        <span className="min-w-0 truncate font-mono text-xs text-muted-foreground">{file}.cpp</span>
        <span className="flex items-center gap-1.5">
          <Link href={learnUrl(file)} className={cn(buttonVariants({ size: "sm" }), "no-underline!")}><Play /> Visualize</Link>
          <Link href={learnUrl(file, "practice")} className={cn(buttonVariants({ size: "sm", variant: "outline" }), "no-underline!")}><Swords /> Practice</Link>
          {d && d !== "gone" && <CopyButton text={d.code} />}
        </span>
      </div>
      {d === null ? <div className="space-y-2 p-4" style={{ height: 380 }}>{[70, 45, 60, 35, 50].map((w) => <Skeleton key={w} className="h-3" style={{ width: `${w}%` }} />)}</div>
        : d === "gone" ? <p className="p-4 text-sm text-muted-foreground">This file is no longer in DSA Patterns.</p>
        : <div className="relative bg-(--code-bg)">
            <pre className={cn("overflow-auto p-4 font-mono text-[13px] leading-relaxed", !all && "max-h-[380px] min-h-[380px]")} tabIndex={0} aria-label={`${d.title}, C++ code`}><code className="hl" dangerouslySetInnerHTML={{ __html: d.html }} /></pre>
            {!all && d.code.split("\n").length > 18 && <div className="pointer-events-none absolute inset-x-0 bottom-0 flex justify-center bg-gradient-to-t from-(--code-bg) to-transparent pt-10 pb-3"><Button size="sm" variant="secondary" className="pointer-events-auto" onClick={() => setAll(true)}><Maximize2 /> Show all {d.code.split("\n").length} lines</Button></div>}
          </div>}
    </div>
  );
}

/** Diagrams take their colours from the theme that is on. */
const diagramColours = () => { const c = getComputedStyle(document.documentElement), v = (n: string) => c.getPropertyValue("--" + n).trim(); const fg = v("foreground"), card = v("popover"), soft = v("muted"), line = v("muted-foreground");
  return { darkMode: !!document.querySelector("html.dark,html.chalk"), background: v("card"), primaryColor: card, mainBkg: card, primaryTextColor: fg, textColor: fg, titleColor: fg, primaryBorderColor: v("primary"), nodeBorder: v("primary"), lineColor: line, secondaryColor: soft, tertiaryColor: soft, clusterBkg: soft, clusterBorder: line, edgeLabelBackground: v("background"), noteBkgColor: soft, noteTextColor: fg, noteBorderColor: line, fontSize: "14px" }; };
let queue: Promise<unknown> = Promise.resolve();
export function Mermaid({ src }: { src: string }) {
  const id = "m" + useId().replace(/[^a-zA-Z0-9]/g, ""); const { resolvedTheme } = useTheme(); const [svg, set] = useState<string | null>(null); const [bad, setBad] = useState(false); const ref = useRef<HTMLDivElement>(null);
  useEffect(() => {
    let live = true; const el = ref.current; if (!el) return;
    const draw = () => { queue = queue.then(async () => { if (!live) return; const m = (await import("mermaid")).default; m.initialize({ startOnLoad: false, securityLevel: "strict", theme: "base", fontFamily: "inherit", themeVariables: diagramColours() }); const r = await m.render(id, src); if (live) set(r.svg); }).catch(() => { if (live) setBad(true); }); };
    const o = new IntersectionObserver((e) => { if (e[0].isIntersecting) { o.disconnect(); draw(); } }, { rootMargin: "600px" });
    o.observe(el); return () => { live = false; o.disconnect(); };
  }, [src, id, resolvedTheme]);
  if (bad) return <CodeBox code={src} />;
  return <div ref={ref} role="img" aria-label="Diagram" className="my-5 flex min-h-24 justify-center overflow-x-auto rounded-2xl border bg-card/40 p-4 [&_svg]:max-w-full" dangerouslySetInnerHTML={{ __html: svg ?? "" }} />;
}
