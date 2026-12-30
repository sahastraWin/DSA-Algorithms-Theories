import { notFound } from "next/navigation";
import { Topic, type Cat } from "@/components/site/topic";
import { catalog, findTopic, tipFor, typeColor } from "@/lib/catalog";
import { allNotes } from "@/lib/notes";
type P = { params: Promise<{ slug: string }> };
export async function generateMetadata({ params }: P) { return { title: findTopic((await params).slug)?.name ?? "Topic" }; }
export default async function Page({ params }: P) {
  const t = findTopic((await params).slug); if (!t) notFound();
  const cats = new Map<string, Cat>();
  for (const e of catalog().entries.filter((e) => e.topic === t.id)) { const c = cats.get(e.category) ?? { name: e.category, tip: tipFor(e.category), items: [] }; c.items.push({ ...e, color: typeColor(e.type) }); cats.set(e.category, c); }
  return <Topic topic={t} cats={[...cats.values()]} notes={allNotes().filter((n) => n.topic === t.id).map((n) => ({ slug: n.slug, title: n.title }))} />;
}
