"use client";
import { useSyncExternalStore } from "react";
export function useMedia(q: string, server = true) {
  return useSyncExternalStore((f) => { const m = matchMedia(q); m.addEventListener("change", f); return () => m.removeEventListener("change", f); }, () => matchMedia(q).matches, () => server);
}
