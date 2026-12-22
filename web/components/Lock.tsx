"use client";

import { Fragment, useCallback, useEffect, useMemo, useRef, useState } from "react";
import type { CSSProperties, ReactNode } from "react";
import { formatM } from "@/lib/format";
import type { NearMiss, Pair, SourceSpan } from "@/lib/types";
import styles from "./Lock.module.css";

type Mode = "match" | "near";
type Phase = "idle" | "run" | "rest" | "swap";
type Side = "target" | "candidate";

type Row = {
  key: string;
  offset: number | null;
  tBytes: string | null;
  tAsm: string | null;
  cBytes: string | null;
  cAsm: string | null;
  ok: boolean;
  srcT: SourceSpan | null;
  srcC: SourceSpan | null;
};

const PROVENANCE: Record<Mode, string> = {
  match: "Written by hand to show the check, not by a miner.",
  near: "Written by hand to miss on purpose, not by a miner.",
};

// Timing from the motion tokens (globals.css): rows land on a 28 ms cadence and
// take 160 ms; the count springs in after the last row, the mapping 150 ms later.
const STAGGER = 28;
const ROW = 160;
const MAP_DELAY = 150;
const MAP_HOLD = 1200;

function hex2(n: number) {
  return n.toString(16).padStart(2, "0");
}

function byteCount(hex: string | null) {
  return hex === null ? 0 : hex.split(" ").length;
}

function Bytes({ hex, against }: { hex: string | null; against?: string | null }) {
  if (hex === null) return <span className={styles.none}>none</span>;
  const other = against ? against.split(" ") : null;
  return (
    <>
      {hex.split(" ").map((b, i) => (
        <Fragment key={i}>
          {i > 0 && " "}
          <span className={other && other[i] !== b ? `${styles.b} ${styles.diff}` : styles.b}>{b}</span>
        </Fragment>
      ))}
    </>
  );
}

function Asm({ text }: { text: string | null }) {
  if (text === null) return <span className={styles.none}>none</span>;
  const space = text.indexOf(" ");
  if (space < 0) return <span className={styles.mnemonic}>{text}</span>;
  return (
    <>
      <span className={styles.mnemonic}>{text.slice(0, space)}</span> {text.slice(space + 1)}
    </>
  );
}

const spanKey = (s: SourceSpan) => `${s.line}:${s.col}`;

function Source({
  code,
  marks,
  lit,
  changedLines,
}: {
  code: string;
  /** Every token an instruction maps to; each renders as a mark that can light. */
  marks: SourceSpan[];
  lit: Set<string>;
  changedLines?: number[];
}) {
  const lines = code.replace(/\n$/, "").split("\n");
  return (
    <pre className={styles.code}>
      <code>
        {lines.map((text, i) => {
          const n = i + 1;
          const here = marks
            .filter((m) => m.line === n)
            .sort((a, b) => a.col - b.col)
            .filter((m, k, all) => k === 0 || m.col !== all[k - 1].col);
          const parts: ReactNode[] = [];
          let at = 0;
          for (const m of here) {
            const start = m.col - 1;
            if (start < at) continue;
            parts.push(text.slice(at, start));
            parts.push(
              <mark key={start} className={styles.tok} data-on={lit.has(spanKey(m))}>
                {text.slice(start, start + m.len)}
              </mark>,
            );
            at = start + m.len;
          }
          parts.push(text.slice(at));
          const changed = changedLines?.includes(n);
          return (
            <span key={n} className={changed ? `${styles.line} ${styles.lineMiss}` : styles.line}>
              {parts}
            </span>
          );
        })}
      </code>
    </pre>
  );
}

