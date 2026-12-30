import type { NextConfig } from "next";

const nextConfig: NextConfig = {
  // pages read DSA Patterns on every request, so nothing is cached between edits
  devIndicators: false,
  turbopack: {
    rules: {
      "*.css": {
        loaders: ["@tailwindcss/turbopack"],
        as: "*.css",
      },
    },
  },
};

export default nextConfig;
