import type { DocSection } from "./types";

const strip = (s: string) => s.split("\n").map((l) => l.replace(/^\s*\*(?!\/)( |$)/, "").replace(/^\s*[=─━*_\-]{5,}\s*$/, "").trimEnd());
const HEAD = /^\s*(?:[^\w\s(]+\s*)?([A-Z][A-Za-z0-9 /&()'’,.–—+-]{2,70}?)\s*:\s*(.*)$/;
const LABEL = /^(question|problem|intuition|approach|algorithm|example|input|output|time|space|tc|sc|tc \/ sc|complexity|time complexity|space complexity|key|idea|key idea|why|how|note|notes|steps|recurrence|state|transition|base case|constraints|dry run|when to use|pattern|theory|edge cases?|use cases?|applications?)\b/i;

/** Splits the block comments of a program into titled sections. */
export function readDocs(code: string): DocSection[] {
  const out: DocSection[] = [];
  for (const m of code.matchAll(/\/\*([\s\S]*?)\*\//g)) {
    const lines = strip(m[1].replace(/\r/g, ""));
    if (lines.filter((l) => l.trim()).length < 2) continue;
    let cur: { title: string; text: string[] } = { title: "", text: [] };
    const push = () => {
      const pad = Math.min(...cur.text.filter((l) => l.trim()).map((l) => l.match(/^\s*/)![0].length), 40);
      const text = cur.text.map((l) => l.slice(pad)).join("\n").replace(/\n{3,}/g, "\n\n").replace(/^\n+|\s+$/g, "");
      if (text || cur.title) out.push({ title: cur.title, text });
    };
    for (const l of lines) {
      const h = l.match(HEAD);
      const caps = h && /^[^a-z]+$/.test(h[1].replace(/\(.*\)/, ""));
      if (h && l.match(/^\s*/)![0].length <= 4 && (caps || LABEL.test(h[1]))) { push(); cur = { title: h[1].trim(), text: h[2] ? [h[2]] : [] }; }
      else cur.text.push(l);
    }
    push();
  }
  return out;
}

export function complexity(code: string) {
  const f = (re: RegExp) => { const m = code.match(re); return m?.[1].trim().replace(/\s{2,}.*/, "").replace(/\s+[—–-]\s.*$/, "").replace(/[.,;]$/, "").slice(0, 46); };
  const O = String.raw`((?:O|Θ)\((?:[^()]|\([^()]*\))*\))`;
  return { tc: f(new RegExp(String.raw`(?:TC|Time(?: Complexity)?)\b[^\n]{0,24}?` + O, "i")), sc: f(new RegExp(String.raw`(?:SC|Space(?: Complexity)?)\b[^\n]{0,24}?` + O, "i")) };
}
