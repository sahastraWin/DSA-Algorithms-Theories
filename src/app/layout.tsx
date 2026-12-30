import type { Metadata } from "next";
import { connection } from "next/server";
import "./globals.css";
import { Header } from "@/components/site/header";
import { Providers } from "@/components/site/providers";
import { catalog, topics } from "@/lib/catalog";
import { allNotes } from "@/lib/notes";

export const metadata: Metadata = { title: { default: "DSA Pattern Visualizer", template: "%s · DSA Visualizer" }, description: "Watch every C++ pattern run line by line, read its notes and practise it side by side." };

export default async function Root({ children }: { children: React.ReactNode }) {
  await connection(); // read the folder on every request
  const names = new Map(topics().map((t) => [t.id, t.name])); const { entries, version } = catalog();
  return (
    <html lang="en" suppressHydrationWarning>
      <body className="min-h-dvh bg-background font-sans text-foreground antialiased">
        <Providers version={version}>
          <Header items={entries.map((e) => ({ p: e.path, t: e.title, c: e.category, k: names.get(e.topic) ?? e.topic }))} notes={allNotes().map((n) => ({ slug: n.slug, title: n.title }))} />
          <main>{children}</main>
        </Providers>
      </body>
    </html>
  );
}
