import { ArrowLeft, ArrowRight, FileText, List } from "lucide-react";
import Link from "next/link";
import { notFound } from "next/navigation";
import { Notes } from "@/components/site/markdown";
import { ReadingBar, Toc } from "@/components/site/toc";
import { buttonVariants } from "@/components/ui/button";
import { slugOf, topics } from "@/lib/catalog";
import { allNotes, note } from "@/lib/notes";
import { cn } from "@/lib/utils";
type P = { params: Promise<{ slug: string }> };
export async function generateMetadata({ params }: P) { const s = (await params).slug; return { title: allNotes().find((n) => n.slug === s)?.title ?? "Note" }; }
export default async function Page({ params }: P) {
  const s = (await params).slug, n = note(s); if (!n) notFound();
  const all = allNotes(), i = all.findIndex((x) => x.slug === s), t = topics().find((x) => x.id === n.meta.topic); const hs = n.headings.map(({ id, text, level }) => ({ id, text, level }));
  return (
    <div className="mx-auto grid max-w-[1500px] gap-8 px-5 py-8 lg:grid-cols-[210px_minmax(0,1fr)] xl:grid-cols-[210px_minmax(0,1fr)_260px]">
      <ReadingBar />
      <aside className="hidden lg:block"><nav aria-label="All notes" data-scroll className="sticky top-20 max-h-[calc(100dvh-7rem)] overflow-auto text-[13px]">{[...new Set(all.map((x) => x.group))].map((g) => <div key={g} className="mb-4"><p className="mb-1 font-medium">{g}</p>{all.filter((x) => x.group === g).map((x) => <Link key={x.slug} href={`/notes/${x.slug}`} aria-current={x.slug === s ? "page" : undefined} className={cn("block rounded-md px-2 py-1 leading-snug text-muted-foreground hover:bg-muted hover:text-foreground", x.slug === s && "bg-(--acc)/15 text-foreground")}>{x.title}</Link>)}</div>)}</nav></aside>
      <article className="mx-auto w-full max-w-3xl min-w-0">
        <div className="mb-6 flex flex-wrap gap-2">{t && <Link href={`/topic/${slugOf(t.id)}`} className={buttonVariants({ variant: "outline", size: "sm" })}>{t.name} programs</Link>}{n.pdf && <a href={`/api/pdf?note=${s}`} target="_blank" className={buttonVariants({ variant: "outline", size: "sm" })}><FileText /> PDF</a>}</div>
        <details className="mb-6 rounded-xl border p-3 xl:hidden"><summary className="flex cursor-pointer items-center gap-2 text-sm font-medium"><List className="size-4" /> On this page</summary><div className="mt-2"><Toc items={hs} /></div></details>
        <Notes md={n.md} />
        <div className="mt-14 flex flex-wrap justify-between gap-3 border-t pt-6">{all[i - 1] ? <Link href={`/notes/${all[i - 1].slug}`} className={cn(buttonVariants({ variant: "outline" }), "max-w-full min-w-0 shrink")}><ArrowLeft /> <span className="truncate">{all[i - 1].title}</span></Link> : <span />}{all[i + 1] && <Link href={`/notes/${all[i + 1].slug}`} className={cn(buttonVariants({ variant: "outline" }), "max-w-full min-w-0 shrink")}><span className="truncate">{all[i + 1].title}</span> <ArrowRight /></Link>}</div>
      </article>
      <aside className="hidden xl:block"><div className="sticky top-20"><Toc items={hs} /></div></aside>
    </div>
  );
}
