import { readLocal, str } from "@/lib/guard";
import { traceCpp } from "@/lib/tracer/run";
export const dynamic = "force-dynamic";
export async function POST(req: Request) {
  const r = await readLocal<{ code?: string; stdin?: string; focus?: string }>(req);
  if ("deny" in r) return r.deny;
  const focus = str(r.body.focus);
  return Response.json(await traceCpp(str(r.body.code).replace(/\r\n/g, "\n"), str(r.body.stdin), /^\w*$/.test(focus) ? focus : ""));
}
