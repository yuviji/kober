import type { MinerRoundResult, ModelMiner, ModelTask, TestnetNeuron, TestnetRound, TestnetState, WeightCommit } from "@/lib/types";
import { formatM, formatShare } from "@/lib/format";
import { ShellCommand } from "./ShellCommand";
import styles from "./TestnetRound.module.css";

const n = (x: number) => x.toLocaleString("en-US");
const short = (ss58: string) => `${ss58.slice(0, 6)}…${ss58.slice(-5)}`;

const MINER_LABEL: Record<string, string> = {
  "miner-floor": "floor",
  "miner-base": "baseline",
  "miner-null": "null",
};

const ANSWERED_BY: Record<ModelTask["answered_by"], string> = {
  model: "model",
  search: "model, then local search",
  floor: "floor miner",
};

const list = (items: string[]) =>
  items.length < 2 ? items.join("") : `${items.slice(0, -1).join(", ")} and ${items[items.length - 1]}`;

function rejects(r: MinerRoundResult) {
  const parts = Object.entries(r.rejects).map(([why, count]) => `${count} × ${why}`);
  return parts.length ? parts.join(", ") : "none";
}

// The verdict record exactly as the validator wrote it: field order kept,
// one field per line, values untouched.
function record(v: Record<string, unknown>) {
  const body = Object.entries(v)
    .map(([k, val]) => `  ${JSON.stringify(k)}: ${JSON.stringify(val)}`)
    .join(",\n");
  return `{\n${body}\n}`;
}

function BestM({ m, line }: { m: number; line: number }) {
  return (
    <span className={styles.bestM}>
      <span className={styles.track} aria-hidden="true">
        <span className={styles.fill} style={{ width: `${m * 100}%` }} />
        <span className={styles.payLine} style={{ left: `${line * 100}%` }} />
      </span>
      <span className={styles.mValue}>{formatM(m, line)}</span>
    </span>
  );
}

/** The model-backed miner's round, one row per task. */
function ModelTasks({ model, line }: { model: ModelMiner; line: number }) {
  const own = model.tasks.filter((t) => t.answered_by !== "floor").length;
  const declined = model.tasks.filter((t) => t.declined).length;
  const floor = model.tasks.length - own;
  return (
    <>
      <h3 className={styles.sub}>
        UID {model.uid}, task by task: {model.label}
      </h3>
      <p className={styles.modelNote}>
        Ghidra drafts the function, the model rewrites it as C, and the pinned compiler&rsquo;s diff goes back until the
        bytes match or time runs out. The model answered {own} of {model.tasks.length} tasks.{" "}
        {declined > 0 && `Its provider\u2019s safety checks stopped it on ${declined}. `}
        {floor > 0 && `The public floor miner answered the other ${floor}. `}
        Metered API spend: ${model.api_usd.toFixed(2)}.
      </p>
      <div className={styles.tableWrap} role="region" aria-label={`Tasks of UID ${model.uid}`} tabIndex={0}>
        <table className={styles.table}>
          <caption className="sr-only">{`Every task of UID ${model.uid} in this round, best first`}</caption>
          <thead>
            <tr>
              <th scope="col">Task</th>
              <th scope="col">
                m <span className={styles.legend}>| {line.toFixed(2)} pay line</span>
              </th>
              <th scope="col">Exact</th>
              <th scope="col">Answered by</th>
              <th scope="col">Tier</th>
              <th scope="col" className={styles.num}>
                Instructions
              </th>
              <th scope="col" className={styles.num}>
                Model calls
              </th>
              <th scope="col">Judged by</th>
            </tr>
          </thead>
          <tbody>
            {model.tasks.map((t) => (
              <tr key={t.task_id}>
                <td title={t.task_id}>{t.task_id.slice(0, 8)}</td>
                <td>
                  <BestM m={t.m} line={line} />
                </td>
                <td className={t.exact ? styles.exact : undefined}>{t.exact ? "exact" : "no"}</td>
                <td className={styles.rejects}>{ANSWERED_BY[t.answered_by]}</td>
                <td>{t.tier}</td>
                <td className={styles.num}>{n(t.instruction_count)}</td>
                <td className={styles.num}>{t.rounds}</td>
                <td>UID {t.validator_uid}</td>
              </tr>
            ))}
          </tbody>
        </table>
      </div>
    </>
  );
}

