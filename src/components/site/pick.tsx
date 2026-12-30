"use client";
import { Select, SelectContent, SelectItem, SelectTrigger, SelectValue } from "@/components/ui/select";
import { cn } from "@/lib/utils";
/** Small dropdown used in the tool bars. */
export function Pick({ label, value, items, on, className }: { label: string; value: string; items: { value: string; label: string }[]; on: (v: string) => void; className?: string }) {
  return (
    <Select value={value} items={items} onValueChange={(v) => on(v as string)}>
      <SelectTrigger size="sm" aria-label={label} className={cn("bg-field font-mono text-xs text-foreground", className)}><SelectValue className="truncate" /></SelectTrigger>
      <SelectContent className="w-max max-w-96 min-w-(--anchor-width)">{items.map((x) => <SelectItem key={x.value} value={x.value} className="font-mono text-xs">{x.label}</SelectItem>)}</SelectContent>
    </Select>
  );
}
