import { Home, type HomeGroup } from "@/components/site/home";
import { catalog, slugOf, topics } from "@/lib/catalog";
import { allNotes } from "@/lib/notes";

// the same three groups as the folders in DSA Theory and Algorithms
const ORDER: [string, string][] = [["Linear Data Structures", "Values in a row. Start here."], ["Algorithmic Techniques & Math", "Ways of thinking that work on any structure."], ["Non-Linear Data Structures", "Values that branch and connect."]];
export default function Page() {
  const ts = topics().map((t) => ({ ...t, slug: slugOf(t.id) })), of = new Map(allNotes().map((n) => [n.topic, n.group]));
  const groups: HomeGroup[] = ORDER.map(([name, about]) => ({ name, about, topics: ts.filter((t) => of.get(t.id) === name) }));
  const rest = ts.filter((t) => !ORDER.some(([n]) => n === of.get(t.id))); if (rest.length) groups.push({ name: "More topics", about: "Folders without a note yet.", topics: rest });
  return <Home groups={groups.filter((g) => g.topics.length)} entries={catalog().entries.map((e) => ({ p: e.path, t: e.title, topic: e.topic }))} />;
}
