import type { Verdict } from "@/lib/types";
import styles from "./judge.module.css";

/** The verdict tuple from proposal section 4.2, field by field. */
export function VerdictRecord({ verdict }: { verdict: Verdict }) {
  const fields: [string, string][] = [
    ["task_id", verdict.task_id],
    ["hotkey", verdict.hotkey ?? "null"],
    ["exact", String(verdict.exact)],
    ["m", verdict.m.toFixed(2)],
    ["reject_reason", verdict.reject_reason ?? "null"],
    ["checker_version", verdict.checker_version],
  ];
  return (
    <dl className={styles.verdict}>
      {fields.map(([key, value]) => (
        <div key={key} className={styles.verdictField}>
          <dt>{key}</dt>
          <dd>{value}</dd>
        </div>
      ))}
    </dl>
  );
}
