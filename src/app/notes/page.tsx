import Link from "next/link";
import { topics } from "@/lib/catalog";
import { allNotes } from "@/lib/notes";
export const metadata = { title: "Notes" };
export default function Page() {
  const ns = allNotes(), ts = new Map(topics().map((t) => [t.id, t]));
  return (
    <div className="mx-auto max-w-5xl px-5 py-10">
      <h1 className="font-display text-3xl font-bold tracking-tight">Notes</h1><p className="mt-1 max-w-2xl text-muted-foreground">Theory, diagrams and interview answers. Every full program is read from DSA Patterns, so notes and code always match.</p>
      {[...new Set(ns.map((n) => n.group))].map((g) => <section key={g} className="mt-9"><h2 className="mb-3 font-display text-xl font-semibold">{g}</h2><div className="grid gap-2.5 sm:grid-cols-2">{ns.filter((n) => n.group === g).map((n) => { const t = ts.get(n.topic); return <Link key={n.slug} href={`/notes/${n.slug}`} style={{ "--hue": t?.color } as React.CSSProperties} className="topic flex items-center gap-3 rounded-xl border bg-card p-3 transition-colors hover:border-topic"><span className="flex size-9 shrink-0 items-center justify-center rounded-lg bg-topic/12 font-mono font-bold text-topic">{t?.icon}</span><span className="leading-snug font-medium">{n.title}</span></Link>; })}</div></section>)}
    </div>
  );
}
