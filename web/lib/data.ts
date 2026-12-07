import { createHash } from "node:crypto";
import hash31 from "@/data/hash31.json";
import testnet from "@/data/testnet.json";
import type { Pair, TestnetState } from "./types";

// Fail the build rather than render a pair whose bytes, hash, disassembly and
// verdict do not agree. make-pair.sh already refuses to write such a file;
// this catches hand edits.
function checked(pair: Pair): Pair {
  const fail = (why: string): never => {
    throw new Error(`data/${pair.id}.json: ${why}`);
  };

  const sha256 = createHash("sha256").update(Buffer.from(pair.target_hex, "hex")).digest("hex");
  if (sha256 !== pair.target_sha256) fail("target_sha256 is not the sha256 of target_hex");

  const listed = pair.instructions.map((i) => i.bytes.replaceAll(" ", "")).join("");
  if (listed !== pair.target_hex) fail("instruction bytes do not concatenate to target_hex");

  const sameBytes = pair.target_hex === pair.candidate_hex;
  const allMatch = pair.instructions.every((i) => i.match);
  if (pair.verdict.exact !== (sameBytes && allMatch)) fail("verdict.exact disagrees with the bytes");

  return pair;
}

export const heroPair: Pair = checked(hash31);
export const testnetState: TestnetState = testnet;
