import { readLocal, str } from "@/lib/guard";
import { runCpp } from "@/lib/tracer/run";
export const dynamic = "force-dynamic";
export async function POST(req: Request) {
  const r = await readLocal<{ code?: string; stdin?: string }>(req);
  if ("deny" in r) return r.deny;
  return Response.json(await runCpp(str(r.body.code), str(r.body.stdin)));
}
