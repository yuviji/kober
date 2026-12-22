// Shapes of the JSON files in web/data/. scripts/make-pair.sh writes every file
// except testnet.json, from a real compile and a real `kober verify` run. The
// build fails if a file is missing or fails its check (lib/data.ts).

/** A source position from the -g build's .debug_line program. */
export type SourceSpan = {
  /** 1-based line in the C file as shipped (no line shifts). */
  line: number;
  /** 1-based column where the token starts (DWARF column). */
  col: number;
  /** Length in characters of the token that starts at `col`. */
  len: number;
  /** True when this instruction has no row of its own and inherits the row in force. */
  inherited: boolean;
};

/** One instruction of the target function, aligned with the candidate's. */
export type Instruction = {
  /** Byte offset from the start of the function. */
  offset: number;
  /** Target bytes for this instruction, space-separated hex. */
  bytes: string;
  /** Candidate bytes at this position, space-separated hex; null if none. */
  candidate_bytes: string | null;
  asm_target: string;
  /** Null when the candidate has no instruction at this position. */
  asm_candidate: string | null;
  /** True when the candidate's bytes at this position equal the target's. */
  match: boolean;
  /** Source of this instruction in target.c; null if the -g check failed or no row covers it. */
  src_target: SourceSpan | null;
  /** Source of this instruction in recovered.c; null likewise. */
  src_recovered: SourceSpan | null;
};

/** The record a validator writes for one submission (proposal section 4.2). */
export type Verdict = {
  task_id: string;
  /** Miner hotkey (SS58). Null for a pair made offline, not by a miner. */
  hotkey: string | null;
  exact: boolean;
  /** Near-miss score in [0, 1]; 1 when exact. */
  m: number;
  reject_reason: string | null;
  /** From the real checker; must be the Season pin for a shipped page. */
  checker_version: string;
};

/** One line printed by a real `kober compile && kober verify` run, verbatim. */
export type TranscriptLine = {
  stream: "stdout" | "stderr";
  text: string;
};

export type VerifyRun = {
  /** The exact one-liner a judge copies (Linux). */
  command: string;
  /** The same line wrapped for a Mac: scripts/dev/linux.sh '<command>'. */
  mac_command: string;
  /** Every line the run printed, in order. */
  lines: TranscriptLine[];
  /** Substring of a line that varies by machine (the checker_version value). */
  varying: string;
  /** Exit status of the run (0 for MATCH). */
  exit_code: number;
};

export type Pair = {
  id: string;
  toolchain_id: string;
  /** Exact compiler flags, space-separated, as the checker passes them. */
  flags: string;
  /** Optimization tier of the flags: -O0, -O1, -O2 or -Os. */
  flags_tier: string;
  symbol: string;
  target_c: string;
  recovered_c: string;
  /** Contiguous hex of the symbol's .text section. */
  target_hex: string;
  candidate_hex: string;
  target_sha256: string;
  /** True only if the -g build's section bytes equal the -g0 bytes for both files. */
  mapping_verified: boolean;
  instructions: Instruction[];
  verdict: Verdict;
  verify: VerifyRun;
};

/** One edit operation over instruction tokens, the same counting the checker's m uses. */
export type EditOp = {
  op: "equal" | "sub" | "ins" | "del";
  /** Index into the target's instruction list; null for an insertion. */
  target_index: number | null;
  /** Candidate instruction at this position; null for a deletion. */
  candidate_offset: number | null;
  candidate_bytes: string | null;
  asm_candidate: string | null;
};

/** A hand-written candidate that does not match, judged by the real checker. */
export type NearMiss = {
  id: string;
  pair_id: string;
  near_c: string;
  /** 1-based line numbers of near.c that differ from recovered.c. */
  changed_lines: number[];
  candidate_hex: string;
  /** Edit distance over instruction tokens; asserted equal to (1 - m) * max(len). */
  d: number;
  ops: EditOp[];
  /** Task score s = 0.2 * ((m - 0.9) / 0.1)^2 for m > 0.9, else 0 (so 0 at m = 0.9 itself). */
  s: number;
  verdict: Verdict;
  /** The real `kober compile && kober verify` run for near.c (exit 1, NO MATCH). */
  verify: VerifyRun;
};

/** A verified match by a miner on the live testnet subnet. */
export type TestnetMatch = {
  netuid: number;
  round: number;
  /** Block in which the validator had the answer. */
  block: number;
  uid: number;
  hotkey: string;
  validator_uid: number;
  symbol: string;
  tier: string;
  instruction_count: number;
  /** Repo directory with target.o, context.h and recovered.c; digests equal to the verdict record's. */
  path: string;
  /** The line that re-checks it (Linux). */
  command: string;
  verdict: Verdict;
};

// ---------------------------------------------------------------------------
// Testnet (web/data/testnet.json). Written by web/scripts/make_testnet.py from
// the validators' own records (verdicts.jsonl, weights.jsonl) and read-only
// chain snapshots. Nothing is typed in by hand. lib/data.ts re-checks the
// invariants at build time and fails the build if they do not hold.

/** "8657784-0008": block number and extrinsic index on the testnet chain. */
export type ExtrinsicId = string;