export function Lock({ pair, near }: { pair: Pair; near: NearMiss }) {
  const [mode, setMode] = useState<Mode>("match");
  const [phase, setPhase] = useState<Phase>("idle");
  const [hover, setHover] = useState<number | null>(null);
  const [open, setOpen] = useState<number | null>(null);
  const [auto, setAuto] = useState<number[] | null>(null);
  const [tab, setTab] = useState<Side>("candidate");
  const [blink, setBlink] = useState(0);
  const [swapped, setSwapped] = useState(false);
  const table = useRef<HTMLTableElement>(null);
  const timers = useRef<number[]>([]);
  const ran = useRef(false);

  const matchRows: Row[] = useMemo(
    () =>
      pair.instructions.map((ins, i) => ({
        key: `t${i}`,
        offset: ins.offset,
        tBytes: ins.bytes,
        tAsm: ins.asm_target,
        cBytes: ins.candidate_bytes,
        cAsm: ins.asm_candidate,
        ok: ins.match,
        srcT: ins.src_target,
        srcC: ins.src_recovered,
      })),
    [pair],
  );

  const nearRows: Row[] = useMemo(
    () =>
      near.ops.map((op, k) => {
        const t = op.target_index === null ? null : pair.instructions[op.target_index];
        return {
          key: op.target_index === null ? `ins${k}` : `t${op.target_index}`,
          offset: t ? t.offset : null,
          tBytes: t ? t.bytes : null,
          tAsm: t ? t.asm_target : null,
          cBytes: op.candidate_bytes,
          cAsm: op.asm_candidate,
          ok: op.op === "equal",
          srcT: t ? t.src_target : null,
          // The DWARF mapping was built for recovered.c only; near.c gets none.
          srcC: null,
        };
      }),
    [near, pair],
  );

  const rows = mode === "match" ? matchRows : nearRows;

  // Rows whose candidate differs between recovered.c and near.c. Only these
  // move on the toggle; every other row stays perfectly still.
  const changed = useMemo(
    () => new Set(nearRows.filter((r) => !r.ok).map((r) => r.key)),
    [nearRows],
  );

  // The rows the ×31 caption is about: the shift and the subtract.
  const lineup = useMemo(
    () =>
      pair.mapping_verified
        ? pair.instructions.flatMap((ins, i) => (/^(shl|sub) /.test(ins.asm_target) ? [i] : []))
        : [],
    [pair],
  );

  const clearTimers = () => {
    timers.current.forEach((t) => window.clearTimeout(t));
    timers.current = [];
  };

  const run = useCallback(
    (forMode: Mode) => {
      clearTimers();
      setAuto(null);
      setPhase("run");
      const last = (rows.length - 1) * STAGGER + ROW;
      const later = (ms: number, fn: () => void) => timers.current.push(window.setTimeout(fn, ms));
      if (forMode === "match" && lineup.length > 0) {
        later(last + MAP_DELAY, () => setAuto(lineup));
        later(last + MAP_DELAY + MAP_HOLD, () => setAuto(null));
      }
      // Detach the lock animations once they have all ended; "rest" looks
      // identical to their end state.
      later(last + MAP_DELAY + MAP_HOLD + 200, () => setPhase("rest"));
    },
    [rows.length, lineup],
  );

  const motionOn = () => document.documentElement.classList.contains("km");

  useEffect(() => {
    document.documentElement.dataset.lock = "1";
    if (!motionOn()) return;
    const el = table.current;
    if (!el) return;
    const obs = new IntersectionObserver(
      (entries) => {
        if (ran.current || !entries.some((e) => e.isIntersecting)) return;
        ran.current = true;
        obs.disconnect();
        const fonts = document.fonts ? document.fonts.ready : Promise.resolve();
        Promise.race([fonts, new Promise((r) => setTimeout(r, 300))]).then(() => run("match"));
      },
      { threshold: 0.4 },
    );
    obs.observe(el);
    return () => {
      obs.disconnect();
      clearTimers();
    };
    // The lock plays once on first view; Replay handles the rest.
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, []);

  function replay() {
    if (!motionOn()) {
      setBlink((b) => b + 1);
      return;
    }
    clearTimers();
    setAuto(null);
    setPhase("idle");
    requestAnimationFrame(() => requestAnimationFrame(() => run(mode)));
  }

  function choose(next: Mode) {
    if (next === mode) return;
    clearTimers();
    setAuto(null);
    setOpen(null);
    setHover(null);
    setPhase("swap");
    setSwapped(true);
    setMode(next);
  }

  const active = hover ?? open;
  const lit = auto ?? (active === null ? [] : [active]);
  const spansOf = (side: Side, which: number[]) =>
    which.flatMap((i) => {
      const r = rows[i];
      const s = r ? (side === "target" ? r.srcT : r.srcC) : null;
      return s ? [s] : [];
    });
  const every = rows.map((_, i) => i);
  const litSet = (side: Side) => new Set(spansOf(side, lit).map(spanKey));

  const totalBytes = byteCount(rows.map((r) => r.tBytes).filter(Boolean).join(" ") || null);
  const matchedBytes = rows.reduce((n, r) => n + (r.ok ? byteCount(r.tBytes) : 0), 0);
  const differing = rows.filter((r) => !r.ok).length;
  const candFile = mode === "match" ? "recovered" : "near";
  const lastRowDelay = (rows.length - 1) * STAGGER + ROW;
  const sha = pair.target_sha256;

  const status =
    mode === "match"
      ? pair.verdict.exact
        ? `${matchedBytes} / ${totalBytes}`
        : `m = ${formatM(pair.verdict.m)}`
      : `m = ${formatM(near.verdict.m)}`;
  const statusOk = mode === "match" && pair.verdict.exact;

  const lineA =
    mode === "match" ? (
      <>
        bytes match · sha256 <span title={sha}>{sha.slice(0, 8)}…</span>
        <span className="sr-only"> (full hash {sha})</span>
      </>
    ) : (
      <>
        {differing} of {pair.instructions.length} instructions differ · d = {near.d} · s ={" "}
        {near.s.toFixed(3)}
      </>
    );
  const lineB =
    mode === "match"
      ? lineup.length > 0
        ? "×31 is a shift and a subtract. Same bytes."
        : null
      : near.s > 0
        ? `Close is not a match. This one scores ${near.s.toFixed(2)} of a match; near misses score only above m = 0.9, and at most a fifth.`
        : "Close is not a match. This one pays nothing: near misses score only above m = 0.9.";

  const style = {
    "--n": rows.length,
    "--count-delay": `${lastRowDelay}ms`,
  } as CSSProperties;

  return (
    <div
      className={styles.lock}
      data-phase={phase}
      data-mode={mode}
      data-swapped={swapped}
      style={style}
    >
      <div className={styles.sources}>
        <div className={styles.tabs} role="tablist" aria-label="C source">
          {(["target", "candidate"] as const).map((side) => (
            <button
              key={side}
              type="button"
              role="tab"
              id={`tab-${side}`}
              aria-selected={tab === side}
              aria-controls={`pane-${side}`}
              className={styles.tab}
              onClick={() => setTab(side)}
            >
              {side === "target" ? "target.c" : `${candFile}.c`}
            </button>
          ))}
        </div>
        <div
          className={styles.pane}
          id="pane-target"
          role="tabpanel"
          aria-labelledby="tab-target"
          data-active={tab === "target"}
        >
          <p className={styles.file}>target.c</p>
          <p className={styles.prov}>Private in a real task. A miner sees only its bytes.</p>
          <Source code={pair.target_c} marks={spansOf("target", every)} lit={litSet("target")} />
        </div>
        <div
          className={styles.pane}
          id="pane-candidate"
          role="tabpanel"
          aria-labelledby="tab-candidate"
          data-active={tab === "candidate"}
        >
          <div key={mode} className={styles.swapPane}>
            <p className={styles.file}>{candFile}.c</p>
            <p className={styles.prov}>{PROVENANCE[mode]}</p>
            {mode === "match" ? (
              <Source
                code={pair.recovered_c}
                marks={spansOf("candidate", every)}
                lit={litSet("candidate")}
              />
            ) : (
              <Source
                code={near.near_c}
                marks={[]}
                lit={new Set()}
                changedLines={near.changed_lines}
              />
            )}
          </div>
        </div>
      </div>

      <div className={styles.countRow}>
        <p
          key={`${mode}-${blink}`}
          className={`${styles.count} ${statusOk ? styles.countOk : styles.countMiss} ${blink ? styles.blink : ""}`}
          aria-live="polite"
        >
          {status}
          <span className="sr-only">
            {statusOk ? " bytes match" : `, no match, ${differing} instruction differs`}
          </span>
        </p>
        <div className={styles.captions}>
          <p key={`a-${mode}`} className={styles.hashLine}>
            {lineA}
          </p>
          {lineB && (
            <p key={`b-${mode}`} className={mode === "match" ? styles.mapLine : styles.missLine}>
              {lineB}
            </p>
          )}
        </div>
        <p className={styles.provPhone}>{PROVENANCE[mode]}</p>
        <div className={styles.controls}>
          <div className={styles.segment} role="group" aria-label="Candidate">
            <span className={styles.thumb} aria-hidden="true" />
            <button
              type="button"
              aria-pressed={mode === "match"}
              className={styles.segBtn}
              onClick={() => choose("match")}
            >
              Match
            </button>
            <button
              type="button"
              aria-pressed={mode === "near"}
              className={styles.segBtn}
              onClick={() => choose("near")}
            >
              Near miss
            </button>
          </div>
          <button type="button" className={styles.replay} onClick={replay}>
            Replay the check
          </button>
        </div>
      </div>

      <table ref={table} className={styles.table}>
        <caption className="sr-only">
          {`Machine code of ${pair.symbol}, one row per instruction: target.o against ${candFile}.o`}
        </caption>
        <thead>
          <tr>
            <th scope="col" className={styles.cOff}>
              <span className="sr-only">Offset</span>
            </th>
            <th scope="col" className={styles.cBytes}>
              target.o
            </th>
            <th scope="col" className={styles.cAsm}>
              <span className="sr-only">target.o instruction</span>
            </th>
            <th scope="col" className={styles.cBar}>
              <span className="sr-only">State</span>
            </th>
            <th scope="col" className={styles.cBytes}>
              {candFile}.o
            </th>
            <th scope="col" className={styles.cAsm}>
              <span className="sr-only">{candFile}.o instruction</span>
            </th>
          </tr>
        </thead>
        <tbody>
          {rows.map((r, i) => {
            const isLit = lit.includes(i);
            return (
              <tr
                key={r.key}
                style={{ "--i": i } as CSSProperties}
                data-ok={r.ok}
                data-lit={isLit}
                data-open={open === i}
                data-changed={changed.has(r.key)}
                onMouseEnter={() => setHover(i)}
                onMouseLeave={() => setHover(null)}
              >
                <td className={styles.cOff}>
                  <button
                    type="button"
                    className={styles.offBtn}
                    aria-expanded={open === i}
                    aria-label={`Offset 0x${r.offset === null ? "--" : hex2(r.offset)}: ${r.tAsm ?? "no target instruction"}. Show its source.`}
                    onClick={() => setOpen(open === i ? null : i)}
                    onFocus={() => setHover(i)}
                    onBlur={() => setHover(null)}
                  >
                    {r.offset === null ? "--" : hex2(r.offset)}
                  </button>
                </td>
                <td className={`${styles.cBytes} ${styles.tBytes}`}>
                  <Bytes hex={r.tBytes} />
                </td>
                <td className={`${styles.cAsm} ${styles.tAsm}`}>
                  <Asm text={r.tAsm} />
                </td>
                <td className={styles.cBar}>
                  <span className={styles.bar} aria-hidden="true" />
                  <span className="sr-only">{r.ok ? "match" : "differs"}</span>
                </td>
                <td className={`${styles.cBytes} ${styles.cand}`}>
                  <span key={changed.has(r.key) ? mode : "same"} className={styles.swap}>
                    <Bytes hex={r.cBytes} against={r.ok ? null : r.tBytes} />
                  </span>
                </td>
                <td className={`${styles.cAsm} ${styles.candAsm}`}>
                  <span key={changed.has(r.key) ? mode : "same"} className={styles.swap}>
                    <span className={styles.asmIn}>
                      <Asm text={r.cAsm} />
                    </span>
                  </span>
                </td>
              </tr>
            );
          })}
        </tbody>
      </table>
    </div>
  );
}
