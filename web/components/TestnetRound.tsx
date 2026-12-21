import type { MinerRoundResult, TestnetNeuron, TestnetRound, TestnetState } from "@/lib/types";
import styles from "./TestnetRound.module.css";

const n = (x: number) => x.toLocaleString("en-US");
const short = (ss58: string) => `${ss58.slice(0, 6)}…${ss58.slice(-5)}`;
const m3 = (m: number) => m.toFixed(3);

const MINER_LABEL: Record<string, string> = {
  "miner-floor": "floor",
  "miner-base": "baseline",
  "miner-null": "null",
};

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
      <span className={styles.mValue}>{m3(m)}</span>
    </span>
  );
}

export function TestnetReadout({ state, round }: { state: TestnetState; round: TestnetRound }) {
  const byUid = new Map<number, TestnetNeuron>(state.neurons.map((x) => [x.uid, x]));
  const miners = [...new Set(round.results.map((r) => r.uid))].sort((a, b) => a - b);
  const best = round.results.reduce((a, b) => (b.best_m > a.best_m ? b : a));
  const bestMiner = byUid.get(best.uid);
  const minerWeight = Math.round(round.utilisation * 100);
  const burnShare = 100 - minerWeight;
  const reveals = round.commits.map((c) => c.reveal_block).sort((a, b) => a - b);
  const revealLabel =
    reveals.length > 1 && reveals[0] !== reveals[reveals.length - 1]
      ? `${n(reveals[0])} / ${String(reveals[reveals.length - 1]).slice(-3)}`
      : n(reveals[0]);
  const commitBlock = Number(round.commits[0]?.commit.split("-")[0]);
  const paidNobody = round.exact_count === 0 && round.over_pay_line_count === 0;

  const steps = [
    { block: round.issued_block, label: "tasks issued", shown: n(round.issued_block) },
    { block: round.answer_block, label: "answers in", shown: n(round.answer_block) },
    { block: commitBlock, label: "weights committed, timelocked", shown: n(commitBlock) },
    { block: round.epoch_step_block, label: "epoch step", shown: n(round.epoch_step_block) },
    { block: reveals[0], label: "revealed by the chain", shown: revealLabel },
  ];

  return (
    <div className={styles.readout}>
      <p className={styles.result}>
        Round {round.round} judged {n(round.verdict_count)} answers from {miners.length} miners.{" "}
        {round.exact_count === 0 ? "None matched exactly" : `${round.exact_count} matched exactly`}
        {round.over_pay_line_count === 0
          ? `, none reached the ${round.near_miss_threshold.toFixed(2)} pay line`
          : `, ${round.over_pay_line_count} reached the pay line`}
        {paidNobody
          ? `, so all weight went to UID ${round.burn_uid}, the burn UID. Nobody was paid, which is what the rules say should happen.`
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
      <div className={styles.tableWrap}>
        <table className={styles.table}>
          <caption className="sr-only">
            {`Round ${round.round} results per miner and validator. The pay line is m ${round.near_miss_threshold.toFixed(2)}.`}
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
                ≥ {round.near_miss_threshold.toFixed(2)}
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
                          UID {uid} · {who ? (MINER_LABEL[who.name] ?? who.name) : "miner"}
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
        {bestMiner ? `The ${MINER_LABEL[bestMiner.name] ?? bestMiner.name} miner` : `UID ${best.uid}`}
        &rsquo;s best answer: m = {m3(best.best_m)} on an {best.best_task.tier} task of{" "}
        {n(best.best_task.instruction_count)} instructions, judged by UID {best.validator_uid}. Below{" "}
        {round.near_miss_threshold.toFixed(2)}, a near miss scores nothing.
      </p>

      <h3 className={styles.sub}>Where the weight went</h3>
      <p className={styles.weightLine}>
        {burnShare}% to UID {round.burn_uid}, the burn UID · utilisation {round.utilisation} ·{" "}
        {paidNobody ? "no miner paid" : "miners paid"}
      </p>
      <div className={styles.tableWrap}>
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
                <td>UID {c.validator_uid}</td>
                <td>{c.commit}</td>
                <td>block {n(c.reveal_block)}</td>
                <td>
                  {c.weights.map(([uid, w]) => `(${uid}, ${w})`).join(", ")}
                </td>
              </tr>
            ))}
          </tbody>
        </table>
      </div>
      <p className={styles.note}>
        No validator sent a reveal: the chain opened both commits itself after the epoch step at block{" "}
        {n(round.epoch_step_block)}. Incentive after the step: [{round.incentive.join(", ")}].
      </p>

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