export type NeuronRole = "owner" | "validator" | "miner";

export type TestnetNeuron = {
  uid: number;
  role: NeuronRole;
  /** Hotkey name in the test wallet (e.g. "miner-floor"); public label only. */
  name: string;
  /** SS58 hotkey. */
  hotkey: string;
  /** One plain line: what this neuron is (e.g. "public reference miner: retrieval + bounded permuter"). */
  about: string;
  /** Registration extrinsic, or null if registered outside the recorded run. */
  registered: ExtrinsicId | null;
};

/** One miner's results from one validator in one round, aggregated from verdict records. */
export type MinerRoundResult = {
  uid: number;
  validator_uid: number;
  tasks: number;
  exact: number;
  /** Exact answers plus those with m strictly above the pay line (near_miss_threshold), where near-miss credit begins. Never a mean of m. */
  over_pay_line: number;
  /** Highest m among this miner's verdicts from this validator. */
  best_m: number;
  /** Instruction count and tier of the task that produced best_m. */
  best_task: { task_id: string; tier: string; instruction_count: number };
  /** Sum of task scores s over these tasks. */
  s_sum: number;
  /** Batch score B the validator recorded for this miner. */
  batch_score: number;
  /** reject_reason -> count; empty when every answer compiled. */
  rejects: Record<string, number>;
};

/** One validator's timelocked weight commit and the chain's own reveal. */
export type WeightCommit = {
  validator_uid: number;
  commit: ExtrinsicId;
  /** Hash of the commit extrinsic, when the reveal evidence recorded it. */
  extrinsic_hash?: string;
  /** Block in which the chain revealed it (TimelockedWeightsRevealed). */
  reveal_block: number;
  /** Revealed weights as the chain stores them: [uid, u16 weight]. */
  weights: [number, number][];
  /** This validator's utilisation: the share of its weight that went to miners. */
  utilisation?: number;
  /** The normalised weights it committed: uid -> share. */
  shares?: Record<string, number>;
};

/** One task of the model-backed miner: the validator's verdict plus the miner's own log of how it got there. */
export type ModelTask = {
  task_id: string;
  validator_uid: number;
  tier: string;
  instruction_count: number;
  exact: boolean;
  m: number;
  s: number;
  /** "search": the local search improved the model's answer; "floor": the model gave none, the floor miner answered. */
  answered_by: "model" | "search" | "floor";
  /** The provider's safety checks stopped the reply; the task was not asked again. */
  declined: boolean;
  /** Model calls. */
  rounds: number;
  seconds: number | null;
};

export type ModelMiner = {
  uid: number;
  /** Model id, e.g. "claude-opus-5-6". */
  name: string;
  label: string;
  /** Metered API spend of the round in USD. */
  api_usd: number;
  /** Best first. */
  tasks: ModelTask[];
};

export type TestnetRound = {
  /** Validator round number (= epoch index in the validator's ledger). */
  round: number;
  /**
   * "scripted": floor, baseline and null strategies, no model.
   * "llm": a miner strategy backed by a language model.
   */
  kind: "scripted" | "llm";
  epoch_start_block: number;
  issued_block: number;
  answer_block: number;
  deadline_block: number;
  /** Validators' wall-clock scoring time, ISO 8601 with offset, or null if not recorded. */
  scored_at: string | null;
  /** True when the miners ran on the validators' host (loopback axons). */
  colocated: boolean;
  checker_version: string;
  /** Season config hash every validator committed on chain. */
  config_hash: string;
  config_commits: ExtrinsicId[];
  /** Pay rules from the committed config. */
  near_miss_threshold: number;
  near_miss_cap: number;
  verdict_count: number;
  exact_count: number;
  over_pay_line_count: number;
  results: MinerRoundResult[];
  /** Largest share of weight a validator gave to miners (0 when no miner was paid; `burn_uid` receives the rest). */
  utilisation: number;
  /** The UID that receives the unpaid share (the subnet owner's). No miner is paid for it. */
  burn_uid: number;
  commits: WeightCommit[];
  /** Epoch step block after which the chain revealed the commits. */
  epoch_step_block: number;
  /** Chain state after the reveal, indexed by UID. */
  incentive: number[];
  dividends: number[];
  /**
   * One real verdict record, verbatim from verdicts.jsonl (the best m of the
   * round). Field order as written by the validator.
   */
  sample_verdict: Record<string, unknown>;
  /** Present when `kind` is "llm". */
  model?: ModelMiner;
  /** Plain-English caveats that must travel with the round. */
  caveats: string[];
  /** Repo-relative or box-relative paths of the records this was derived from. */
  sources: string[];
};

export type TestnetState = {
  network: "test";
  netuid: number;
  subnet_name: string;
  tempo: number;
  commit_reveal: boolean;
  /** Snapshot block for `neurons`. */
  snapshot_block: number;
  neurons: TestnetNeuron[];
  /** Every recorded scored round, oldest first. Append; never rewrite. */
  rounds: TestnetRound[];
  /** `round` of the entry in `rounds` the page features. */
  featured_round: number;
  /** Null until a miner has matched a task on the live subnet. */
  match: TestnetMatch | null;
};
