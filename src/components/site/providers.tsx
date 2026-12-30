"use client";
import { useGSAP } from "@gsap/react";
import gsap from "gsap";
import Lenis from "lenis";
import { MotionConfig } from "motion/react";
import { ThemeProvider } from "next-themes";
import { usePathname, useRouter } from "next/navigation";
import { useEffect } from "react";
import { Toaster } from "sonner";
import { useStore } from "@/lib/store";
gsap.registerPlugin(useGSAP);

export function Providers({ children, version }: { children: React.ReactNode; version: string }) {
  const router = useRouter(), path = usePathname();
  useEffect(() => { useStore.persist.rehydrate(); if (matchMedia("(prefers-reduced-motion: reduce)").matches) gsap.globalTimeline.timeScale(1000); }, []);
  // smooth page scrolling; the workspace has its own panels
  useEffect(() => {
    if (path.startsWith("/learn") || matchMedia("(prefers-reduced-motion: reduce)").matches) return;
    const l = new Lenis({ lerp: 0.14, anchors: { offset: -80 }, prevent: (n) => !!n.closest("pre,[data-scroll],[role=dialog]") }); let id = 0; const f = (t: number) => { l.raf(t); id = requestAnimationFrame(f); }; id = requestAnimationFrame(f);
    return () => { cancelAnimationFrame(id); l.destroy(); };
  }, [path]);
  // when a file in DSA Patterns changes, show it without a manual reload
  useEffect(() => {
    let v = version; const look = async () => { if (document.hidden) return; try { const j = await (await fetch("/api/version")).json(); if (j.v !== v) { v = j.v; router.refresh(); } } catch {} };
    const t = setInterval(look, 4000); window.addEventListener("focus", look); return () => { clearInterval(t); window.removeEventListener("focus", look); };
  }, [version, router]);
  return <ThemeProvider attribute="class" defaultTheme="dark" themes={["light", "dark", "chalk"]} storageKey="dsa-visualizer-theme" enableSystem disableTransitionOnChange><MotionConfig reducedMotion="user">{children}<Toaster position="bottom-center" style={{ "--normal-bg": "var(--popover)", "--normal-text": "var(--foreground)", "--normal-border": "var(--border)" } as React.CSSProperties} /></MotionConfig></ThemeProvider>;
}
