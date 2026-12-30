import { program } from "@/lib/catalog";
import { paint } from "@/lib/highlight";
export const dynamic = "force-dynamic";
export function GET(req: Request) {
  const p = program((new URL(req.url).searchParams.get("p") ?? "").replace(/\.cpp$/, ""));
  return p ? Response.json({ code: p.code, html: paint(p.code), title: p.entry.title }) : Response.json({ error: "Not found" }, { status: 404 });
}
