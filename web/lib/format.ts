/**
 * m to four decimals. A value below 1, or below the pay line, never rounds up
 * onto it: 0.89996 shows as 0.8999, not 0.9000.
 */
export function formatM(m: number, payLine = 0.9): string {
  const rounded = Number(m.toFixed(4));
  const crosses = (limit: number) => m < limit && rounded >= limit;
  return (crosses(1) || crosses(payLine) ? Math.floor(m * 1e4) / 1e4 : rounded).toFixed(4);
}

/** A share of weight as a percentage. Only exactly 0 and 1 show as 0% and 100%. */
export function formatShare(share: number): string {
  if (share <= 0) return "0%";
  if (share >= 1) return "100%";
  const percent = 100 * share;
  if (percent < 0.01) return "<0.01%";
  return `${Math.min(percent, 99.99).toFixed(2)}%`;
}
