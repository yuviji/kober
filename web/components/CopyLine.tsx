"use client";

import { useEffect, useState } from "react";
import styles from "./CopyLine.module.css";
import { ShellCommand } from "./ShellCommand";

type Props = {
  command: string;
  label: string;
};

export function CopyLine({ command, label }: Props) {
  const [copied, setCopied] = useState(false);

  useEffect(() => {
    if (!copied) return;
    const t = setTimeout(() => setCopied(false), 2000);
    return () => clearTimeout(t);
  }, [copied]);

  async function copy() {
    try {
      await navigator.clipboard.writeText(command);
      setCopied(true);
    } catch {
      // Clipboard can be blocked (insecure origin, permissions). The command
      // stays selectable, so leave the button as is.
    }
  }

  return (
    <div className={styles.line}>
      <pre className={styles.command}>
        <ShellCommand command={command} />
      </pre>
      <button type="button" className={styles.button} onClick={copy} aria-label={`Copy ${label}`}>
        {copied ? "Copied" : "Copy"}
      </button>
      <span className={styles.status} aria-live="polite">
        {copied ? `${label} copied` : ""}
      </span>
    </div>
  );
}
