"use client";
import { BookOpen, CircleHelp, Search } from "lucide-react";
import Link from "next/link";
import { usePathname, useRouter } from "next/navigation";
import { useEffect, useMemo, useState } from "react";
import { buttonVariants } from "@/components/ui/button";
import { Command, CommandDialog, CommandEmpty, CommandGroup, CommandInput, CommandItem, CommandList } from "@/components/ui/command";
import { cn } from "@/lib/utils";
import { learnUrl } from "./code-block";
import { ThemeMenu } from "./theme-menu";

export type SearchItem = { p: string; t: string; c: string; k: string };
export function Header({ items, notes }: { items: SearchItem[]; notes: { slug: string; title: string }[] }) {
  const [open, setOpen] = useState(false), [q, setQ] = useState(""); const router = useRouter(), path = usePathname();
  useEffect(() => { const h = (e: KeyboardEvent) => { if ((e.key === "k" && (e.metaKey || e.ctrlKey)) || (e.key === "/" && !(e.target as HTMLElement).closest("input,textarea,[contenteditable=true]"))) { e.preventDefault(); setOpen((x) => !x); } }; window.addEventListener("keydown", h); return () => window.removeEventListener("keydown", h); }, []);
  const hits = useMemo(() => {
    const w = q.toLowerCase().split(/\s+/).filter(Boolean); if (!w.length) return items.slice(0, 8);
    const sc = (x: SearchItem) => { const t = x.t.toLowerCase(), a = `${t} ${x.c} ${x.k} ${x.p}`.toLowerCase(); if (!w.every((y) => a.includes(y))) return -1; return w.reduce((n, y) => n + (t.startsWith(y) ? 5 : t.includes(y) ? 3 : 0), 0); };
    return items.map((x) => [sc(x), x] as const).filter(([s]) => s >= 0).sort((a, b) => b[0] - a[0]).slice(0, 40).map(([, x]) => x);
  }, [q, items]);
  const nh = notes.filter((n) => q && n.title.toLowerCase().includes(q.toLowerCase())).slice(0, 6);
  const go = (u: string) => { setOpen(false); setQ(""); router.push(u); };
  return (
    <header className="ledge sticky top-0 z-50 h-14 border-b bg-background/85 backdrop-blur-xl">
      <div className="mx-auto flex h-full max-w-[1800px] items-center gap-2 px-4">
        <Link href="/" className="mr-2 rounded font-mono text-lg font-bold tracking-tight" aria-label="DSA Pattern Visualizer, home"><span className="text-primary">&lt;</span>DSA<span className="text-primary">/&gt;</span></Link>
        <Link href="/notes" aria-current={path.startsWith("/notes") ? "page" : undefined} className={cn(buttonVariants({ variant: "ghost" }), "text-muted-foreground aria-[current]:bg-muted aria-[current]:text-foreground")}><BookOpen /> Notes</Link>
        <Link href="/guide" aria-current={path === "/guide" ? "page" : undefined} className={cn(buttonVariants({ variant: "ghost" }), "text-muted-foreground aria-[current]:bg-muted aria-[current]:text-foreground")}><CircleHelp /> <span className="max-sm:sr-only">How to use</span></Link>
        <span className="flex-1" />
        <button onClick={() => setOpen(true)} className="flex h-9 items-center gap-2 rounded-lg border border-input bg-field px-3 text-sm text-muted-foreground transition-colors hover:text-foreground sm:w-64"><Search className="size-4" /><span className="max-sm:sr-only">Search programs</span><kbd className="ml-auto rounded border px-1.5 font-mono text-[10px] max-sm:hidden">Ctrl K</kbd></button>
        <ThemeMenu />
      </div>
      <CommandDialog open={open} onOpenChange={setOpen} title="Search" description="Find a program or a note">
        <Command shouldFilter={false}>
          <CommandInput placeholder="Try “sliding window” or “dijkstra”" value={q} onValueChange={setQ} />
          <CommandList data-scroll>
            <CommandEmpty>Nothing found for “{q}”.</CommandEmpty>
            {nh.length > 0 && <CommandGroup heading="Notes">{nh.map((n) => <CommandItem key={n.slug} value={"n" + n.slug} onSelect={() => go(`/notes/${n.slug}`)}><BookOpen />{n.title}</CommandItem>)}</CommandGroup>}
            {hits.length > 0 && <CommandGroup heading="Programs">{hits.map((x) => <CommandItem key={x.p} value={x.p} onSelect={() => go(learnUrl(x.p))}><span className="truncate">{x.t}</span><span className="ml-auto shrink-0 pl-3 text-xs text-muted-foreground">{x.k} · {x.c}</span></CommandItem>)}</CommandGroup>}
          </CommandList>
        </Command>
      </CommandDialog>
    </header>
  );
}
