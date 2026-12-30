import hljs from "highlight.js/lib/core";
import cpp from "highlight.js/lib/languages/cpp";
hljs.registerLanguage("cpp", cpp);
export const paint = (code: string) => hljs.highlight(code, { language: "cpp" }).value;
