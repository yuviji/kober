"""Regenerate web/data JSON for the judge page from a real checker run.

    uv run python web/scripts/make_pair.py pair hash31 hash31
    uv run python web/scripts/make_pair.py near hash31 hash31

`pair` compiles pairs/<id>/target.c and verifies pairs/<id>/recovered.c with
`kober compile` and `kober verify` (Season flags), records every line the run
printed, and writes data/<id>.json. It aborts and writes nothing unless the
checker says MATCH. `near` does the same for pairs/<id>/near.c, which must NOT
match, and writes data/<id>-near.json. Everything in the JSON comes from the
checker, a compiler or a DWARF line table; nothing is typed in.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import pty
import subprocess
import sys
import tempfile
from pathlib import Path

import capstone

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "subnet"))

import pairlib  # noqa: E402
from kober.checker import TOOLCHAIN_ID, compile_flags, compile_source, extract  # noqa: E402
from kober.checker.compare import instruction_tokens  # noqa: E402
from kober.checker.elf import FunctionImage  # noqa: E402
from kober.checker.compile import OBJECT_NAME  # noqa: E402
from kober.checker.flags import SOURCE_NAME  # noqa: E402
from kober.checker.sandbox import run_gcc  # noqa: E402
from kober_subnet.scoring import task_score  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
WEB = ROOT / "web"
TIER = "O2"


def die(msg: str) -> None:
    sys.exit(f"make_pair: {msg}")


def run_transcript(command: str, cwd: Path) -> tuple[list[dict], int]:
    """Run a shell line as a judge would and return every printed line, in order, with its stream.

    Order comes from a pty run (a terminal line-buffers stdout, so the JSON
    prints before the MATCH line, as a judge sees it). The stream of each
    line comes from a second run with separate pipes. The two must agree.
    """
    env = {**os.environ, "NO_COLOR": "1"}
    master, slave = pty.openpty()
    proc = subprocess.Popen(["bash", "-c", command], cwd=cwd, env=env, stdin=slave, stdout=slave, stderr=slave)
    os.close(slave)
    chunks = []
    while True:
        try:
            data = os.read(master, 65536)
        except OSError:
            break
        if not data:
            break
        chunks.append(data)
    os.close(master)
    code = proc.wait()
    ordered = b"".join(chunks).decode().replace("\r\n", "\n").rstrip("\n").split("\n")

    piped = subprocess.run(["bash", "-c", command], cwd=cwd, env=env, capture_output=True, text=True)
    if piped.returncode != code:
        die(f"exit status differs between runs ({code} vs {piped.returncode})")
    stream_of: dict[str, str] = {}
    for stream, text in (("stdout", piped.stdout), ("stderr", piped.stderr)):
        for line in text.rstrip("\n").split("\n"):
            if line:
                stream_of[line] = stream
    if sorted(stream_of) != sorted(set(ordered)):
        die(f"pty and pipe runs printed different lines: {ordered!r} vs {sorted(stream_of)!r}")
    return [{"stream": stream_of[line], "text": line} for line in ordered], code


def verdict_of(lines: list[dict]) -> dict:
    found = [json.loads(ln["text"]) for ln in lines if ln["stream"] == "stdout" and ln["text"].startswith("{")]
    if len(found) != 1:
        die("expected exactly one JSON verdict on stdout")
    return found[0]


def commands(pair_id: str, symbol: str, candidate: str, task_id: str) -> tuple[str, str]:
    rel = f"web/pairs/{pair_id}"
    cmd = (
        f"uv run kober compile {rel}/target.c --opt {TIER} -o target.o && "
        f"uv run kober verify target.o {rel}/{candidate}.c --symbol {symbol} --opt {TIER} --task-id {task_id}"
    )
    return cmd, f"scripts/dev/linux.sh '{cmd}'"


def run_verify(pair_id: str, symbol: str, candidate: str, task_id: str) -> tuple[dict, bytes]:
    """The judge's line, run at the repo root in a scratch copy of the layout. Returns (VerifyRun, target.o)."""
    command, mac = commands(pair_id, symbol, candidate, task_id)
    with tempfile.TemporaryDirectory() as tmp:
        scratch = Path(tmp)
        (scratch / "web").mkdir()
        (scratch / "web" / "pairs").symlink_to(WEB / "pairs")
        # `uv run` needs the project; run it from the repo root and keep target.o out of the tree.
        in_root = f"cd {scratch} && " + command.replace("uv run", f"uv run --project {ROOT}")
        lines, code = run_transcript(in_root, scratch)
        obj = (scratch / "target.o").read_bytes()
    return {
        "command": command,
        "mac_command": mac,
        "lines": lines,
        "varying": verdict_of(lines)["checker_version"],
        "exit_code": code,
    }, obj


