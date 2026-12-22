import { createHash } from "node:crypto";
import hash31 from "@/data/hash31.json";
import hash31Near from "@/data/hash31-near.json";
import seasonPinJson from "@/data/season-pin.json";
import testnet from "@/data/testnet.json";
import type { NearMiss, Pair, TestnetRound, TestnetState } from "./types";

// Every check here fails `next build`. The page shows only data that agrees
// with itself and with the Season pin: make-pair.sh and make_testnet.py refuse
// to write a file that does not, so a failure here means a hand edit or a
// stale file.

export type SeasonPin = { checker_version: string; toolchain_id: string };
export const seasonPin: SeasonPin = seasonPinJson;

function failer(file: string) {
  return (why: string): never => {
    throw new Error(`data/${file}: ${why}`);
  };
}

function checked(pair: Pair): Pair {
  const fail = failer(`${pair.id}.json`);

  const sha256 = createHash("sha256").update(Buffer.from(pair.target_hex, "hex")).digest("hex");
  if (sha256 !== pair.target_sha256) fail("target_sha256 is not the sha256 of target_hex");

  const listed = pair.instructions.map((i) => i.bytes.replaceAll(" ", "")).join("");
  if (listed !== pair.target_hex) fail("instruction bytes do not concatenate to target_hex");

  const sameBytes = pair.target_hex === pair.candidate_hex;
  const allMatch = pair.instructions.every((i) => i.match);
  if (pair.verdict.exact !== (sameBytes && allMatch)) fail("verdict.exact disagrees with the bytes");

  if (pair.verdict.checker_version !== seasonPin.checker_version) {
    fail(`verdict.checker_version is not the Season pin (${pair.verdict.checker_version})`);
  }
  if (pair.toolchain_id !== seasonPin.toolchain_id) fail("toolchain_id is not the Season pin's");

  return pair;
}

function checkedNear(near: NearMiss, pair: Pair): NearMiss {
  const fail = failer(`${near.id}.json`);

  if (near.pair_id !== pair.id) fail(`pair_id ${near.pair_id} is not the hero pair ${pair.id}`);
  if (near.verdict.exact) fail("a near miss must not be an exact match");
  if (near.verdict.checker_version !== seasonPin.checker_version) fail("verdict.checker_version is not the Season pin");
  if (near.candidate_hex === pair.target_hex) fail("candidate_hex equals the target bytes");

  const edits = near.ops.filter((o) => o.op !== "equal").length;
  if (edits !== near.d) fail(`d is ${near.d} but ops holds ${edits} edits`);
  const targetLen = near.ops.filter((o) => o.op !== "ins").length;
  const candidateLen = near.ops.filter((o) => o.op !== "del").length;
  if (targetLen !== pair.instructions.length) fail("ops do not cover the target's instructions");
  const m = 1 - near.d / Math.max(targetLen, candidateLen);
  if (Math.abs(m - near.verdict.m) > 1e-6) fail(`verdict.m ${near.verdict.m} is not 1 - d / max(len) = ${m}`);

  return near;
}

