import path from "node:path";
import { ROOT } from "./tracer/toolchain.ts";
export { ROOT };
export const CODE_DIR = process.env.DSA_PATTERNS_DIR || path.join(ROOT, "DSA Patterns");
export const PDF_DIR = process.env.DSA_NOTES_DIR || path.join(ROOT, "DSA Theory and Algorithms");
export const NOTES_DIR = path.join(ROOT, "content", "notes");
