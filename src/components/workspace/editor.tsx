"use client";
import { cpp } from "@codemirror/lang-cpp";
import { HighlightStyle, syntaxHighlighting } from "@codemirror/language";
import { StateEffect, StateField } from "@codemirror/state";
import { Decoration, EditorView, type DecorationSet } from "@codemirror/view";
import { tags as t } from "@lezer/highlight";
import CodeMirror, { type ReactCodeMirrorRef } from "@uiw/react-codemirror";
import { useEffect, useEffectEvent, useMemo, useRef } from "react";

const setLines = StateEffect.define<{ now: number; tone: string; call: number }>();
const lineField = StateField.define<DecorationSet>({
  create: () => Decoration.none,
  update(d, tr) {
    d = d.map(tr.changes);
    for (const e of tr.effects) if (e.is(setLines)) {
      const { now, tone, call } = e.value, n = tr.state.doc.lines; const r = [];
      if (call > 0 && call <= n && call !== now) r.push(Decoration.line({ class: "cm-callline" }).range(tr.state.doc.line(call).from));
      if (now > 0 && now <= n) r.push(Decoration.line({ class: `cm-now cm-now-${tone}` }).range(tr.state.doc.line(now).from));
      d = Decoration.set(r, true);
    }
    return d;
  },
  provide: (f) => EditorView.decorations.from(f),
});
const c = (v: string) => `var(--code-${v})`;
const style = HighlightStyle.define([
  { tag: [t.keyword, t.controlKeyword, t.modifier, t.operatorKeyword], color: c("kw") }, { tag: [t.typeName, t.standard(t.typeName), t.className, t.namespace], color: c("type") },
  { tag: [t.string, t.character], color: c("str") }, { tag: [t.number, t.bool, t.null], color: c("num") }, { tag: [t.comment, t.lineComment, t.blockComment], color: c("com"), fontStyle: "italic" },
  { tag: [t.function(t.variableName), t.function(t.definition(t.variableName)), t.function(t.propertyName)], color: c("fn") }, { tag: [t.processingInstruction, t.meta], color: c("pp") }, { tag: [t.operator, t.punctuation], color: c("op") },
]);
const look = EditorView.theme({
  "&": { height: "100%", fontSize: "13px", backgroundColor: "transparent" }, "&.cm-focused": { outline: "none" },
  ".cm-scroller": { fontFamily: "var(--font-code)", lineHeight: "1.65" }, ".cm-gutters": { backgroundColor: "transparent", border: "none", color: "var(--muted-foreground)" },
  ".cm-lineNumbers .cm-gutterElement": { cursor: "pointer", minWidth: "36px", opacity: 0.6 }, ".cm-activeLine, .cm-activeLineGutter": { backgroundColor: "transparent" },
  ".cm-cursor": { borderLeftColor: "var(--foreground)" }, ".cm-selectionBackground, &.cm-focused .cm-selectionBackground": { backgroundColor: "color-mix(in oklab, var(--acc) 30%, transparent) !important" },
});

const EDIT = { foldGutter: false, highlightActiveLine: false, highlightActiveLineGutter: false, autocompletion: true, searchKeymap: true };
const READ = { ...EDIT, autocompletion: false };
export function Editor({ value, onChange, now = 0, tone = "plain", call = 0, onLine, readOnly, label }: { value: string; onChange?: (v: string) => void; now?: number; tone?: string; call?: number; onLine?: (n: number) => void; readOnly?: boolean; label: string }) {
  const ref = useRef<ReactCodeMirrorRef>(null); const click = useEffectEvent((n: number) => onLine?.(n));
  const ext = useMemo(() => [cpp(), syntaxHighlighting(style), look, lineField, EditorView.contentAttributes.of({ "aria-label": label })], [label]);
  const box = useRef<HTMLDivElement>(null);
  useEffect(() => {
    const el = box.current; if (!el) return;
    const h = (e: MouseEvent) => { const v = ref.current?.view; if (!v || !(e.target as HTMLElement).closest(".cm-gutters")) return; click(v.state.doc.lineAt(v.lineBlockAtHeight(e.clientY - v.documentTop).from).number); };
    el.addEventListener("click", h); return () => el.removeEventListener("click", h);
  }, []);
  const paint = () => {
    const v = ref.current?.view; if (!v) return;
    const fx: StateEffect<unknown>[] = [setLines.of({ now, tone, call })];
    if (now > 0 && now <= v.state.doc.lines) {
      const at = v.state.doc.line(now).from, box = v.scrollDOM, b = v.lineBlockAt(at), pad = 70;
      if (b.top < box.scrollTop + pad || b.bottom > box.scrollTop + box.clientHeight - pad) fx.push(EditorView.scrollIntoView(at, { y: "center" }));
    }
    v.dispatch({ effects: fx });
  };
  // a long jump can land before the new lines are measured, so look once more
  useEffect(() => { paint(); const t = setTimeout(paint, 160); return () => clearTimeout(t); }, [now, tone, call, value]); // eslint-disable-line react-hooks/exhaustive-deps
  return <div ref={box} className="h-full"><CodeMirror ref={ref} value={value} onChange={onChange} onCreateEditor={() => setTimeout(paint)} readOnly={readOnly} editable={!readOnly} theme="none" extensions={ext} height="100%" className="h-full overflow-hidden" basicSetup={readOnly ? READ : EDIT} /></div>;
}
