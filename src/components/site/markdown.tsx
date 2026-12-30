import Markdown, { type Components } from "react-markdown";
import remarkGfm from "remark-gfm";
import { paint } from "@/lib/highlight";
import { headings } from "@/lib/notes-core";
import { CodeBox, Mermaid, ProgramBlock } from "./code-block";

const CALL: [RegExp, string][] = [[/^⚠/u, "border-write bg-write/10"], [/^💡/u, "border-read bg-read/10"], [/^🎯/u, "border-call bg-call/10"], [/^🔑/u, "border-done bg-done/10"], [/^📁/u, "border-border bg-muted/50 text-sm"]];
type Hast = { type?: string; value?: string; children?: Hast[]; position?: { start: { line: number } }; tagName?: string; properties?: Record<string, unknown>; data?: { meta?: string } };
const text = (n?: Hast): string => n?.value ?? n?.children?.map(text).join("") ?? "";

export function Notes({ md, skip }: { md: string; skip?: string }) {
  const ids = new Map(headings(md, true).map((h) => [h.line + 1, h.id]));
  const H = (Tag: "h1" | "h2" | "h3" | "h4" | "h5") => function Head({ node, children }: { node?: Hast; children?: React.ReactNode }) { const id = ids.get(node?.position?.start.line ?? -1); return <Tag id={id}>{children}{id && <a href={`#${id}`} className="anchor" aria-label="Link to this section">#</a>}</Tag>; };
  const components = {
    h1: H("h1"), h2: H("h2"), h3: H("h3"), h4: H("h4"), h5: H("h5"),
    blockquote: ({ node, children }: { node?: Hast; children?: React.ReactNode }) => <blockquote className={CALL.find(([r]) => r.test(text(node).trim()))?.[1] ?? ""}>{children}</blockquote>,
    table: ({ children }: { children?: React.ReactNode }) => <div className="my-4 overflow-x-auto rounded-xl border"><table>{children}</table></div>,
    pre: ({ node }: { node?: Hast }) => {
      const c = node?.children?.[0], src = text(c).replace(/\n$/, ""), lang = String((c?.properties?.className as string[] | undefined)?.[0] ?? "").replace("language-", "");
      const file = c?.data?.meta?.match(/file="([^"]+)"/)?.[1];
      if (file) return file === skip ? <p className="rounded-xl border border-dashed px-4 py-3 text-sm text-muted-foreground">This is the program you have open.</p> : <ProgramBlock file={file.replace(/\.cpp$/, "")} />;
      if (lang === "mermaid") return <Mermaid src={src} />;
      return <CodeBox code={src} html={lang === "cpp" ? paint(src) : undefined} lang={lang} />;
    },
  } as unknown as Components;
  return <div className="notes"><Markdown remarkPlugins={[remarkGfm]} components={components}>{md}</Markdown></div>;
}
