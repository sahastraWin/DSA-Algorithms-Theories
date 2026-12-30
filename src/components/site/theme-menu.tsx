"use client";
import { MonitorCog, Moon, PenLine, Sun } from "lucide-react";
import { useTheme } from "next-themes";
import { Button } from "@/components/ui/button";
import { DropdownMenu, DropdownMenuContent, DropdownMenuRadioGroup, DropdownMenuRadioItem, DropdownMenuTrigger } from "@/components/ui/dropdown-menu";

// each swatch takes its colours from the theme it stands for, because the class sets the variables
const T = [["light", "Paper", "Light", Sun], ["dark", "Midnight", "Dark", Moon], ["chalk", "Chalkboard", "Slate and chalk", PenLine]] as const;
export function ThemeMenu() {
  const { theme, setTheme } = useTheme();
  return (
    <DropdownMenu>
      <DropdownMenuTrigger render={<Button variant="ghost" size="icon-lg" aria-label="Change theme" title="Change theme" />}>
        <Sun className="hidden [:root:not(.dark,.chalk)_&]:block" /><Moon className="hidden [.dark_&]:block" /><PenLine className="hidden [.chalk_&]:block" />
      </DropdownMenuTrigger>
      <DropdownMenuContent align="end" className="w-60 p-1.5">
        <DropdownMenuRadioGroup value={theme ?? "dark"} onValueChange={(v) => setTheme(v as string)}>
          {T.map(([id, name, sub]) => (
            <DropdownMenuRadioItem closeOnClick key={id} value={id} className="gap-3 py-2">
              <span aria-hidden className={`${id === "light" ? "paper" : id} flex h-9 w-12 shrink-0 items-end gap-0.5 rounded-md border bg-(--background) p-1.5`}>
                <i className="h-2.5 flex-1 rounded-[2px] bg-(--read)" /><i className="h-4 flex-1 rounded-[2px] bg-(--primary)" /><i className="h-5.5 flex-1 rounded-[2px] bg-(--done)" />
              </span>
              <span className="leading-tight"><span className="block font-medium">{name}</span><span className="text-xs text-muted-foreground">{sub}</span></span>
            </DropdownMenuRadioItem>
          ))}
          <DropdownMenuRadioItem closeOnClick value="system" className="gap-3 py-2"><span aria-hidden className="flex h-9 w-12 shrink-0 items-center justify-center rounded-md border"><MonitorCog className="size-4" /></span><span className="leading-tight"><span className="block font-medium">Automatic</span><span className="text-xs text-muted-foreground">Same as Windows</span></span></DropdownMenuRadioItem>
        </DropdownMenuRadioGroup>
      </DropdownMenuContent>
    </DropdownMenu>
  );
}
