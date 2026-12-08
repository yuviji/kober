"""`kober` command line: verify, compile, disasm, toolchain."""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

import capstone


def _read_source(path: str) -> str:
    """Read C source; bytes that are not UTF-8 survive as surrogates, which the checker rejects as not_utf8."""
    return Path(path).read_bytes().decode("utf-8", errors="surrogateescape")


def _read_header(path: str | None) -> str | None:
    return _read_source(path) if path else None


def _verify(args: argparse.Namespace) -> int:
    from kober.checker import ExtractError, check

    try:
        verdict = check(
            Path(args.target).read_bytes(),
            args.symbol,
            _read_source(args.candidate),
            args.opt,
            context_header=_read_header(args.header),
            task_id=args.task_id,
            hotkey=args.hotkey,
        )
    except ExtractError as exc:
        print(f"kober: target object is not usable: {exc}", file=sys.stderr)
        return 2
    print(verdict.to_json())
    if not verdict.judged:
        print(
            f"NOT JUDGED  {args.symbol}  {verdict.reject_reason} (a problem on this machine; run it again)",
            file=sys.stderr,
        )
        return 3
    if verdict.exact:
        line = f"MATCH     {args.symbol}  -{args.opt.lstrip('-')}  identical bytes, relocations and rodata"
    elif verdict.reject_reason:
        line = f"REJECTED  {args.symbol}  {verdict.reject_reason}"
    else:
        line = f"NO MATCH  {args.symbol}  m={verdict.m:.6f}"
    print(line, file=sys.stderr)
    return 0 if verdict.exact else 1


def _compile(args: argparse.Namespace) -> int:
    from kober.checker import compile_source

    result = compile_source(_read_source(args.source), args.opt, _read_header(args.header))
    if result.stderr:
        print(result.stderr, file=sys.stderr, end="")
    if result.obj is None:
        print(f"kober: rejected: {result.reject_reason}", file=sys.stderr)
        return 1
    Path(args.output).write_bytes(result.obj)
    print(f"wrote {args.output} ({len(result.obj)} bytes)", file=sys.stderr)
    return 0


def _disasm(args: argparse.Namespace) -> int:
    from kober.checker import ExtractError, extract

    try:
        image = extract(Path(args.object).read_bytes(), args.symbol)
    except ExtractError as exc:
        print(f"kober: {exc}", file=sys.stderr)
        return 1
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.skipdata = True
    for insn in md.disasm(image.code, 0):
        relocs = [r.token() for r in image.relocs if insn.address <= r.offset < insn.address + insn.size]
        note = f"    ; {', '.join(relocs)}" if relocs else ""
        print(f"{insn.address:6x}:  {insn.bytes.hex():<24} {insn.mnemonic} {insn.op_str}{note}")
    for digest, blob in sorted(image.data.items()):
        print(f"; ro:{digest} = {blob[:64].hex()}{'...' if len(blob) > 64 else ''}")
    return 0


def _toolchain(args: argparse.Namespace) -> int:
    from kober.checker import checker_version
    from kober.checker import toolchain as tc

    if args.action == "fetch":
        tc.fetch()
    root = tc.root_dir()
    print(f"toolchain_id   {tc.TOOLCHAIN_ID}")
    print(f"root           {root}")
    print(f"headers        {tc.headers_dir()}")
    print(f"manifest       {tc.manifest_hash()}")
    print(f"checker        {checker_version()}")
    return 0


def _checker_version(args: argparse.Namespace) -> int:
    from kober.checker import TOOLCHAIN_ID, checker_version
    from kober.checker.toolchain import SEASON_TOOLCHAIN_ID

    print(checker_version())
    if TOOLCHAIN_ID != SEASON_TOOLCHAIN_ID:
        print(
            f"kober: warning: this is not a Season host (toolchain {TOOLCHAIN_ID}, Season {SEASON_TOOLCHAIN_ID}); "
            "do not use this string as the pin",
            file=sys.stderr,
        )
    return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="kober", description="Kober matching-decompilation checker")
    sub = parser.add_subparsers(dest="command", required=True)

    v = sub.add_parser("verify", help="compile a candidate and compare it with a target function")
    v.add_argument("target", help="target ELF relocatable object (.o)")
    v.add_argument("candidate", help="candidate C source")
    v.add_argument("--symbol", required=True)
    v.add_argument("--opt", required=True, help="flags tier: O0, O1, O2 or Os")
    v.add_argument("--header", help='context header the candidate may #include "context.h"')
    v.add_argument("--task-id", default="")
    v.add_argument("--hotkey", default="")
    v.set_defaults(func=_verify)

    c = sub.add_parser("compile", help="allow-list and compile a source with the pinned toolchain")
    c.add_argument("source")
    c.add_argument("--opt", required=True)
    c.add_argument("--header")
    c.add_argument("-o", "--output", required=True)
    c.set_defaults(func=_compile)

    d = sub.add_parser("disasm", help="show a function as the checker sees it")
    d.add_argument("object")
    d.add_argument("--symbol", required=True)
    d.set_defaults(func=_disasm)

    t = sub.add_parser("toolchain", help="fetch or describe the pinned toolchain")
    t.add_argument("action", choices=["fetch", "info"])
    t.set_defaults(func=_toolchain)

    cv = sub.add_parser("checker-version", help="print this host's checker version string (the Season pin)")
    cv.set_defaults(func=_checker_version)

    args = parser.parse_args(argv)
    from kober.checker import HostFault, ToolchainError

    try:
        return args.func(args)
    except ToolchainError as exc:
        print(f"kober: toolchain problem: {exc}", file=sys.stderr)
        return 2
    except HostFault as exc:
        print(f"kober: this machine stopped the compile: {exc}", file=sys.stderr)
        return 3


if __name__ == "__main__":
    sys.exit(main())
