import fs from "node:fs";
import { pdfPath } from "@/lib/notes";
export const dynamic = "force-dynamic";
export function GET(req: Request) {
  const f = pdfPath(new URL(req.url).searchParams.get("note") ?? ""); // looked up in the notes list, never used as a path
  if (!f || !fs.existsSync(f)) return new Response("Not found", { status: 404 });
  return new Response(new Uint8Array(fs.readFileSync(f)), { headers: { "content-type": "application/pdf", "content-disposition": "inline" } });
}
