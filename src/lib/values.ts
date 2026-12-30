// Values as written by tracer/vz.hpp
export type Seq = { t: "vec" | "arr" | "deque" | "list" | "stack" | "queue" | "pq" | "set" | "ref"; n: number; a: Val[] };
export type Val = null | number | boolean | string | { c: string } | { n: string } | { b: string } | { p: number } | Seq | { t: "map"; n: number; m: [Val, Val][] } | { t: "pair"; a: Val[] } | { t: "obj"; f: [string, Val][] } | { t: "more" };

const has = <K extends string>(v: Val | undefined, k: K): v is Extract<Val, Record<K, unknown>> => typeof v === "object" && v !== null && k in v;
export const isSeq = (v: Val | undefined): v is Seq => has(v, "t") && "a" in v && v.t !== "pair";
export const isPair = (v: Val | undefined): v is { t: "pair"; a: Val[] } => has(v, "t") && v.t === "pair";
export const isMap = (v: Val | undefined): v is { t: "map"; n: number; m: [Val, Val][] } => has(v, "t") && v.t === "map";
export const isObj = (v: Val | undefined): v is { t: "obj"; f: [string, Val][] } => has(v, "t") && v.t === "obj";
export const isPtr = (v: Val | undefined): v is { p: number } => has(v, "p");
export const isBits = (v: Val | undefined): v is { b: string } => has(v, "b");
export const isScalar = (v: Val | undefined): boolean => v !== undefined && (v === null || typeof v !== "object" || "c" in v || "n" in v && !("t" in v) || "b" in v);

const BIG: Record<string, string> = { "2147483647": "INT_MAX", "-2147483648": "INT_MIN", "9223372036854775807": "LLONG_MAX", "-9223372036854775808": "LLONG_MIN", "18446744073709551615": "ULLONG_MAX", "1000000000": "1e9", "-1000000000": "-1e9", "1000000000000000000": "1e18", "1061109567": "INF", "4557430888798830399": "INF", inf: "∞", "-inf": "-∞", nan: "NaN" };
const SHORT: Record<string, string> = { INT_MAX: "∞", LLONG_MAX: "∞", INT_MIN: "-∞", LLONG_MIN: "-∞", "1e9": "∞", "-1e9": "-∞", "1e18": "∞", INF: "∞" };

/** Text of a value. `cell` gives the short form used inside small boxes. */
export function fmt(v: Val | undefined, cell = false, depth = 0): string {
  if (v === undefined) return "";
  if (v === null) return cell ? "∅" : "null";
  if (typeof v === "number") { const s = String(Number.isInteger(v) ? v : +v.toFixed(4)); const b = BIG[s]; return b ? (cell ? SHORT[b] ?? b : b) : s; }
  if (typeof v === "boolean") return cell ? (v ? "T" : "F") : String(v);
  if (typeof v === "string") return cell ? v : `"${v}"`;
  if ("c" in v) return cell ? v.c.replace("\u0000", "·").replace(" ", "␣") : `'${v.c.replace("\u0000", "\\0")}'`;
  if ("b" in v) return v.b;
  if ("p" in v) return v.p ? `→#${v.p}` : "→?";
  if (!("t" in v)) { const b = BIG[v.n]; return b ? (cell ? SHORT[b] ?? b : b) : v.n; }
  if (depth > 3) return "…";
  if (v.t === "pair") return `(${v.a.map((x) => fmt(x, cell, depth + 1)).join(", ")})`;
  if (v.t === "map") return `{${v.m.slice(0, 6).map(([k, x]) => `${fmt(k, true)}: ${fmt(x, true, depth + 1)}`).join(", ")}${v.n > 6 ? ", …" : ""}}`;
  if (v.t === "obj") return `{${v.f.slice(0, 5).map(([k, x]) => `${k}: ${fmt(x, true, depth + 1)}`).join(", ")}${v.f.length > 5 ? ", …" : ""}}`;
  if (v.t === "more") return "…";
  if (v.t === "ref") return fmt(v.a[0], cell, depth);
  return `[${v.a.slice(0, 10).map((x) => fmt(x, true, depth + 1)).join(", ")}${v.n > 10 ? ", …" : ""}]`;
}

export function num(v: Val | undefined): number | undefined {
  if (typeof v === "number") return v;
  if (typeof v === "boolean") return +v;
  if (v && typeof v === "object") { if ("c" in v) return v.c.charCodeAt(0); if ("n" in v && !("t" in v)) { const x = Number(v.n); return Number.isNaN(x) ? undefined : x; } }
  return undefined;
}

export function same(a: Val | undefined, b: Val | undefined): boolean {
  if (a === b) return true;
  if (typeof a !== "object" || typeof b !== "object" || !a || !b) return false;
  return JSON.stringify(a) === JSON.stringify(b);
}

/** How many cells of a long array are worth drawing: up to the last one that is not the filler value. */
export function used(v: Seq, atLeast = 0): number {
  if (v.a.length <= 14 && v.n === v.a.length) return v.a.length;
  const fill = JSON.stringify(v.a.at(-1)); let k = v.a.length;
  while (k > 0 && JSON.stringify(v.a[k - 1]) === fill) k--;
  return Math.min(v.a.length, Math.max(k + 1, atLeast + 1, v.n > 60 ? 8 : Math.min(12, v.a.length)));
}
