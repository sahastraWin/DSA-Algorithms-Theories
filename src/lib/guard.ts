import "server-only";

// This site compiles and runs C++ on your computer, so only pages served by this site,
// opened on this computer, may ask for it. Other websites and other machines are refused.
const LOCAL = /^(localhost|127\.0\.0\.1|\[::1\])(:\d+)?$/;
export async function readLocal<T>(req: Request, maxBytes = 300_000): Promise<{ body: T } | { deny: Response }> {
  const host = req.headers.get("host") ?? "", origin = req.headers.get("origin");
  const no = (m: string, s = 403) => ({ deny: Response.json({ error: m }, { status: s }) });
  if (!LOCAL.test(host)) return no("Running code is allowed on localhost only.");
  if (!origin || !/^https?:$/.test(new URL(origin).protocol) || new URL(origin).host !== host) return no("Cross-site request refused.");
  if (!req.headers.get("content-type")?.startsWith("application/json")) return no("Send JSON.", 415);
  const text = await req.text();
  if (text.length > maxBytes) return no("The program is too large.", 413);
  try { return { body: JSON.parse(text) as T }; } catch { return no("Invalid JSON.", 400); }
}
export const str = (x: unknown) => (typeof x === "string" ? x : "");
