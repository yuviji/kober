import type { NextConfig } from "next";

const nextConfig: NextConfig = {
  // Keep `next dev` from writing AGENTS.md into the app directory.
  agentRules: false,
};

export default nextConfig;
