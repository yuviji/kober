import hash31 from "@/data/hash31.json";
import testnet from "@/data/testnet.json";
import type { Pair, TestnetState } from "./types";

// Fail the build rather than render a pair whose bytes do not agree with its
// verdict. make-pair.sh already refuses to write such a file; this catches
// hand edits.
function checked(pair: Pair): Pair {
  const sameBytes = pair.target_hex === pair.candidate_hex;
  const allMatch = pair.instructions.every((i) => i.match);
  if (pair.verdict.exact !== (sameBytes && allMatch)) {
    throw new Error(`data/${pair.id}.json: verdict.exact disagrees with the bytes`);
  }
  return pair;
}

export const heroPair: Pair = checked(hash31);
export const testnetState: TestnetState = testnet;
