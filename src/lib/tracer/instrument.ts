// Turns a C++ program into one that records its own dry run.
// It is a light statement-level parser, not a full C++ front end. Every inserted
// piece belongs to a group, so run.ts can drop the group when the compiler rejects it.

export type Tok = { t: "id" | "num" | "str" | "p" | "pp"; v: string; s: number; e: number; l: number };
type Ins = { pos: number; text: string; g: number; o: number };
export type Group = { line: number; kind: "decl" | "wrap" | "ret" | "visit" | "frame" | "step" | "brace"; altOf?: number };
export type FnInfo = { name: string; line: number; end: number; params: string[]; bodyStart: number; bodyEnd: number; ret: string; lambda: boolean; cls?: string };
export type Analysis = { ins: Ins[]; groups: Group[]; fns: FnInfo[]; index: Record<string, string[]>; };

const P3 = new Set(["<<=", ">>=", "...", "->*"]);
const P2 = new Set(["::", "->", "++", "--", "<<", "<=", ">=", "==", "!=", "&&", "||", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^="]);

export function lex(src: string): Tok[] {
  const out: Tok[] = [];
  let i = 0, l = 1;
  const n = src.length;
  let bol = true;
  while (i < n) {
    const c = src[i];
    if (c === "\n") { l++; i++; bol = true; continue; }
    if (c === " " || c === "\t" || c === "\r") { i++; continue; }
    if (c === "/" && src[i + 1] === "/") { while (i < n && src[i] !== "\n") i++; continue; }
    if (c === "/" && src[i + 1] === "*") { i += 2; while (i < n && !(src[i] === "*" && src[i + 1] === "/")) { if (src[i] === "\n") l++; i++; } i += 2; continue; }
    const s = i, sl = l;
    if (c === "#" && bol) {
      while (i < n && src[i] !== "\n") { if (src[i] === "\\" && /\r?\n/.test(src.slice(i + 1, i + 3))) { i = src.indexOf("\n", i); l++; } i++; }
      out.push({ t: "pp", v: src.slice(s, i), s, e: i, l: sl }); continue;
    }
    bol = false;
    if (c === "R" && src[i + 1] === '"') {
      const p = src.indexOf("(", i), d = ")" + src.slice(i + 2, p) + '"'; i = src.indexOf(d, p) + d.length;
      for (let k = s; k < i; k++) if (src[k] === "\n") l++;
      out.push({ t: "str", v: src.slice(s, i), s, e: i, l: sl }); continue;
    }
    if (/[A-Za-z_\u0080-\uffff]/.test(c)) { while (i < n && /[\w\u0080-\uffff]/.test(src[i])) i++; out.push({ t: "id", v: src.slice(s, i), s, e: i, l }); continue; }
    if (/\d/.test(c) || (c === "." && /\d/.test(src[i + 1] ?? ""))) { while (i < n && (/[\w.']/.test(src[i]) || (/[+-]/.test(src[i]) && /[eEpP]/.test(src[i - 1]) && !/^0x/i.test(src.slice(s, i))))) i++; out.push({ t: "num", v: src.slice(s, i), s, e: i, l }); continue; }
    if (c === '"' || c === "'") { i++; while (i < n && src[i] !== c) { if (src[i] === "\\") i++; i++; } i++; out.push({ t: "str", v: src.slice(s, i), s, e: i, l }); continue; }
    const t3 = src.slice(i, i + 3), t2 = src.slice(i, i + 2);
    const v = P3.has(t3) && t3 !== ">>=" ? t3 : P2.has(t2) ? t2 : c;
    i += v.length; out.push({ t: "p", v, s, e: i, l });
  }
  return out;
}

const NOT_TYPE = new Set(["return", "delete", "new", "throw", "cout", "cin", "cerr", "if", "else", "for", "while", "do", "switch", "case", "default", "break", "continue", "goto", "using", "typedef", "this", "sizeof", "operator", "co_return", "static_assert"]);
const TYPE_WORDS = new Set(["const", "static", "constexpr", "unsigned", "signed", "long", "short", "int", "char", "bool", "float", "double", "auto", "void", "struct", "class", "typename", "volatile", "register", "inline", "mutable", "enum", "thread_local", "__int128", "wchar_t", "size_t"]);
const OPEN: Record<string, string> = { "(": ")", "[": "]", "{": "}" };

export function instrument(src: string): Analysis {
  const T = lex(src);
  const N = T.length;
  const ins: Ins[] = [];
  const groups: Group[] = [];
  const fns: FnInfo[] = [];
  let uid = 0, order = 0;
  const v = (i: number) => (i < N ? T[i].v : "");
  const grp = (line: number, kind: Group["kind"], altOf?: number) => groups.push({ line, kind, altOf }) - 1;
  const add = (pos: number, text: string, g: number) => ins.push({ pos, text, g, o: order++ });

  // matching bracket for every opener
  const match = new Int32Array(N).fill(-1);
  { const st: number[] = []; for (let i = 0; i < N; i++) { if (T[i].t !== "p") continue; if (OPEN[T[i].v]) st.push(i); else if (")]}".includes(T[i].v)) { const o = st.pop(); if (o !== undefined) match[o] = i; } } }
  const skip = (i: number) => (match[i] > 0 ? match[i] + 1 : N);

  // `<...>` starting at i, or -1 when it is a comparison
  function angle(i: number): number {
    let d = 0;
    for (let k = i; k < N && k < i + 400; k++) {
      const x = v(k);
      if (x === "<") d++;
      else if (x === ">") { if (--d === 0) return k + 1; }
      else if (x === "(" || x === "[") k = match[k] > 0 ? match[k] : N;
      else if (x === ";" || x === "{" || x === "}" || x === "&&" || x === "||" || x === "<<" || T[k].t === "str") return -1;
    }
    return -1;
  }

  // reads a type at i; returns index after it (before the declarator name) or -1
  function type(i: number): number {
    let k = i, seen = false;
    for (;;) {
      const x = T[k]; if (!x) return -1;
      if (x.t === "id") {
        if (TYPE_WORDS.has(x.v)) { if (!["const", "static", "constexpr", "volatile", "inline", "register", "mutable", "thread_local", "typename", "struct", "class", "enum"].includes(x.v)) seen = true; k++; continue; }
        if (seen || NOT_TYPE.has(x.v)) break;
        seen = true; k++;
        for (;;) {
          if (v(k) === "<") { const a = angle(k); if (a < 0) return -1; k = a; }
          if (v(k) === "::" && T[k + 1]?.t === "id") { k += 2; continue; }
          break;
        }
        continue;
      }
      break;
    }
    if (!seen) return -1;
    while (["*", "&", "&&", "const"].includes(v(k))) k++;
    return k;
  }

  type Decl = { name: string; arr: boolean; init: string; start: number; tEnd: number };
  // variables declared by the statement [i, end); null when it is not a declaration
  function decls(i: number, end: number): { names: Decl[]; typeText: string; binding?: string[] } | null {
    const k = type(i);
    if (k < 0 || k >= end) return null;
    const typeText = src.slice(T[i].s, T[k - 1].e);
    if (v(k) === "[" && /\bauto\b/.test(typeText)) {
      const b: string[] = []; for (let q = k + 1; q < match[k]; q++) if (T[q].t === "id") b.push(v(q));
      return { names: [], typeText, binding: b };
    }
    const names: Decl[] = [];
    let q = k;
    while (q < end) {
      while (["*", "&", "const"].includes(v(q))) q++;
      if (T[q]?.t !== "id" || NOT_TYPE.has(v(q)) || TYPE_WORDS.has(v(q))) break;
      const nx = v(q + 1);
      if (q + 1 < end && !["=", "(", "{", "[", ",", ":"].includes(nx)) { if (!names.length) return null; break; }
      if (nx === "(" && !names.length && q + 1 < end) {
        // `Foo bar(int x);` could be a prototype; treat `type name(type name)` as one
        const inner = type(q + 2); if (inner > 0 && T[inner]?.t === "id" && [",", ")"].includes(v(inner + 1)) && T[q + 2].t === "id") return null;
      }
      const d: Decl = { name: v(q), arr: nx === "[", init: "", start: q, tEnd: k };
      let r = q + 1; const st = r;
      for (; r < end; r++) {
        if (OPEN[v(r)]) { r = match[r]; if (r < 0) return null; continue; }
        if (v(r) === "<") { const a = angle(r); if (a > 0 && a <= end) { r = a - 1; continue; } }
        if (v(r) === ",") { let z = r + 1; while (["*", "&"].includes(v(z))) z++; if (T[z]?.t === "id" && (["=", ",", "(", "{", "["].includes(v(z + 1)) || z + 1 === end)) break; }
      }
      d.init = r > st ? src.slice(T[st].s, T[Math.min(r, end) - 1].e) : "";
      names.push(d); q = r + 1;
    }
    return names.length ? { names, typeText } : null;
  }

  const index: Record<string, string[]> = {};
  const str = (s: string) => JSON.stringify(s);

  type Ctx = { fn: string; cls?: string; inSwitch?: boolean };

  // named lambdas inside [i, end): instrument the body
  function lambdas(i: number, end: number, name: string, ctx: Ctx) {
    for (let k = i; k < end; k++) {
      if (v(k) !== "[" || match[k] < 0) continue;
      const prev = T[k - 1];
      if (prev && (prev.t === "id" && prev.v !== "return" || prev.v === ")" || prev.v === "]")) { continue; }
      let q = skip(k);
      let ps = -1;
      if (v(q) === "(") { ps = q; q = skip(q); }
      while (q < end && v(q) !== "{" && v(q) !== ";" && v(q) !== ",") q = v(q) === "<" && angle(q) > 0 ? angle(q) : q + 1;
      if (v(q) !== "{") continue;
      const be = match[q];
      const body = T.slice(q + 1, be);
      const one = body.filter((x) => x.v === ";").length <= 1 && !body.some((x) => x.v === name);
      if (one || !name) { k = be; continue; }
      fnBody(name, ps, q, { ...ctx, fn: name }, true, "", T[k].l);
      k = be;
    }
  }

  function params(ps: number): string[] {
    if (ps < 0) return [];
    const e = match[ps]; const out: string[] = [];
    let k = ps + 1;
    while (k < e) {
      let last = -1, cnt = 0, stop = false, r = k;
      for (; r < e; r++) {
        if (v(r) === ",") break;
        if (v(r) === "<") { const a = angle(r); if (a > 0) { r = a - 1; cnt++; continue; } }
        if (OPEN[v(r)]) { if (v(r) === "(" ) stop = true; r = match[r]; continue; }
        if (v(r) === "=") stop = true;
        if (!stop && T[r].t === "id" && v(r) !== "const") { last = r; cnt++; }
      }
      if (last > 0 && cnt >= 2 && !TYPE_WORDS.has(v(last)) && v(last - 1) !== "::") out.push(v(last));
      k = r + 1;
    }
    return out;
  }

  function fnBody(name: string, ps: number, b: number, ctx: Ctx, lam: boolean, ret: string, line: number) {
    const e = match[b]; if (e < 0) return;
    const p = params(ps);
    fns.push({ name, line, end: T[e].l, params: p, bodyStart: T[b].e, bodyEnd: T[e].s, ret, lambda: lam, cls: ctx.cls });
    const g = grp(T[b].l, "frame");
    add(T[b].e, `__vz::Frame __vzF(${str(name)},${line},${lam});`, g);
    if (ctx.cls && !lam) add(T[b].e, `__vz::Var __vzT("this",*this);`, grp(T[b].l, "decl"));
    for (const x of p) add(T[b].e, `__vz::Var __vzP${uid++}(${str(x)},${x});`, grp(T[b].l, "decl"));
    if (name === "main" && !lam) { add(T[b].e, "__VZG__", grp(T[b].l, "decl")); }
    add(T[b].e, `__vzF.enter();`, g);
    block(b + 1, e, ctx);
  }

  function block(i: number, end: number, ctx: Ctx) { while (i < end) { const n = stmt(i, end, ctx, true); if (n <= i) return; i = n; } }

  const stepText = (l: number) => `__vz::vstep(${l});`;

  // a statement used as the body of if/for/while
  function body(i: number, end: number, ctx: Ctx, pre: string, preG: number): number {
    if (v(i) === "{") { if (pre) add(T[i].e, pre, preG); block(i + 1, match[i], { ...ctx, inSwitch: false }); return skip(i); }
    const g = preG >= 0 ? preG : grp(T[i].l, "wrap");
    add(T[i].s, "{", grp(T[i].l, "brace"));
    const wg = groups.length - 1;
    if (pre) add(T[i].s, pre, g);
    const n = stmt(i, end, { ...ctx, inSwitch: false }, true);
    add(T[n - 1].e, "}", wg);
    return n;
  }

  function cond(a: number, b: number, line: number, reg = "") {
    // wraps tokens [a, b) which form a condition
    for (let k = a; k < b; k++) if (v(k) === ";") return;
    if (a >= b) return;
    const d = decls(a, b); if (d && v(d.names[0]?.start + 1) === "=") return;
    const g = grp(line, "wrap");
    add(T[a].s, `__vz::vcond(${line},(${reg}!!(`, g); add(T[b - 1].e, ")))", g);
  }

  function semi(i: number, end: number): number {
    let k = i; while (k < end && v(k) !== ";") k = OPEN[v(k)] ? skip(k) : k + 1;
    return k;
  }

  function regs(d: ReturnType<typeof decls>, line: number, pos: number) {
    if (!d) return;
    if (d.binding) { for (const x of d.binding) add(pos, `__vz::Var __vzV${uid++}(${str(x)},${x});`, grp(line, "decl")); return; }
    for (const x of d.names) {
      if (/^\s*(=\s*)?\[/.test(x.init) && !x.arr || /\bfunction\s*</.test(d.typeText)) continue;
      const stat = /\b(static|const|constexpr)\b/.test(d.typeText);
      if ((x.init === "" || (x.arr && !x.init.includes("="))) && !stat && !x.init.includes("{")) add(pos, `__vz::zero(${x.name});`, grp(line, "decl"));
      // arrays with a run-time size cannot bind to a reference: fall back to a pointer view
      add(pos, `__vz::Var __vzV${uid}(${str(x.name)},${x.name});`, grp(line, "decl"));
      uid++;
    }
  }

  function stmt(i: number, end: number, ctx: Ctx, step: boolean): number {
    const x = v(i), line = T[i].l;
    if (T[i].t === "pp") return i + 1;
    if (x === ";") return i + 1;
    if (x === "{") { block(i + 1, match[i], { ...ctx, inSwitch: false }); return skip(i); }
    if (x === "if") {
      let k = i + 1; if (v(k) === "constexpr") { k++; }
      const c = k, e = match[c]; if (e < 0) return end;
      if (k === i + 1) cond(c + 1, e, line);
      let n = body(e + 1, end, ctx, "", -1);
      if (v(n) === "else") n = v(n + 1) === "if" ? stmt(n + 1, end, ctx, step) : body(n + 1, end, ctx, "", -1);
      return n;
    }
    if (x === "while") { const e = match[i + 1]; if (e < 0) return end; cond(i + 2, e, line); return body(e + 1, end, ctx, "", -1); }
    if (x === "do") {
      let n = body(i + 1, end, ctx, "", -1);
      if (v(n) === "while") { cond(n + 2, match[n + 1], T[n].l); n = skip(n + 1) + 1; }
      return n;
    }
    if (x === "for") {
      const a = i + 1, e = match[a]; if (e < 0) return end;
      let s1 = a + 1; while (s1 < e && v(s1) !== ";" && v(s1) !== ":") s1 = OPEN[v(s1)] ? skip(s1) : s1 + 1;
      const g = grp(line, "brace"); const L = `__vzL${uid++}`;
      add(T[i].s, `{__vz::Loop ${L};`, g);
      let n: number;
      if (v(s1) === ":") {
        const d = decls(a + 1, s1); const simple = s1 + 2 === e && T[s1 + 1].t === "id";
        let pre = "";
        if (simple) pre += `${L}.tick(${str("#" + v(s1 + 1))});`;
        const isB = v(e + 1) === "{";
        const names = d ? d.binding ?? d.names.map((q) => q.name) : [];
        for (const q of names) pre += `__vz::Var __vzV${uid++}(${str(q)},${q});`;
        pre += stepText(line);
        const pg = grp(line, "step");
        n = isB ? body(e + 1, end, ctx, pre, pg) : body(e + 1, end, ctx, pre, pg);
      } else {
        const d = s1 > a + 1 ? decls(a + 1, s1) : null;
        const s2 = semi(s1 + 1, e);
        let reg = ""; if (d && !d.binding) for (const q of d.names) reg += `${L}.reg(${str(q.name)},${q.name}),`;
        if (s2 > s1 + 1) cond(s1 + 1, s2, line, reg);
        else if (reg) add(T[s2].s, reg + "true", grp(line, "wrap"));
        n = body(e + 1, end, ctx, "", -1);
      }
      add(T[n - 1].e, "}", g);
      return n;
    }
    if (x === "switch") {
      const e = match[i + 1]; if (e < 0) return end;
      add(T[i].s, stepText(line), grp(line, "step"));
      if (v(e + 1) === "{") { block(e + 2, match[e + 1], { ...ctx, inSwitch: true }); return skip(e + 1); }
      return semi(e, end) + 1;
    }
    if (x === "case" || x === "default") { let k = i + 1; while (k < end && v(k) !== ":") k++; return k + 1; }
    if (T[i].t === "id" && v(i + 1) === ":" && x !== "public" && x !== "private") return i + 2;
    if (x === "try") { let n = i + 1; block(n + 1, match[n], ctx); n = skip(n); while (v(n) === "catch") { n = skip(n + 1); block(n + 1, match[n], ctx); n = skip(n); } return n; }
    if (x === "struct" || x === "class" || x === "union" || x === "enum") {
      let k = i; while (k < end && v(k) !== "{" && v(k) !== ";" && v(k) !== "=" && v(k) !== "(") k++;
      if (v(k) === "{") return semi(k, end) + 1;
    }
    if (x === "using" || x === "typedef" || x === "static_assert" || x === "goto") return semi(i, end) + 1;
    const e = semi(i, end);
    if (e >= end) return end;
    if (x === "break" || x === "continue" || x === "throw") {
      add(T[i].s, stepText(line), grp(line, "step")); return e + 1;
    }
    if (x === "return") {
      lambdas(i + 1, e, "", ctx);
      const first = v(i + 1), txt = e > i + 1 ? src.slice(T[i + 1].s, T[e - 1].e) : "";
      const plain = `__vz::vretx(${line});`;
      if (!txt || first === "{" || /^(0|NULL|nullptr)$/.test(txt) || (first === "[" )) add(T[i].s, plain, grp(line, "step"));
      else {
        const g = grp(line, "ret");
        add(T[i].s, plain, grp(line, "step", g)); // used only when the wrapped form is rejected
        add(T[i + 1].s, `__vz::vret(${line},`, g); add(T[e - 1].e, ")", g);
      }
      return e + 1;
    }
    // expression or declaration
    let call = false; for (let k = i; k < e; k++) if (v(k) === "(") call = true;
    if (call) add(T[i].s, `__vz::vat(${line});`, grp(line, "step"));
    const d = decls(i, e);
    lambdas(i, e, d?.names[0]?.name ?? (v(i + 1) === "=" ? x : ""), ctx);
    if (d && !ctx.inSwitch) regs(d, line, T[e].e);
    add(T[e].e, stepText(line), grp(line, "step"));
    return e + 1;
  }

  const globalsList: { name: string; line: number }[] = [];

  function classBody(name: string, b: number, isTpl: boolean) {
    const e = match[b]; const fields: string[] = [];
    let k = b + 1;
    while (k < e) {
      const x = v(k);
      if (T[k].t === "pp" || x === ";") { k++; continue; }
      if (["public", "private", "protected"].includes(x) && v(k + 1) === ":") { k += 2; continue; }
      const n = member(k, e, name, fields, isTpl); if (n <= k) break; k = n;
    }
    const g = grp(T[e].l, "visit");
    add(T[e].s, `;public:template<class __S,class __F>static void __vz_visit(__S&__s,__F&__f){(void)__s;(void)__f;${fields.map((f) => `__f(${str(f)},__s.${f});`).join("")}}`, g);
  }

  function member(i: number, end: number, cls: string, fields: string[], isTpl: boolean): number {
    const n = topDecl(i, end, cls, fields, isTpl);
    return n;
  }

  // one declaration at namespace or class scope
  function topDecl(i: number, end: number, cls: string | undefined, fields: string[] | null, isTpl: boolean): number {
    const x = v(i);
    if (T[i].t === "pp" || x === ";" || x === "}") return i + 1;
    if (x === "template") { const a = v(i + 1) === "<" ? angleT(i + 1) : i + 1; return topDecl(a, end, cls, fields, true); }
    if (x === "namespace") { let k = i + 1; while (v(k) !== "{" && v(k) !== ";" && k < end) k++; if (v(k) === "{") { top(k + 1, match[k]); return skip(k); } return k + 1; }
    if (x === "extern" && T[i + 1]?.t === "str") return i + 2;
    if (["using", "typedef", "friend", "static_assert"].includes(x)) return x === "friend" ? friendEnd(i, end) : semi(i, end) + 1;
    if (x === "enum") return semi(i, end) + 1;
    if (x === "struct" || x === "class" || x === "union") {
      let k = i + 1; const nm = T[k]?.t === "id" ? v(k) : "";
      let hasParen = false;
      while (k < end && v(k) !== "{" && v(k) !== ";" && v(k) !== "=") { if (v(k) === "(") { hasParen = true; break; } if (v(k) === "<") { const a = angle(k); if (a > 0) { k = a; continue; } } k++; }
      if (!hasParen && v(k) === "{") {
        if (x !== "union") classBody(nm, k, isTpl);
        const s = semi(k, end);
        // variables after the closing brace: struct {...} a, b[5];
        for (let q = match[k] + 1; q < s; q++) if (T[q].t === "id" && (q === match[k] + 1 || v(q - 1) === "," || v(q - 1) === "*")) { if (fields) fields.push(v(q)); else globalsList.push({ name: v(q), line: T[q].l }); }
        return s + 1;
      }
      if (v(k) === ";" && k <= i + 2) return k + 1;
    }
    // function or variable
    let k = i, paren = -1;
    let isOp = false;
    while (k < end) {
      const y = v(k);
      if (y === "operator") { isOp = true; k++; while (k < end && v(k) !== "(") k++; if (v(k + 1) === ")" && v(k + 2) === "(") k += 2; }
      if (v(k) === "(" ) { if (paren < 0) paren = k; k = skip(k); continue; }
      if (y === "<") { const a = angle(k); if (a > 0) { k = a; continue; } }
      if (y === "[") { k = skip(k); continue; }
      if (y === ";" || y === "{" || y === "=") break;
      if (y === ":" && paren > 0 && v(k + 1) !== ":") {
        // constructor initialiser list
        k++;
        while (k < end) { while (k < end && v(k) !== "(" && v(k) !== "{") k = v(k) === "<" && angle(k) > 0 ? angle(k) : k + 1; k = skip(k); if (v(k) === ",") { k++; continue; } break; }
        break;
      }
      k++;
    }
    if (v(k) === "{" && paren > 0 && T[paren - 1]) {
      const nmTok = T[paren - 1]; const name = nmTok.v;
      const head = src.slice(T[i].s, nmTok.s);
      let own = cls; if (!own && v(paren - 2) === "::") own = v(paren - 3);
      const isCtor = own && name === own; const isDtor = v(paren - 2) === "~";
      const skipIt = isOp || isDtor || /\bconstexpr\b/.test(head) || nmTok.t !== "id" || (isCtor && T.slice(k, match[k]).filter((q) => q.v === ";").length < 2);
      const st = /\bstatic\b/.test(head);
      if (!skipIt) fnBody(name, paren, k, { fn: name, cls: st ? undefined : own }, false, head.trim(), T[i].l);
      return skip(k);
    }
    if (v(k) === "=" && ["default", "delete", "0"].includes(v(k + 1))) return semi(k, end) + 1;
    const s = semi(k < end ? k : i, end);
    if (paren > 0 && v(k) === ";" && !decls(i, s)) return s + 1; // prototype
    const d = decls(i, s);
    if (d && !d.binding) {
      const head = d.typeText;
      for (const q of d.names) {
        if (/\bfunction\s*</.test(head) || /^\s*=\s*\[/.test(q.init) || /\bmt19937|chrono|constexpr\b/.test(head)) continue;
        if (fields) { if (!/\bstatic\b/.test(head)) fields.push(q.name); }
        else globalsList.push({ name: q.name, line: T[i].l });
      }
      if (!fields && d.names[0] && /^\s*=\s*\[/.test(d.names[0].init)) lambdas(i, s, d.names[0].name, { fn: "" });
    }
    return s + 1;
  }
  function friendEnd(i: number, end: number) { let k = i; while (k < end && v(k) !== ";" && v(k) !== "{") k = v(k) === "(" ? skip(k) : k + 1; return v(k) === "{" ? skip(k) : k + 1; }
  function angleT(i: number) { let d = 0; for (let k = i; k < N; k++) { if (v(k) === "<") d++; else if (v(k) === ">" && --d === 0) return k + 1; } return N; }
  function top(i: number, end: number) { while (i < end) { const n = topDecl(i, end, undefined, null, false); if (n <= i) return; i = n; } }
  top(0, N);

  // make private members visible to the recorder
  for (let i = 0; i < N; i++) if ((v(i) === "private" || v(i) === "protected") && v(i + 1) === ":") add(T[i].s, "public: ", -2 - i);

  // which plain variables index which array (drives the pointer labels)
  for (let i = 1; i < N; i++) if (v(i) === "[" && T[i - 1].t === "id") {
    let k = i, dim = 0; const base = T[i - 1].v;
    while (v(k) === "[" && match[k] > 0) {
      if (match[k] === k + 2 && T[k + 1].t === "id") { const key = dim ? `${base}/${dim}` : base; const a = (index[key] ??= []); if (!a.includes(v(k + 1))) a.push(v(k + 1)); }
      k = match[k] + 1; dim++;
    }
  }
  // globals are registered inside main
  for (const q of ins) if (q.text === "__VZG__") {
    q.text = "";
    for (const gl of globalsList) ins.push({ pos: q.pos, text: `static __vz::Var __vzG${uid++};{auto*__t=__vz::top;__vz::top=nullptr;__vzG${uid - 1}.bind(${str(gl.name)},${gl.name});__vz::top=__t;}`, g: grp(groups[q.g].line, "decl"), o: q.o + 0.5 });
  }
  return { ins, groups, fns, index };
}

/** Applies the insertions, leaving out dropped groups. Also returns where each group landed, by line and column. */
export function apply(src: string, a: Analysis, dropped: Set<number>) {
  const list = [...a.ins].sort((x, y) => x.pos - y.pos || x.o - y.o);
  const out: string[] = ['#include "vz.hpp"\n#line 1 "prog.cpp"\n'];
  const at: { line: number; col: number; end: number; g: number }[] = [];
  let line = 1, col = 1, last = 0;
  const piece = (s: string) => {
    if (!s) return;
    out.push(s);
    const k = s.lastIndexOf("\n");
    if (k >= 0) { line += s.split("\n").length - 1; col = 1; s = s.slice(k + 1); }
    col += Buffer.byteLength(s);
  };
  for (const q of list) {
    if (q.pos > last) { piece(src.slice(last, q.pos)); last = q.pos; }
    if (q.g <= -2) { piece(q.text); let k = q.pos; while (src[k] !== ":") k++; last = k + 1; continue; }
    const alt = a.groups[q.g].altOf;
    if (dropped.has(q.g) || (alt !== undefined && !dropped.has(alt))) continue;
    const c0 = col; piece(q.text); at.push({ line, col: c0, end: col, g: q.g });
  }
  piece(src.slice(last));
  return { code: out.join(""), at };
}
