// Builds a Pair (see lib/types.ts) from the work directory make-pair.sh fills:
// target.bin, recovered.bin, target.dis, recovered.dis. Called only after the
// two .bin files compared equal. Output is deterministic (no timestamps), so
// regenerating an unchanged pair leaves the JSON byte-identical.
import { createHash } from "node:crypto";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { parseArgs } from "node:util";

const { values: args } = parseArgs({
  options: {
    id: { type: "string" },
    symbol: { type: "string" },
    toolchain: { type: "string" },
    flags: { type: "string" },
    src: { type: "string" },
    work: { type: "string" },
  },
  strict: true,
});
for (const [key, value] of Object.entries(args)) {
  if (!value) throw new Error(`missing --${key}`);
}

const read = (dir, name) => readFileSync(join(dir, name));

// objdump -d -w line: "  1b:\t0f b6 47 ff          \tmovzx  eax,BYTE PTR [rdi-0x1]"
const LINE = /^\s*([0-9a-f]+):\t([0-9a-f]{2}(?: [0-9a-f]{2})*)\s*\t(.+)$/;

function disassembly(text) {
  const out = [];
  for (const line of text.split("\n")) {
    const hit = LINE.exec(line);
    if (!hit) continue;
    out.push({
      offset: parseInt(hit[1], 16),
      bytes: hit[2],
      asm: hit[3].trim().replace(/\s+/g, " "),
    });
  }
  if (out.length === 0) throw new Error("no instructions parsed from objdump output");
  return out;
}

const targetBin = read(args.work, "target.bin");
const candidateBin = read(args.work, "recovered.bin");
const target = disassembly(read(args.work, "target.dis").toString());
const candidate = disassembly(read(args.work, "recovered.dis").toString());

const instructions = target.map((t, i) => {
  const c = candidate[i];
  return {
    offset: t.offset,
    bytes: t.bytes,
    asm_target: t.asm,
    asm_candidate: c ? c.asm : null,
    match: Boolean(c) && c.offset === t.offset && c.bytes === t.bytes,
  };
});

const exact = targetBin.equals(candidateBin) && instructions.every((i) => i.match);
if (!exact) throw new Error("bytes differ; make-pair.sh should have stopped before this");

const flags = args.flags;
const tier = flags.split(" ").find((f) => /^-O[0-3s]$/.test(f));
if (!tier) throw new Error(`no -O tier in flags: ${flags}`);

const pair = {
  id: args.id,
  toolchain_id: args.toolchain,
  flags,
  flags_tier: tier,
  symbol: args.symbol,
  target_c: read(args.src, "target.c").toString(),
  recovered_c: read(args.src, "recovered.c").toString(),
  target_hex: targetBin.toString("hex"),
  candidate_hex: candidateBin.toString("hex"),
  target_sha256: createHash("sha256").update(targetBin).digest("hex"),
  instructions,
  verdict: {
    task_id: `local/${args.id}`,
    hotkey: null,
    exact,
    m: 1,
    reject_reason: null,
    checker_version: "pre-checker",
  },
};

process.stdout.write(JSON.stringify(pair, null, 2) + "\n");