def build(source: str, g: bool) -> bytes:
    """Compile with the checker's flags; g=True swaps -g0 for -g to get a line table."""
    if not g:
        result = compile_source(source, TIER)
        if result.obj is None:
            die(f"compile rejected: {result.reject_reason}")
        return result.obj
    flags = ["-g" if f == "-g0" else f for f in compile_flags(TIER)]
    run = run_gcc([*flags, "-o", OBJECT_NAME, SOURCE_NAME], {SOURCE_NAME: source}, [OBJECT_NAME])
    if run.returncode != 0 or OBJECT_NAME not in run.outputs:
        die(f"-g build failed: {run.stderr}")
    return run.outputs[OBJECT_NAME]


def asm_list(image: FunctionImage) -> list[str]:
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.skipdata = True
    by_addr = {i.address: i for i in md.disasm(image.code, 0)}
    return [pairlib.intel(by_addr[off].mnemonic, by_addr[off].op_str) for off, _ in image.instructions]


def hexbytes(image: FunctionImage, i: int) -> str:
    off, size = image.instructions[i]
    return image.code[off : off + size].hex(" ")


def sources(pair_id: str, name: str) -> str:
    path = WEB / "pairs" / pair_id / f"{name}.c"
    text = path.read_text()
    if "\t" in text:
        die(f"{path} contains a tab; DWARF columns would not match display columns")
    return text


def mapping(source: str, symbol: str, image: FunctionImage) -> list[dict | None] | None:
    """Source span per instruction from the -g build, or None if the -g bytes differ from the -g0 bytes."""
    obj_g = build(source, g=True)
    if extract(obj_g, symbol).code != image.code:
        return None
    try:
        rows = pairlib.line_rows(obj_g)
    except ValueError:
        return None
    spans: list[dict | None] = []
    for off, _ in image.instructions:
        hit = pairlib.span_for(rows, off)
        if hit is None:
            spans.append(None)
            continue
        row, inherited = hit
        length = pairlib.token_len_at(source, row.line, row.col)
        spans.append(None if length is None else {"line": row.line, "col": row.col, "len": length, "inherited": inherited})
    return spans


def write(path: Path, data: dict) -> None:
    tmp = path.with_suffix(".json.tmp")
    tmp.write_text(json.dumps(data, indent=2) + "\n")
    tmp.replace(path)
    print(f"wrote {path.relative_to(ROOT)}")