export function TestnetReadout({ state, round }: { state: TestnetState; round: TestnetRound }) {
  const byUid = new Map<number, TestnetNeuron>(state.neurons.map((x) => [x.uid, x]));
  const miners = [...new Set(round.results.map((r) => r.uid))].sort((a, b) => a - b);
  const best = round.results.reduce((a, b) => (b.best_m > a.best_m ? b : a));
  const bestMiner = byUid.get(best.uid);
  const label = (uid: number) => {
    if (round.model?.uid === uid) return round.model.label;
    const who = byUid.get(uid);
    return who ? (MINER_LABEL[who.name] ?? who.name) : "miner";
  };
  const named = (uids: number[]) => list(uids.map((u) => `UID ${u} (${label(u)})`));
  const validator = (uid: number) => `UID ${uid} (${byUid.get(uid)?.name ?? "validator"})`;
  const shareOf = (c: WeightCommit, uid: number) =>
    c.shares?.[uid] ?? (uid === round.burn_uid ? 1 - (c.utilisation ?? round.utilisation) : 0);
  const paid = miners.filter((uid) => round.commits.some((c) => (c.shares?.[uid] ?? 0) > 0));
  const payers = round.commits.filter((c) => paid.some((u) => (c.shares?.[u] ?? 0) > 0)).map((c) => `UID ${c.validator_uid}`);
  const unpaid = miners.filter((uid) => !paid.includes(uid));
  const nearMisses = round.over_pay_line_count - round.exact_count;
  const reveals = round.commits.map((c) => c.reveal_block).sort((a, b) => a - b);
  const commits = round.commits.map((c) => Number(c.commit.split("-")[0])).sort((a, b) => a - b);
  // Two validators, two blocks: "8,658,060 / 061", or one number when they agree.
  const span = (blocks: number[]) =>
    blocks[0] === blocks[blocks.length - 1] ? n(blocks[0]) : `${n(blocks[0])} / ${String(blocks[blocks.length - 1]).slice(-3)}`;
  const paidNobody = round.exact_count === 0 && round.over_pay_line_count === 0;

  const steps = [
    { block: round.issued_block, label: "tasks issued", shown: n(round.issued_block) },
    { block: round.answer_block, label: "answers in", shown: n(round.answer_block) },
    { block: commits[commits.length - 1], label: "weights committed, timelocked", shown: span(commits) },
    { block: round.epoch_step_block, label: "epoch step", shown: n(round.epoch_step_block) },
    { block: reveals[0], label: "revealed by the chain", shown: span(reveals) },
  ];

  return (
    <div className={styles.readout}>
      <p className={styles.result}>
        Round {round.round} judged {n(round.verdict_count)} answers from {miners.length} miners.{" "}
        {round.exact_count === 0 ? "None matched exactly" : `${round.exact_count} matched byte for byte`}
        {nearMisses > 0 && `, ${nearMisses} more got above the ${round.near_miss_threshold.toFixed(2)} pay line`}
        {paidNobody && `, none got above the ${round.near_miss_threshold.toFixed(2)} pay line`}
        {paidNobody
          ? `, so no miner was paid and UID ${round.burn_uid} received all the weight. That is what the rules say should happen.`
          : paid.length > 0
            ? `. ${named(paid)} earned weight from ${payers.length === round.commits.length && payers.length > 1 ? "every validator" : `validator ${list(payers)}`}.${unpaid.length > 0 ? ` ${named(unpaid)} earned none.` : ""}`
            : "."}
      </p>

      <dl className={styles.facts}>
        <div>
          <dt>NetUID</dt>
          <dd>{state.netuid}</dd>
        </div>
        <div>
          <dt>Network</dt>
          <dd>{state.network === "test" ? "Bittensor testnet" : state.network}</dd>
        </div>
        <div>
          <dt>Tempo</dt>
          <dd>{state.tempo} blocks</dd>
        </div>
        <div>
          <dt>Commit-reveal</dt>
          <dd>{state.commit_reveal ? "on" : "off"}</dd>
        </div>
        <div>
          <dt>Config hash</dt>
          <dd title={round.config_hash}>{round.config_hash.slice(0, 8)}…</dd>
        </div>
      </dl>

      <h3 className={styles.sub}>Where the weight went</h3>
      <p className={styles.modelNote}>
        {round.commits
          .map((c) => {
            const earned = paid.filter((u) => (c.shares?.[u] ?? 0) > 0);
            return earned.length > 0
              ? `${validator(c.validator_uid)} gave ${list(earned.map((u) => `${c.shares?.[u]} of its weight to UID ${u}`))}`
              : `${validator(c.validator_uid)} sent all its weight to UID ${round.burn_uid}, so it paid no miner`;
          })
          .join(". ")}
        . UID {round.burn_uid} receives the unpaid share.
      </p>
      <div className={styles.tableWrap} role="region" aria-label="Weights by miner" tabIndex={0}>
        <table className={`${styles.table} ${styles.weights}`}>
          <caption className="sr-only">Share of each validator&rsquo;s weight per UID</caption>
          <thead>
            <tr>
              <th scope="col">Weight to</th>
              {round.commits.map((c) => (
                <th key={c.validator_uid} scope="col" className={styles.num}>
                  UID {c.validator_uid} gave
                </th>
              ))}
            </tr>
          </thead>
          <tbody>
            {[...miners, round.burn_uid].map((uid) => (
              <tr key={uid}>
                <th scope="row" className={styles.minerName}>
                  UID {uid} · {uid === round.burn_uid ? "unpaid share, no miner" : label(uid)}
                </th>
                {round.commits.map((c) => {
                  const share = shareOf(c, uid);
                  const earned = uid !== round.burn_uid && share > 0;
                  return (
                    <td key={c.validator_uid} className={earned ? `${styles.num} ${styles.exact}` : styles.num}>
                      {share > 0 && share < 1 ? (
                        <>
                          {share} <span className={styles.percent}>({formatShare(share)})</span>
                        </>
                      ) : (
                        formatShare(share)
                      )}
                    </td>
                  );
                })}
              </tr>
            ))}
          </tbody>
        </table>
      </div>

      <h3 className={styles.sub}>The weights on chain</h3>
      <div className={styles.tableWrap} role="region" aria-label="Weight commits and reveals" tabIndex={0}>
        <table className={styles.table}>
          <caption className="sr-only">Timelocked weight commits and their reveal by the chain</caption>
          <thead>
            <tr>
              <th scope="col">Validator</th>
              <th scope="col">Commit (timelocked)</th>
              <th scope="col">Revealed by the chain</th>
              <th scope="col">Weights as stored</th>
            </tr>
          </thead>
          <tbody>
            {round.commits.map((c) => (
              <tr key={c.validator_uid}>
                <td>{validator(c.validator_uid)}</td>
                <td>{c.commit}</td>
                <td>block {n(c.reveal_block)}</td>
                <td>[{c.weights.map(([uid, w]) => `(${uid}, ${w})`).join(", ")}]</td>
              </tr>
            ))}
          </tbody>
        </table>
      </div>
      {round.commits.some((c) => c.extrinsic_hash) && (
        <dl className={styles.hashes}>
          {round.commits.map((c) => (
            <div key={c.validator_uid}>
              <dt>Extrinsic hash, {validator(c.validator_uid)}</dt>
              <dd>{c.extrinsic_hash}</dd>
            </div>
          ))}
        </dl>
      )}
      <p className={styles.note}>
        No validator sent a reveal: the chain opened both commits itself after the epoch step at block{" "}
        {n(round.epoch_step_block)}.{" "}
        {paid.length > 0
          ? "That step still ran on the round before, so these weights first count at the next one."
          : `Incentive after the step: [${round.incentive.join(", ")}].`}
      </p>

      {state.match?.round === round.round && (
        <>
          <h3 className={styles.sub}>Re-check the exact match</h3>
          <p className={styles.modelNote}>
            Task {state.match.verdict.task_id.slice(0, 8)}, {n(state.match.instruction_count)} instructions at -
            {state.match.tier}. The target object and the miner&rsquo;s C are in <code>{state.match.path}</code>. This prints{" "}
            <code>MATCH</code>:
          </p>
          <pre className={styles.record}>
            <ShellCommand command={state.match.command} />
          </pre>
        </>
      )}

      <h3 className={styles.sub}>The round, in blocks</h3>
      <ol className={styles.timeline}>
        {steps.map((s, i) => (
          <li key={s.label}>
            <span className={styles.tick} aria-hidden="true" />
            <span className={styles.block}>{s.shown}</span>
            <span className={styles.label}>{s.label}</span>
            {i > 0 && (
              <span className={styles.delta}>+{n(s.block - steps[i - 1].block)}</span>
            )}
          </li>
        ))}
      </ol>

      <h3 className={styles.sub}>What each miner got back</h3>
      <div className={styles.tableWrap} role="region" aria-label="Round table" tabIndex={0}>
        <table className={styles.table}>
          <caption className="sr-only">
            {`Round ${round.round} results per miner and validator. A near miss pays only above m = ${round.near_miss_threshold.toFixed(2)}.`}
          </caption>
          <thead>
            <tr>
              <th scope="col">Miner</th>
              <th scope="col">Judged by</th>
              <th scope="col" className={styles.num}>
                Tasks
              </th>
              <th scope="col" className={styles.num}>
                Exact
              </th>
              <th scope="col" className={styles.num}>
                &gt; {round.near_miss_threshold.toFixed(2)}
              </th>
              <th scope="col">
                Best m <span className={styles.legend}>| {round.near_miss_threshold.toFixed(2)} pay line</span>
              </th>
              <th scope="col">Rejected</th>
            </tr>
          </thead>
          {miners.map((uid) => {
            const rows = round.results
              .filter((r) => r.uid === uid)
              .sort((a, b) => a.validator_uid - b.validator_uid);
            const who = byUid.get(uid);
            return (
              <tbody key={uid}>
                {rows.map((r, i) => (
                  <tr key={r.validator_uid}>
                    {i === 0 && (
                      <th scope="rowgroup" rowSpan={rows.length} className={styles.miner}>
                        <span className={styles.minerName}>
                          UID {uid} · {label(uid)}
                        </span>
                        {who && (
                          <span className={styles.hotkey} title={who.hotkey}>
                            {short(who.hotkey)}
                          </span>
                        )}
                      </th>
                    )}
                    <td>UID {r.validator_uid}</td>
                    <td className={styles.num}>{r.tasks}</td>
                    <td className={styles.num}>{r.exact}</td>
                    <td className={styles.num}>{r.over_pay_line}</td>
                    <td>
                      <BestM m={r.best_m} line={round.near_miss_threshold} />
                    </td>
                    <td className={styles.rejects}>{rejects(r)}</td>
                  </tr>
                ))}
              </tbody>
            );
          })}
        </table>
      </div>
      <p className={styles.note}>
        {bestMiner && !round.model ? `The ${label(best.uid)} miner` : `UID ${best.uid}`}
        &rsquo;s best answer: m = {formatM(best.best_m, round.near_miss_threshold)} on an {best.best_task.tier} task of{" "}
        {n(best.best_task.instruction_count)} instructions, judged by UID {best.validator_uid}. A near miss
        scores {round.near_miss_cap} × ((m − {round.near_miss_threshold}) / {(1 - round.near_miss_threshold).toFixed(1)})²: nothing at m ={" "}
        {round.near_miss_threshold} or below, and at most {round.near_miss_cap}.
      </p>

      {round.model && <ModelTasks model={round.model} line={round.near_miss_threshold} />}

      <h3 className={styles.sub}>One verdict record, verbatim</h3>
      <p className={styles.note}>
        The round&rsquo;s best answer, as validator UID {best.validator_uid} wrote it. Checker{" "}
        <code>{round.checker_version}</code>.
      </p>
      <pre className={styles.record}>{record(round.sample_verdict)}</pre>

      <h3 className={styles.sub}>What this round does not show</h3>
      <ul className={styles.caveats}>
        {round.caveats.map((c) => (
          <li key={c}>{c}</li>
        ))}
      </ul>
    </div>
  );
}
