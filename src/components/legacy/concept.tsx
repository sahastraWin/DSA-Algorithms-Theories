// The hand-made concept animations, kept as they were first drawn.
/* eslint-disable */
// @ts-nocheck
"use client";
import { useEffect, useRef, useState } from "react";
export function ConceptAnimation({ anim, dark }) {
  const [step, setStep] = useState(0);
  const [playing, setPlaying] = useState(false);
  const [spd, setSpd] = useState(1);
  const timerRef = useRef(null);


  useEffect(() => { setStep(0); setPlaying(false); }, [anim]);

  useEffect(() => {
    clearInterval(timerRef.current);
    if (!playing || !anim) return;
    const base = anim.frames[0] && anim.frames[0].type === "scene" ? 2300 : 1500;
    timerRef.current = setInterval(() => {
      setStep(s => {
        if (s >= anim.frames.length - 1) { setPlaying(false); return s; }
        return s + 1;
      });
    }, Math.round(base / spd));
    return () => clearInterval(timerRef.current);
  }, [playing, anim, spd]);

  useEffect(() => {
    if (!anim) return;
    const h = (e) => {
      if (e.key === "ArrowRight") { setPlaying(false); setStep(s => Math.min(anim.frames.length - 1, s + 1)); }
      else if (e.key === "ArrowLeft") { setPlaying(false); setStep(s => Math.max(0, s - 1)); }
    };
    window.addEventListener("keydown", h);
    return () => window.removeEventListener("keydown", h);
  }, [anim]);

  if (!anim) return (
    <div style={{display:"flex",flexDirection:"column",alignItems:"center",justifyContent:"center",height:"100%",gap:12,padding:32}}>
      <div style={{fontSize:40}}>🚧</div>
      <div style={{fontSize:13,color:"var(--muted-foreground)",textAlign:"center"}}>
        Animation not yet available for this algorithm.<br/>More coming soon!
      </div>
    </div>
  );

  const frames = anim.frames;
  const frame  = frames[Math.min(step, frames.length - 1)];
  const total  = frames.length;

  const bg     = "var(--background)";
  const text   = "var(--foreground)";
  const border = "var(--border)";
  const muted  = "var(--muted-foreground)";

  const NODE_COLORS = { green:"#10b981", blue:"#3b82f6", red:"#ef4444", purple:"#8b5cf6" };
  const getNC = (idx, f) => {
    if (f && f.special) { const s = (f.special||[]).find(x=>x.idx===idx); if(s) return NODE_COLORS[s.color]||"#374151"; }
    if (f && f.hl && f.hl.includes(idx)) return "#f59e0b";
    return "var(--muted)";
  };
  const isLight = c => ["#f59e0b","#10b981","#3b82f6","#ef4444","#8b5cf6"].includes(c);

  // ── Heap tree SVG ──────────────────────────────────────────────
  const HeapTree = ({ arr, hl, special }) => {
    if (!arr || arr.length === 0) return (
      <div style={{textAlign:"center",color:muted,padding:"16px 0",fontSize:12}}>(empty heap)</div>
    );
    const n = arr.length;
    const maxD = Math.floor(Math.log2(n));
    const svgW = 480, svgH = (maxD + 1) * 62 + 28;
    const f2 = { hl: hl||[], special: special||[] };
    const pos = i => {
      const d = Math.floor(Math.log2(i+1));
      const nd = 1<<d; const pi = i - nd + 1;
      return { x: (pi+0.5)/nd*svgW, y: d*62+28 };
    };
    return (
      <svg width={svgW} height={svgH} style={{overflow:"visible",display:"block",margin:"0 auto"}}>
        {arr.map((_,i) => { if(i===0)return null; const p=Math.floor((i-1)/2),{x:x1,y:y1}=pos(p),{x:x2,y:y2}=pos(i); return <line key={`e${i}`} x1={x1} y1={y1} x2={x2} y2={y2} stroke={"var(--border)"} strokeWidth={1.5}/>; })}
        {arr.map((v,i) => { const {x,y}=pos(i),nc=getNC(i,f2),hl2=(f2.hl||[]).includes(i),lc=isLight(nc); return (
          <g key={`n${i}`}>
            <circle cx={x} cy={y} r={20} fill={nc} stroke={hl2?"#f59e0b":"var(--border)"} strokeWidth={hl2?3:1.5}/>
            <text x={x} y={y+5} textAnchor="middle" fontSize={13} fontWeight="700" fill={lc?"#fff":text} fontFamily="'JetBrains Mono',monospace">{v}</text>
            <text x={x} y={y+33} textAnchor="middle" fontSize={9} fill={muted}>{i}</text>
          </g>
        ); })}
      </svg>
    );
  };

  // ── Array boxes ────────────────────────────────────────────────
  const ArrayRow = ({ arr, hl, special }) => {
    const f2 = { hl: hl||[], special: special||[] };
    return (
      <div style={{display:"flex",gap:3,flexWrap:"wrap",justifyContent:"center"}}>
        {(!arr||arr.length===0) ? <span style={{color:muted,fontSize:12}}>[ ]</span> :
          arr.map((v,i) => { const nc=getNC(i,f2),hl2=(f2.hl||[]).includes(i),lc=isLight(nc); return (
            <div key={i} style={{width:38,height:42,display:"flex",flexDirection:"column",alignItems:"center",justifyContent:"center",background:nc,borderRadius:6,border:`1.5px solid ${hl2?"#f59e0b":border}`,transition:"all 0.35s"}}>
              <span style={{fontSize:13,fontWeight:700,color:lc?"#fff":text}}>{v}</span>
              <span style={{fontSize:9,color:lc?"rgba(255,255,255,0.65)":muted}}>{i}</span>
            </div>
          ); })
        }
      </div>
    );
  };

  // ── K-way merge visualization ──────────────────────────────────
  const KwayViz = () => {
    const { arrays, heap, output } = frame;
    return (
      <div style={{display:"flex",flexDirection:"column",gap:10,width:"100%",alignItems:"center"}}>
        <div style={{fontSize:10,fontWeight:600,color:muted,letterSpacing:"0.08em"}}>INPUT ARRAYS</div>
        <div style={{display:"flex",gap:16,justifyContent:"center",flexWrap:"wrap"}}>
          {(arrays||[]).map((arr,ai) => (
            <div key={ai} style={{display:"flex",flexDirection:"column",gap:3,alignItems:"center"}}>
              <span style={{fontSize:10,color:muted,fontFamily:"'JetBrains Mono',monospace"}}>arr[{ai}]</span>
              <div style={{display:"flex",gap:2}}>
                {arr.map((v,vi) => { const active=(heap||[]).some(h=>h[1]===ai&&h[2]===vi); return (
                  <div key={vi} style={{width:34,height:34,display:"flex",alignItems:"center",justifyContent:"center",background:active?"#f59e0b":"var(--muted)",border:`1.5px solid ${active?"#f59e0b":border}`,borderRadius:6,fontSize:12,fontWeight:700,color:active?"#000":text,transition:"all 0.3s"}}>{v}</div>
                ); })}
              </div>
            </div>
          ))}
        </div>
        <div style={{fontSize:10,fontWeight:600,color:muted,letterSpacing:"0.08em"}}>MIN-HEAP  (val, arrIdx, posIdx)</div>
        <div style={{display:"flex",gap:6,flexWrap:"wrap",justifyContent:"center"}}>
          {(heap||[]).length===0 ? <span style={{color:muted,fontSize:12}}>empty</span> :
            (heap||[]).map((e,i)=>(
              <div key={i} style={{padding:"4px 10px",borderRadius:7,fontSize:11,fontWeight:600,background:i===0?"#f59e0b20":"transparent",border:`1.5px solid ${i===0?"#f59e0b":border}`,color:i===0?"#f59e0b":text}}>
                ({e[0]}, arr{e[1]}, pos{e[2]}){i===0&&" ← min"}
              </div>
            ))
          }
        </div>
        <div style={{fontSize:10,fontWeight:600,color:muted,letterSpacing:"0.08em"}}>OUTPUT (merged so far)</div>
        <div style={{display:"flex",gap:3,flexWrap:"wrap",justifyContent:"center"}}>
          {(output||[]).length===0 ? <span style={{color:muted,fontSize:12}}>[ ]</span> :
            (output||[]).map((v,i)=>(
              <div key={i} style={{width:34,height:34,display:"flex",alignItems:"center",justifyContent:"center",background:"#10b98118",border:"1.5px solid #10b98140",borderRadius:6,fontSize:12,fontWeight:700,color:"#10b981"}}>{v}</div>
            ))
          }
        </div>
      </div>
    );
  };

  // ── Two-heap visualization (Median) ───────────────────────────
  const TwoHeapViz = () => {
    const { lo, hi, median } = frame;
    const Half = ({arr,label,isMax}) => (
      <div style={{flex:1,display:"flex",flexDirection:"column",gap:7,alignItems:"center"}}>
        <div style={{fontSize:10,fontWeight:700,color:isMax?"#ef4444":"#3b82f6",letterSpacing:"0.07em"}}>{label}</div>
        <div style={{display:"flex",gap:3,flexWrap:"wrap",justifyContent:"center"}}>
          {(!arr||arr.length===0)?<span style={{color:muted,fontSize:11}}>(empty)</span>:arr.map((v,i)=>(
            <div key={i} style={{width:38,height:38,display:"flex",alignItems:"center",justifyContent:"center",background:i===0?(isMax?"#ef444418":"#3b82f618"):"var(--muted)",border:`1.5px solid ${i===0?(isMax?"#ef4444":"#3b82f6"):border}`,borderRadius:6,fontSize:13,fontWeight:700,color:i===0?(isMax?"#ef4444":"#3b82f6"):text,transition:"all 0.35s"}}>{v}</div>
          ))}
        </div>
        {arr&&arr.length>0&&<div style={{fontSize:10,color:muted}}>top={arr[0]} {isMax?"(max)":"(min)"}</div>}
      </div>
    );
    return (
      <div style={{display:"flex",flexDirection:"column",gap:12,alignItems:"center",width:"100%"}}>
        <div style={{display:"flex",gap:12,width:"100%"}}>
          <Half arr={lo} label="lo — MAX-heap (lower half)" isMax={true}/>
          <div style={{width:1,background:border,alignSelf:"stretch"}}/>
          <Half arr={hi} label="hi — MIN-heap (upper half)" isMax={false}/>
        </div>
        {median!=null&&<div style={{padding:"8px 24px",borderRadius:10,background:"#f59e0b18",border:"2px solid #f59e0b50",fontSize:18,fontWeight:800,color:"#f59e0b"}}>Median = {median}</div>}
        <div style={{fontSize:10,color:muted,textAlign:"center"}}>Invariant: |lo.size − hi.size| ≤ 1  AND  lo.top ≤ hi.top</div>
      </div>
    );
  };

  // ── Graph visualization (Dijkstra) ────────────────────────────
  const GraphViz = () => {
    const { gnodes, gedges, dist, processed } = frame;
    const INF2 = 1000000000;
    return (
      <div style={{display:"flex",flexDirection:"column",gap:10,width:"100%",alignItems:"center"}}>
        <svg width={520} height={210} style={{overflow:"visible"}}>
          {(gedges||[]).map((e,i)=>{const u=gnodes.find(n=>n.id===e.u),v=gnodes.find(n=>n.id===e.v);return(
            <g key={i}><line x1={u.x} y1={u.y} x2={v.x} y2={v.y} stroke={"var(--border)"} strokeWidth={2}/>
            <text x={(u.x+v.x)/2} y={(u.y+v.y)/2-7} textAnchor="middle" fontSize={11} fill="#f59e0b" fontWeight="700">{e.w}</text></g>
          );})}
          {(gnodes||[]).map(n=>{const ip=(processed||[]).includes(n.id),nc=ip?"#10b981":"var(--muted)",tc=ip?"#fff":text,d=(dist||[])[n.id],ds=d===INF2||d===undefined?"∞":String(d);return(
            <g key={n.id}>
              <circle cx={n.x} cy={n.y} r={22} fill={nc} stroke={ip?"#10b981":"#f59e0b"} strokeWidth={2}/>
              <text x={n.x} y={n.y+5} textAnchor="middle" fontSize={13} fontWeight="700" fill={tc}>{n.label}</text>
              <text x={n.x} y={n.y+38} textAnchor="middle" fontSize={11} fill={ip?"#10b981":"#f59e0b"} fontWeight="600">d={ds}</text>
            </g>
          );})}
        </svg>
        <div style={{display:"flex",gap:10,flexWrap:"wrap",justifyContent:"center"}}>
          {[["#10b981","Processed"],["#f59e0b","In Heap"],["Unvisited",muted]].map(([c,l],i)=>(
            <div key={i} style={{display:"flex",alignItems:"center",gap:4}}>
              <div style={{width:10,height:10,borderRadius:3,background:i===2?muted:c}}/>
              <span style={{fontSize:10,color:muted}}>{l}</span>
            </div>
          ))}
        </div>
        {frame.heap&&frame.heap.length>0&&(
          <div style={{display:"flex",gap:6,flexWrap:"wrap",justifyContent:"center",alignItems:"center"}}>
            <span style={{fontSize:10,color:muted}}>Heap:</span>
            {frame.heap.map((h,i)=>(
              <span key={i} style={{padding:"2px 8px",borderRadius:5,fontSize:11,fontWeight:600,background:i===0?"#f59e0b20":"transparent",border:`1px solid ${i===0?"#f59e0b":border}`,color:i===0?"#f59e0b":text}}>
                (d={h[0]},n{h[1]}){i===0&&" ←top"}
              </span>
            ))}
          </div>
        )}
      </div>
    );
  };

  // ── Huffman visualization ─────────────────────────────────────
  const HuffmanViz = () => {
    const { hstate, codes } = frame;
    const GAP = 56, LV = 68, R = 19;

    // Tidy layout: leaves get evenly spaced x slots, parents sit centred over children
    const layout = (root) => {
      const nodes = [], edges = [];
      let leafIdx = 0, maxD = 0;
      const rec = (n, d) => {
        maxD = Math.max(maxD, d);
        let x, lc = null, rc = null;
        if (!n.left && !n.right) { x = leafIdx * GAP + GAP / 2; leafIdx++; }
        else { lc = rec(n.left, d + 1); rc = rec(n.right, d + 1); x = (lc.x + rc.x) / 2; }
        const me = { n, x, y: d * LV + R + 8 };
        nodes.push(me);
        if (lc) edges.push({ a: me, b: lc, bit: "0" });
        if (rc) edges.push({ a: me, b: rc, bit: "1" });
        return me;
      };
      rec(root, 0);
      return { nodes, edges, w: leafIdx * GAP, h: maxD * LV + 2 * R + 16 };
    };

    const renderTree = (root, key) => {
      const L = layout(root);
      return (
        <div key={key} style={{ flexShrink: 0 }}>
          <svg width={L.w} height={L.h} style={{ display: "block", overflow: "visible" }}>
            {L.edges.map((e, i) => (
              <g key={"e" + i}>
                <line x1={e.a.x} y1={e.a.y} x2={e.b.x} y2={e.b.y} stroke={"var(--muted-foreground)"} strokeWidth={1.6} />
                <text x={(e.a.x + e.b.x) / 2 + (e.bit === "0" ? -9 : 9)} y={(e.a.y + e.b.y) / 2 + 4}
                  textAnchor="middle" fontSize={11} fontWeight="800"
                  fill={e.bit === "0" ? "#3b82f6" : "#ef4444"}>{e.bit}</text>
              </g>
            ))}
            {L.nodes.map((nd, i) => {
              const leaf = !nd.n.left && !nd.n.right;
              const fresh = !!nd.n.fresh;
              const fill = leaf ? "#10b981" : fresh ? "#f59e0b" : "var(--muted)";
              const stroke = leaf ? "#10b981" : "#f59e0b";
              return (
                <g key={"n" + i}>
                  <circle cx={nd.x} cy={nd.y} r={R} fill={fill} stroke={stroke} strokeWidth={fresh ? 3 : 2} />
                  {leaf ? (
                    <>
                      <text x={nd.x} y={nd.y - 1} textAnchor="middle" fontSize={13} fontWeight="800" fill="#fff">{nd.n.label}</text>
                      <text x={nd.x} y={nd.y + 11} textAnchor="middle" fontSize={9} fill="#fff" opacity={0.9}>{nd.n.freq}</text>
                    </>
                  ) : (
                    <text x={nd.x} y={nd.y + 4} textAnchor="middle" fontSize={12} fontWeight="800" fill={fresh ? "#000" : text}>{nd.n.freq}</text>
                  )}
                </g>
              );
            })}
          </svg>
        </div>
      );
    };

    const trees = [...(hstate || [])].sort((a, b) => a.freq - b.freq);

    return (
      <div style={{ display: "flex", flexDirection: "column", gap: 12, alignItems: "center", width: "100%" }}>
        {trees.length > 0 && (
          <>
            <div style={{ fontSize: 10, fontWeight: 600, color: muted, letterSpacing: "0.08em", textAlign: "center" }}>
              {codes ? "FINAL HUFFMAN TREE  (left edge = 0, right edge = 1)" : "MIN-HEAP FOREST  (smallest frequency first)"}
            </div>
            <div style={{ display: "flex", gap: 18, flexWrap: "wrap", justifyContent: "center", alignItems: "flex-start", width: "100%", overflowX: "auto", padding: "4px 0 8px" }}>
              {trees.map((t, i) => renderTree(t, i))}
            </div>
          </>
        )}
        {codes && (
          <>
            <div style={{ fontSize: 10, fontWeight: 600, color: muted, letterSpacing: "0.08em" }}>CODES  (root → leaf path)</div>
            <div style={{ display: "flex", gap: 8, flexWrap: "wrap", justifyContent: "center" }}>
              {Object.entries(codes).map(([ch, code]) => (
                <div key={ch} style={{ padding: "6px 12px", borderRadius: 8, display: "flex", flexDirection: "column", alignItems: "center", background: "var(--muted)", border: `1px solid ${border}` }}>
                  <span style={{ fontSize: 16, fontWeight: 800, color: "#f59e0b" }}>'{ch}'</span>
                  <span style={{ fontFamily: "'JetBrains Mono',monospace", fontSize: 12, color: text, marginTop: 2 }}>{code}</span>
                  <span style={{ fontSize: 10, color: muted }}>{code.length} bit{code.length > 1 ? "s" : ""}</span>
                </div>
              ))}
            </div>
          </>
        )}
      </div>
    );
  };

  // ── Scene renderer (String animations): rows, tables, chips, trees, logs ──
  const CM = { amber:"#f59e0b", blue:"#3b82f6", green:"#10b981", red:"#ef4444", purple:"#8b5cf6", gray:"#6b7280" };
  const MONO = "'JetBrains Mono',monospace";
  const cellStyle = (c) => {
    if (!c) return { background: "var(--muted)", color: text, border: `1.5px solid ${border}` };
    if (c.length > 1 && c[0] === "t" && CM[c.slice(1)]) { const k = CM[c.slice(1)]; return { background: k + "26", color: text, border: `1.5px solid ${k}80` }; }
    const k = CM[c] || "#374151";
    return { background: k, color: c === "amber" ? "#000" : "#fff", border: `1.5px solid ${k}` };
  };
  const blkTitle = (t) => t ? <div style={{ fontSize:10, fontWeight:700, color:muted, letterSpacing:"0.06em", marginBottom:4, textAlign:"center" }}>{t}</div> : null;

  const renderRow = (b, key, cw) => {
    const col = b.col || {}, ptrs = {}, off = b.o || 0;
    (b.p || []).forEach(([i, l]) => { (ptrs[i] = ptrs[i] || []).push(l); });
    return (
      <div key={key} style={{ width:"100%" }}>
        {blkTitle(b.t)}
        <div style={{ overflowX:"auto", paddingBottom:2 }}>
          <div style={{ display:"flex", width:"max-content", margin:"0 auto" }}>
            {Array.from({ length: off }).map((_, i) => <div key={"o" + i} style={{ width: cw }} />)}
            {b.c.length === 0 && <div style={{ fontSize:12, color:muted, padding:"8px 0" }}>( empty )</div>}
            {b.c.map((ch, i) => (
              <div key={i} style={{ width: cw, display:"flex", flexDirection:"column", alignItems:"center" }}>
                <div style={{ width: cw - 3, height:34, display:"flex", alignItems:"center", justifyContent:"center", borderRadius:6, fontFamily:MONO, fontSize:13, fontWeight:700, transition:"all .3s", ...cellStyle(col[i]) }}>{ch}</div>
                {b.ix !== 0 && <span style={{ fontSize:9, color:muted, lineHeight:"12px" }}>{i}</span>}
                <span style={{ fontSize:10, fontWeight:800, color:"#f59e0b", lineHeight:"13px", minHeight:13, whiteSpace:"nowrap" }}>{ptrs[i] ? "↑" + ptrs[i].join(",") : ""}</span>
              </div>
            ))}
          </div>
        </div>
      </div>
    );
  };

  const renderTbl = (b, key) => {
    const col = b.col || {}, cur = b.cur;
    return (
      <div key={key} style={{ width:"100%" }}>
        {blkTitle(b.t)}
        <div style={{ overflowX:"auto" }}>
          <table style={{ borderCollapse:"separate", borderSpacing:3, margin:"0 auto" }}>
            <thead><tr><th />{b.cl.map((c, j) => <th key={j} style={{ fontSize:11, color:muted, fontWeight:700, padding:"0 4px", minWidth:30, fontFamily:MONO, whiteSpace:"nowrap" }}>{c}</th>)}</tr></thead>
            <tbody>
              {b.r.map((rl, i) => (
                <tr key={i}>
                  <td style={{ fontSize:11, color:muted, fontWeight:700, textAlign:"right", paddingRight:4, whiteSpace:"nowrap", fontFamily:MONO }}>{rl}</td>
                  {b.d[i].map((v, j) => {
                    const c = col[i + "," + j], isCur = cur && cur[0] === i && cur[1] === j;
                    const base = (v === "" && !c) ? { background:"transparent", border:`1.5px dashed ${border}`, color:muted } : cellStyle(c);
                    return <td key={j} style={{ minWidth:30, height:28, textAlign:"center", fontSize:12, fontWeight:700, borderRadius:6, fontFamily:MONO, padding:"0 6px", whiteSpace:"nowrap", ...base, ...(isCur ? { outline:"2px solid #f59e0b", outlineOffset:1 } : {}) }}>{v}</td>;
                  })}
                </tr>
              ))}
            </tbody>
          </table>
        </div>
      </div>
    );
  };

  const renderChips = (b, key) => (
    <div key={key} style={{ width:"100%" }}>
      {blkTitle(b.t)}
      <div style={{ display:"flex", flexWrap:"wrap", gap:6, justifyContent:"center" }}>
        {b.it.map(([t, c], i) => <span key={i} style={{ padding:"3px 10px", borderRadius:7, fontSize:11, fontWeight:700, fontFamily:MONO, ...cellStyle(c ? "t" + c : "") }}>{t}</span>)}
      </div>
    </div>
  );

  const renderNote = (b, key) => {
    const k = CM[b.c] || CM.blue;
    return <div key={key} style={{ alignSelf:"center", padding:"7px 16px", borderRadius:9, background:k + "1f", border:`2px solid ${k}66`, color:k, fontWeight:800, fontSize:13, textAlign:"center", maxWidth:"100%" }}>{b.t}</div>;
  };

  const renderLog = (b, key) => (
    <div key={key} style={{ width:"100%", maxWidth:600, margin:"0 auto" }}>
      {blkTitle(b.t)}
      <div style={{ background: "var(--card)", border:`1px solid ${border}`, borderRadius:8, padding:"8px 12px", fontFamily:MONO, fontSize:12, whiteSpace:"pre", overflowX:"auto" }}>
        {b.l.map(([t, c], i) => <div key={i} style={{ color: c ? CM[c] : text }}>{t}</div>)}
      </div>
    </div>
  );

  const renderTree2 = (b, key) => {
    const pad = 40, nodes = {};
    b.n.forEach(([id, x, y, label, c]) => {
      const lines = String(label).split("\n"), mx = Math.max(1, ...lines.map(s => s.length));
      nodes[id] = { x: x + pad, y: y + 8, lines, pw: Math.max(24, mx * 8 + 14), ph: lines.length > 1 ? 40 : 26, c };
    });
    const W = b.w + pad * 2, H = b.h + 24;
    return (
      <div key={key} style={{ width:"100%" }}>
        {blkTitle(b.t)}
        <div style={{ overflowX:"auto" }}>
          <svg width={W} height={H} style={{ display:"block", margin:"0 auto" }}>
            {b.e.map(([a1, b1, lab, c], i) => {
              const A = nodes[a1], Bn = nodes[b1];
              const x1 = A.x, y1 = A.y + A.ph / 2, x2 = Bn.x, y2 = Bn.y - Bn.ph / 2;
              const lc = c ? (CM[c] || border) : "var(--muted-foreground)";
              return (
                <g key={"e" + i}>
                  <line x1={x1} y1={y1} x2={x2} y2={y2} stroke={lc} strokeWidth={c === "amber" ? 3.5 : 1.8} />
                  {lab ? <text x={(x1 + x2) / 2} y={(y1 + y2) / 2 + 4} textAnchor="middle" fontSize={11} fontWeight="700" fill={c ? CM[c] : muted} stroke={bg} strokeWidth={3} paintOrder="stroke" fontFamily={MONO}>{lab}</text> : null}
                </g>
              );
            })}
            {Object.entries(nodes).map(([id, n]) => {
              const st = cellStyle(n.c);
              return (
                <g key={"n" + id}>
                  <rect x={n.x - n.pw / 2} y={n.y - n.ph / 2} width={n.pw} height={n.ph} rx={10} fill={st.background} stroke={n.c ? (CM[n.c.replace(/^t/, "")] || border) : border} strokeWidth={1.8} />
                  {n.lines.map((ln, li) => (
                    <text key={li} x={n.x} y={n.y + (n.lines.length > 1 ? (li === 0 ? -3 : 11) : 4)} textAnchor="middle" fontSize={n.lines.length > 1 ? 10 : 12} fontWeight="700" fill={st.color} fontFamily={MONO}>{ln}</text>
                  ))}
                </g>
              );
            })}
          </svg>
        </div>
      </div>
    );
  };

  const renderScene = () => {
    const bs = frame.b || [];
    const rb = bs.filter(x => x.k === "row");
    const maxLen = Math.max(1, ...rb.flatMap(x => x.c.map(v => String(v).length)));
    const maxN = Math.max(1, ...rb.map(x => x.c.length + (x.o || 0)));
    let cw = maxN > 22 ? 24 : maxN > 16 ? 28 : maxN > 12 ? 32 : 38;
    if (maxLen > 1) cw = Math.max(cw, maxLen * 9 + 14);
    return (
      <div style={{ display:"flex", flexDirection:"column", gap:12, width:"100%", alignItems:"stretch" }}>
        {bs.map((b, i) => b.k === "row" ? renderRow(b, i, cw) : b.k === "tbl" ? renderTbl(b, i) : b.k === "chips" ? renderChips(b, i) : b.k === "tree" ? renderTree2(b, i) : b.k === "log" ? renderLog(b, i) : b.k === "note" ? renderNote(b, i) : null)}
      </div>
    );
  };

  // ── Main renderer ──────────────────────────────────────────────
  const renderViz = () => {
    const type = frame.type || "heap";
    if (type === "kway")     return <KwayViz/>;
    if (type === "twoheap") return <TwoHeapViz/>;
    if (type === "graph")   return <GraphViz/>;
    if (type === "huffman") return <HuffmanViz/>;
    if (type === "scene")   return renderScene();
    return (
      <div style={{display:"flex",flexDirection:"column",alignItems:"center",gap:10,width:"100%"}}>
        <div style={{fontSize:10,fontWeight:600,color:muted,letterSpacing:"0.08em"}}>HEAP TREE</div>
        <HeapTree arr={frame.arr} hl={frame.hl} special={frame.special}/>
        <div style={{fontSize:10,fontWeight:600,color:muted,letterSpacing:"0.08em",marginTop:4}}>ARRAY  [index ↓ below each cell]</div>
        <ArrayRow arr={frame.arr} hl={frame.hl} special={frame.special}/>
      </div>
    );
  };

  const btnS = { padding:"6px 12px", borderRadius:7, cursor:"pointer", fontSize:12, border:`1px solid ${border}`, background:"var(--muted)", color:text, transition:"all 0.2s", fontFamily:"inherit" };

  return (
    <div style={{height:"100%",display:"flex",flexDirection:"column",overflow:"hidden",background:bg}}>
      {/* Anim header */}
      <div style={{padding:"10px 16px",borderBottom:`1px solid ${border}`,background:"var(--card)",flexShrink:0}}>
        <div style={{fontSize:13,fontWeight:700,color:"#f59e0b"}}>{anim.title}</div>
        <div style={{fontSize:11,color:muted,marginTop:2}}>{anim.example}</div>
      </div>

      {/* Viz + description */}
      <div style={{flex:1,overflowY:"auto",overflowX:"hidden",padding:"14px 12px 8px",display:"flex",flexDirection:"column",gap:10,alignItems:"center"}}>
        {renderViz()}

        {/* Legend */}
        <div style={{display:"flex",gap:8,flexWrap:"wrap",justifyContent:"center",marginTop:2}}>
          {(frame.type==="scene" ? [["#f59e0b","Current"],["#3b82f6","Comparing"],["#10b981","Match / done"],["#ef4444","Mismatch"],["#8b5cf6","Special / end"]] : [["#f59e0b","Active/Sifting"],["#3b82f6","Compare"],["#10b981","Settled"],["#ef4444","Removing"],["#8b5cf6","Sorted"]]).map(([c,l])=>(
            <div key={l} style={{display:"flex",alignItems:"center",gap:3}}>
              <div style={{width:8,height:8,borderRadius:2,background:c}}/>
              <span style={{fontSize:9,color:muted}}>{l}</span>
            </div>
          ))}
        </div>

        {/* Step tag */}
        {frame.info&&<div style={{padding:"4px 12px",borderRadius:6,fontSize:11,fontWeight:700,textAlign:"center",background:frame.edge?"#8b5cf618":"#3b82f618",border:frame.edge?"1px solid #8b5cf650":"1px solid #3b82f640",color:frame.edge?"#8b5cf6":"#3b82f6"}}>{frame.info}</div>}

        {/* Description box */}
        <div style={{maxWidth:frame.type==="scene"?620:460,width:"100%",padding:"10px 14px",borderRadius:8,background:"var(--card)",border:`1px solid ${border}`,fontSize:12,color:text,lineHeight:1.7,whiteSpace:"pre-line"}}>
          {frame.desc}
        </div>
      </div>

      {/* Controls */}
      <div style={{padding:"10px 16px",borderTop:`1px solid ${border}`,background:"var(--card)",flexShrink:0,display:"flex",alignItems:"center",justifyContent:"center",gap:8}}>
        <button style={btnS} onClick={()=>{setPlaying(false);setStep(0)}} title="First">⟸</button>
        <button style={btnS} onClick={()=>{setPlaying(false);setStep(s=>Math.max(0,s-1))}} title="Prev">◀</button>
        <button style={{...btnS,background:playing?"#ef444420":"#f59e0b",borderColor:playing?"#ef4444":"#f59e0b",color:playing?"#ef4444":"#000",fontWeight:700,minWidth:88}} onClick={()=>setPlaying(p=>!p)}>
          {playing?"⏸ Pause":"▶ Play"}
        </button>
        <button style={btnS} onClick={()=>{setPlaying(false);setStep(s=>Math.min(total-1,s+1))}} title="Next">▶</button>
        <button style={btnS} onClick={()=>{setPlaying(false);setStep(total-1)}} title="Last">⟹</button>
        <span style={{fontSize:11,color:muted,marginLeft:6}}>{step+1} / {total}</span>
        <button style={btnS} onClick={()=>setSpd(s=>s===1?2:s===2?0.5:1)} title="Playback speed">{spd}x</button>
      </div>
    </div>
  );
}
