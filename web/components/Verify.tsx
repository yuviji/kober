"use client";

import { useEffect, useRef, useState } from "react";
import type { VerifyRun } from "@/lib/types";
import { ShellCommand } from "./ShellCommand";
import styles from "./Verify.module.css";

type Host = "linux" | "mac";
type CopyState = "idle" | "copied" | "manual";

// The human verdict line (MATCH / NO MATCH) is what a judge should look for.
const isResult = (text: string) => /^(MATCH|NO MATCH)\b/.test(text);

function Line({ text, varying }: { text: string; varying: string }) {
  const at = varying ? text.indexOf(varying) : -1;
  if (at < 0) return <>{text}</>;
  return (
    <>
      {text.slice(0, at)}
      <span className={styles.varying}>{varying}</span>
      {text.slice(at + varying.length)}
    </>
  );
}

export function Verify({ run }: { run: VerifyRun }) {
  const [host, setHost] = useState<Host>("linux");
  const [copy, setCopy] = useState<CopyState>("idle");
  const [sweep, setSweep] = useState(0);
  const cmdRef = useRef<HTMLPreElement>(null);
  const command = host === "linux" ? run.command : run.mac_command;

  useEffect(() => {
    if (copy === "idle") return;
    const t = window.setTimeout(() => setCopy("idle"), copy === "copied" ? 1500 : 4000);
    return () => window.clearTimeout(t);
  }, [copy]);

  async function onCopy() {
    try {
      await navigator.clipboard.writeText(command);
      setCopy("copied");
      setSweep((n) => n + 1);
    } catch {
      const el = cmdRef.current;
      if (el) {
        const range = document.createRange();
        range.selectNodeContents(el);
        const sel = window.getSelection();
        sel?.removeAllRanges();
        sel?.addRange(range);
      }
      setCopy("manual");
    }
  }

  const mac = typeof navigator !== "undefined" && /Mac|iPhone|iPad/.test(navigator.platform);
  const label = copy === "copied" ? "Copied" : copy === "manual" ? (mac ? "Press ⌘C" : "Press Ctrl+C") : "Copy";

  return (
    <div className={styles.verify}>
      <div className={styles.hostTabs} role="tablist" aria-label="Your machine">
        {(["linux", "mac"] as const).map((h) => (
          <button
            key={h}
            type="button"
            role="tab"
            id={`host-${h}`}
            aria-selected={host === h}
            aria-controls="verify-command"
            className={styles.hostTab}
            onClick={() => {
              setHost(h);
              setCopy("idle");
            }}
          >
            {h === "linux" ? "Linux" : "Mac"}
          </button>
        ))}
      </div>

      <div
        className={styles.commandRow}
        id="verify-command"
        role="tabpanel"
        aria-labelledby={`host-${host}`}
      >
        <pre ref={cmdRef} className={styles.command}>
          <span className={styles.prompt} aria-hidden="true">
            ${" "}
          </span>
          <ShellCommand command={command} />
        </pre>
        <button type="button" className={styles.copy} onClick={onCopy} data-state={copy}>
          {label}
        </button>
        <span className="sr-only" aria-live="polite">
          {copy === "copied" ? "Command copied" : copy === "manual" ? "Command selected" : ""}
        </span>
      </div>

      <p className={styles.expect}>What it prints, from a real run (exit {run.exit_code}):</p>
      <pre className={styles.transcript}>
        {run.lines.map((l, i) => (
          <span
            key={isResult(l.text) ? `r${sweep}` : i}
            className={isResult(l.text) ? `${styles.tline} ${styles.result}` : styles.tline}
            data-sweep={isResult(l.text) && sweep > 0}
          >
            <span className={styles.stream}>{l.stream}</span>
            <span className={styles.text}>
              <Line text={l.text} varying={run.varying} />
            </span>
          </span>
        ))}
      </pre>
    </div>
  );
}
