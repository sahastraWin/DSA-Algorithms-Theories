import { Notes } from "@/components/site/markdown";
import fs from "node:fs"; import path from "node:path";
import { ROOT } from "@/lib/config";
export const metadata = { title: "How to use" };
export default function Page() { return <div className="mx-auto max-w-3xl px-5 py-10"><Notes md={fs.readFileSync(path.join(ROOT, "content", "guide.md"), "utf8")} /></div>; }
