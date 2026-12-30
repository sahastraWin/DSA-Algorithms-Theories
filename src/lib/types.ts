export type Entry = {
  path: string; // relative to DSA Patterns, without .cpp
  topic: string; category: string; title: string; summary: string; type: string;
  tc?: string; sc?: string; lines: number; concept: boolean; input: boolean;
};
export type TopicInfo = { id: string; name: string; icon: string; color: string; tip: string; count: number; categories: number };
export type NoteMeta = { slug: string; title: string; file: string; group: string; combined: string; topic: string; kind: "theory" | "algorithms" };
export type NoteRef = { slug: string; title: string; id: string; heading: string };
export type Heading = { id: string; text: string; level: number };
export type DocSection = { title: string; text: string };
export type { RunResult, TraceEvent, TraceResult } from "./tracer/run.ts";
