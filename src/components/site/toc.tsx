"use client";
import { useScroll, useSpring, motion } from "motion/react";
import { useEffect, useRef, useState } from "react";
import type { Heading } from "@/lib/types";
import { cn } from "@/lib/utils";
export function Toc({ items }: { items: Heading[] }) {
  const [on, set] = useState(""); const box = useRef<HTMLElement>(null);
  useEffect(() => { const h = () => { let c = ""; for (const x of items) { const e = document.getElementById(x.id); if (e && e.getBoundingClientRect().top < 140) c = x.id; else if (e) break; } set(c); }; h(); let t = 0; const f = () => { cancelAnimationFrame(t); t = requestAnimationFrame(h); }; addEventListener("scroll", f, { passive: true }); return () => removeEventListener("scroll", f); }, [items]);
  useEffect(() => { const b = box.current, e = b?.querySelector<HTMLElement>("[aria-current]"); if (b && e) b.scrollTo({ top: e.offsetTop - b.clientHeight / 2 }); }, [on]);
  return <nav ref={box} data-scroll aria-label="On this page" className="relative max-h-[calc(100dvh-7rem)] overflow-auto text-[13px]">{items.map((h) => <a key={h.id} href={`#${h.id}`} aria-current={on === h.id || undefined} className={cn("block border-l-2 border-transparent py-1 leading-snug text-muted-foreground transition-colors hover:text-foreground", h.level === 2 ? "pl-3 font-medium" : "pl-6", on === h.id && "border-(--acc) text-foreground")}>{h.text}</a>)}</nav>;
}
export function ReadingBar() { const { scrollYProgress } = useScroll(); const x = useSpring(scrollYProgress, { stiffness: 200, damping: 40 }); return <motion.div aria-hidden className="fixed inset-x-0 top-14 z-40 h-0.5 origin-left bg-(--acc)" style={{ scaleX: x }} />; }
