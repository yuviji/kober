// Shapes of the JSON files in web/data/. scripts/make-pair.sh writes Pair files;
// the testnet file is filled in once the subnet is registered.

/** One instruction of the target function, aligned with the candidate's. */
export type Instruction = {
  /** Byte offset from the start of the function. */
  offset: number;
  /** Target bytes for this instruction, space-separated hex. */
  bytes: string;
  asm_target: string;
  /** Null when the candidate has no instruction at this position. */
  asm_candidate: string | null;
  /** True when the candidate's bytes at this position equal the target's. */
  match: boolean;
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
  /** "pre-checker" until the real checker produces the verdict. */
  checker_version: string;
};

export type Pair = {
  id: string;
  toolchain_id: string;
  /** Exact compiler flags, space-separated, as passed to the compiler. */
  flags: string;
  /** Optimization tier of the flags: -O0, -O1, -O2 or -Os. */
  flags_tier: string;
  symbol: string;
  target_c: string;
  recovered_c: string;
  /** Contiguous hex of the symbol's .text section. */
  target_hex: string;
  candidate_hex: string;
  /** sha256 of the target bytes. */
  target_sha256: string;
  instructions: Instruction[];
  verdict: Verdict;
};

/** A verified match by a miner on the live testnet subnet. */
export type TestnetMatch = {
  netuid: number;
  block: number;
  hotkey: string;
  pair_id: string;
  verdict: Verdict;
};

export type TestnetState = {
  /** Null until the subnet is registered and a miner has matched a lot. */
  match: TestnetMatch | null;
};