def make_pair(pair_id: str, symbol: str) -> None:
    target_c, recovered_c = sources(pair_id, "target"), sources(pair_id, "recovered")
    task_id = f"{pair_id}-demo"
    verify, _ = run_verify(pair_id, symbol, "recovered", task_id)
    verdict = verdict_of(verify["lines"])
    if verify["exit_code"] != 0 or not verdict["exact"] or verdict["m"] != 1.0:
        die(f"the checker did not say MATCH ({verdict}); nothing written")

    t_img = extract(build(target_c, g=False), symbol)
    c_img = extract(build(recovered_c, g=False), symbol)
    if t_img.code != c_img.code or t_img.relocs != c_img.relocs:
        die("target and recovered bytes differ although the checker matched; nothing written")
    t_map = mapping(target_c, symbol, t_img)
    c_map = mapping(recovered_c, symbol, c_img)
    verified = t_map is not None and c_map is not None
    if not verified:
        print("make_pair: -g bytes differ from -g0 bytes; mapping_verified=false, spans null", file=sys.stderr)

    t_asm, c_asm = asm_list(t_img), asm_list(c_img)
    instructions = [
        {
            "offset": off,
            "bytes": hexbytes(t_img, i),
            "candidate_bytes": hexbytes(c_img, i),
            "asm_target": t_asm[i],
            "asm_candidate": c_asm[i],
            "match": hexbytes(t_img, i) == hexbytes(c_img, i),
            "src_target": t_map[i] if t_map else None,
            "src_recovered": c_map[i] if c_map else None,
        }
        for i, (off, _) in enumerate(t_img.instructions)
    ]
    if len(c_img.instructions) != len(t_img.instructions) or not all(i["match"] for i in instructions):
        die("instruction lists disagree; nothing written")

    write(
        WEB / "data" / f"{pair_id}.json",
        {
            "id": pair_id,
            "toolchain_id": TOOLCHAIN_ID,
            "flags": " ".join(compile_flags(TIER)),
            "flags_tier": f"-{TIER}",
            "symbol": symbol,
            "target_c": target_c,
            "recovered_c": recovered_c,
            "target_hex": t_img.code.hex(),
            "candidate_hex": c_img.code.hex(),
            "target_sha256": hashlib.sha256(t_img.code).hexdigest(),
            "mapping_verified": verified,
            "instructions": instructions,
            "verdict": {**verdict, "hotkey": None},
            "verify": verify,
        },
    )


def make_near(pair_id: str, symbol: str) -> None:
    target_c, recovered_c, near_c = (sources(pair_id, n) for n in ("target", "recovered", "near"))
    task_id = f"{pair_id}-near"
    verify, _ = run_verify(pair_id, symbol, "near", task_id)
    verdict = verdict_of(verify["lines"])
    if verdict["exact"] or verdict["reject_reason"] or verify["exit_code"] != 1:
        die(f"near.c must compile and not match; got {verdict} (exit {verify['exit_code']})")

    t_img = extract(build(target_c, g=False), symbol)
    n_img = extract(build(near_c, g=False), symbol)
    longest = max(len(t_img.instructions), len(n_img.instructions))
    gap = abs(len(t_img.instructions) - len(n_img.instructions))
    if 10 * gap > longest:
        die("instruction counts differ by more than 10%: the checker reports a bound, not the edit distance")
    t_tok, n_tok = instruction_tokens(t_img), instruction_tokens(n_img)
    ops = pairlib.edit_ops(t_tok, n_tok)
    d = sum(1 for op, _, _ in ops if op != "equal")
    if d != round((1 - verdict["m"]) * longest):
        die(f"d={d} but (1 - m) * max(len) = {(1 - verdict['m']) * longest}")

    n_asm = asm_list(n_img)
    write(
        WEB / "data" / f"{pair_id}-near.json",
        {
            "id": f"{pair_id}-near",
            "pair_id": pair_id,
            "near_c": near_c,
            "changed_lines": pairlib.changed_lines(recovered_c, near_c),
            "candidate_hex": n_img.code.hex(),
            "d": d,
            "ops": [
                {
                    "op": op,
                    "target_index": ti,
                    "candidate_offset": None if ci is None else n_img.instructions[ci][0],
                    "candidate_bytes": None if ci is None else hexbytes(n_img, ci),
                    "asm_candidate": None if ci is None else n_asm[ci],
                }
                for op, ti, ci in ops
            ],
            "s": task_score(False, verdict["m"]),
            "verdict": {**verdict, "hotkey": None},
            "verify": verify,
        },
    )


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("what", choices=["pair", "near"])
    ap.add_argument("pair_id")
    ap.add_argument("symbol")
    a = ap.parse_args()
    {"pair": make_pair, "near": make_near}[a.what](a.pair_id, a.symbol)


if __name__ == "__main__":
    main()
