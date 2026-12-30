import Link from "next/link";
import { notFound } from "next/navigation";
import { CodeBox } from "@/components/site/code-block";
import { Notes } from "@/components/site/markdown";
import { Workspace, type Mode } from "@/components/workspace/workspace";
import { catalog, program, slugOf, topics } from "@/lib/catalog";
import { noteFor } from "@/lib/notes";
import { practice } from "@/lib/practice";
import type { DocSection } from "@/lib/types";
type P = { params: Promise<{ path: string[] }>; searchParams: Promise<{ mode?: string }> };
const key = (p: string[]) => p.map(decodeURIComponent).join("/");
export async function generateMetadata({ params }: P) { const k = key((await params).path); return { title: catalog().entries.find((e) => e.path === k)?.title ?? "Program" }; }

function Brief({ docs, summary, path, tc, sc, stdin }: { docs: DocSection[]; summary: string; path: string; tc?: string; sc?: string; stdin: string }) {
  const show = docs.filter((d) => d.text && !(!d.title && d.text.length < 80 && d.text === d.text.toUpperCase()));
  return (
    <div className="space-y-5">
      {summary && <p className="text-base leading-relaxed">{summary}</p>}
      {(tc || sc) && <p className="font-mono text-sm text-muted-foreground">{tc && <>Time {tc}</>}{tc && sc && <span className="px-2">·</span>}{sc && <>Space {sc}</>}</p>}
      {show.map((d, i) => <section key={i}>{d.title && <h3 className="mb-1.5 font-display font-semibold">{d.title.length > 3 && d.title === d.title.toUpperCase() ? d.title[0] + d.title.slice(1).toLowerCase() : d.title}</h3>}{/\n {3,}|[│┌└→]|[/\\] *[/\\]|\|.*\|/.test(d.text) ? <pre className="overflow-x-auto rounded-xl border bg-(--code-bg) p-3 font-mono text-[12.5px] leading-relaxed">{d.text}</pre> : <div className="text-[15px] leading-relaxed whitespace-pre-line text-foreground/90">{d.text}</div>}</section>)}
      {stdin && <section><h3 className="mb-1 font-display font-semibold">Sample input</h3><CodeBox code={stdin.trimEnd()} /></section>}
      <p className="font-mono text-xs break-all text-muted-foreground">DSA Patterns/{path}.cpp</p>
    </div>
  );
}

export default async function Page({ params, searchParams }: P) {
  const k = key((await params).path), q = program(k); if (!q) notFound();
  const m = (await searchParams).mode; const { entry, code } = q; const t = topics().find((x) => x.id === entry.topic)!;
  const pr = practice(code), nt = noteFor(k + ".cpp");
  return <Workspace key={k + code.length + ":" + catalogKey(code)} entry={entry} topic={{ ...t, slug: slugOf(t.id) }} code={code} stdin={q.stdin} concept={q.concept} prev={q.prev} next={q.next} gapCount={pr.gapCount}
    mode={(m === "practice" || m === "notes" ? m : "visualize") as Mode}
    starts={{ blank: pr.blank, gaps: pr.gaps, scratch: "#include <bits/stdc++.h>\nusing namespace std;\n\nint main() {\n    \n    return 0;\n}\n" }}
    brief={<Brief docs={q.docs} summary={entry.summary} path={entry.path} tc={entry.tc} sc={entry.sc} stdin={q.stdin} />}
    notes={nt ? <><p className="mb-4 text-sm text-muted-foreground">From <Link className="text-(--acc) underline underline-offset-4" href={`/notes/${nt.ref.slug}#${nt.ref.id}`}>{nt.ref.title}</Link></p><Notes md={nt.md} skip={k + ".cpp"} /></> : null} />;
}
const catalogKey = (s: string) => { let h = 0; for (let i = 0; i < s.length; i++) h = (h * 31 + s.charCodeAt(i)) | 0; return h; };