function checkedTestnet(state: TestnetState, pin: SeasonPin): TestnetState {
  const fail = failer("testnet.json");

  const featured = state.rounds.find((r) => r.round === state.featured_round);
  if (!featured) fail(`featured_round ${state.featured_round} is not in rounds`);

  for (const r of state.rounds) {
    const tag = `round ${r.round}`;
    const tasks = r.results.reduce((n, x) => n + x.tasks, 0);
    if (r.verdict_count !== tasks) fail(`${tag}: verdict_count ${r.verdict_count} != ${tasks} tasks in results`);
    const exact = r.results.reduce((n, x) => n + x.exact, 0);
    if (r.exact_count !== exact) fail(`${tag}: exact_count ${r.exact_count} != ${exact} in results`);
    const over = r.results.reduce((n, x) => n + x.over_pay_line, 0);
    if (r.over_pay_line_count !== over) fail(`${tag}: over_pay_line_count ${r.over_pay_line_count} != ${over} in results`);

    for (const x of r.results) {
      const who = `${tag} UID ${x.uid} from validator ${x.validator_uid}`;
      if ((x.exact > 0 || x.best_m > r.near_miss_threshold) !== (x.over_pay_line > 0)) {
        fail(`${who}: best_m ${x.best_m} and over_pay_line ${x.over_pay_line} disagree at the ${r.near_miss_threshold} line`);
      }
      if (x.exact > x.over_pay_line) fail(`${who}: more exact matches than answers over the pay line`);
      if (x.exact > 0 && x.best_m !== 1) fail(`${who}: has exact matches but best_m is ${x.best_m}`);
      if (x.over_pay_line > x.tasks) fail(`${who}: more answers over the pay line than tasks`);
    }

    if (r.utilisation === 0) {
      for (const c of r.commits) {
        const paid = c.weights.find(([uid, w]) => uid !== r.burn_uid && w > 0);
        if (paid) fail(`${tag}: utilisation is 0 but validator ${c.validator_uid} gives weight to UID ${paid[0]}`);
      }
    }

    for (const c of r.commits) {
      if (c.extrinsic_hash !== undefined && !/^0x[0-9a-f]{64}$/.test(c.extrinsic_hash)) {
        fail(`${tag} validator ${c.validator_uid}: extrinsic_hash is not a 32-byte hash`);
      }
      if (!c.shares) continue;
      const who = `${tag} validator ${c.validator_uid}`;
      const stored = c.weights.reduce((n, [, w]) => n + w, 0);
      for (const [uid, w] of c.weights) {
        if (Math.abs(w / stored - (c.shares[uid] ?? 0)) > 2e-5) fail(`${who}: revealed weight of UID ${uid} is not what it committed`);
      }
      const unpaid = c.shares[r.burn_uid] ?? 0;
      if (Math.abs(1 - unpaid - (c.utilisation ?? 0)) > 2e-6) fail(`${who}: unpaid share ${unpaid} is not 1 - utilisation`);
    }

    if ((r.kind === "llm") !== (r.model !== undefined)) fail(`${tag}: kind ${r.kind} and the model block disagree`);
    if (r.model) {
      const { uid, tasks: own } = r.model;
      const rows = r.results.filter((x) => x.uid === uid);
      if (own.length !== rows.reduce((n, x) => n + x.tasks, 0)) fail(`${tag}: the model block does not cover UID ${uid}'s tasks`);
      if (own.filter((t) => t.exact).length !== rows.reduce((n, x) => n + x.exact, 0)) fail(`${tag}: the model block's exact matches disagree with results`);
      if (Math.max(...own.map((t) => t.m)) !== Math.max(...rows.map((x) => x.best_m))) fail(`${tag}: the model block's best m disagrees with results`);
    }

    if (r.sample_verdict.round !== r.round) fail(`${tag}: sample_verdict is from round ${String(r.sample_verdict.round)}`);
    const bestM = Math.max(...r.results.map((x) => x.best_m));
    if (r.sample_verdict.m !== bestM) fail(`${tag}: sample_verdict.m is not the best m of the round (${bestM})`);
    if (r.checker_version !== pin.checker_version) fail(`${tag}: checker_version is not the Season pin`);
  }

  if (state.match) {
    const { verdict, round } = state.match;
    const own = state.rounds.find((r) => r.round === round)?.model?.tasks.find((t) => t.task_id === verdict.task_id);
    if (!verdict.exact || verdict.m !== 1 || !own?.exact) fail("match is not an exact answer of its round");
    if (verdict.checker_version !== pin.checker_version) fail("match: checker_version is not the Season pin");
  }

  return state;
}

export const heroPair: Pair = checked(hash31 as unknown as Pair);
export const nearMiss: NearMiss = checkedNear(hash31Near as unknown as NearMiss, heroPair);
export const testnetState: TestnetState = checkedTestnet(testnet as unknown as TestnetState, seasonPin);
export const featuredRound: TestnetRound = (() => {
  const round = testnetState.rounds.find((r) => r.round === testnetState.featured_round);
  if (!round) throw new Error(`data/testnet.json: featured_round ${testnetState.featured_round} is not in rounds`);
  return round;
})();
