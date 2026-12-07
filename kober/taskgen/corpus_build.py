"""Build the public Kober C corpus from pinned, permissively licensed upstream sources.

    uv run python -I kober/taskgen/corpus_build.py fetch --dir /tmp/kober-src
    uv run python -I kober/taskgen/corpus_build.py build --dir /tmp/kober-src --out corpus

`fetch` downloads each pinned archive into its own empty directory, checks its
sha256 and unpacks it with tarfile's `data` filter. `build` never runs anything
from the upstream trees: it only reads files, runs the pinned compiler's
preprocessor (`gcc-13 -E`) over them, and parses the result. See docs/taskgen.md.
"""

from __future__ import annotations

import argparse
import copy
import functools
import hashlib
import json
import re
import shutil
import subprocess
import sys
import tarfile
import urllib.request
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
from dataclasses import dataclass
from pathlib import Path

# -I drops the script directory from sys.path; add the repo root explicitly.
sys.path.insert(0, str(Path(__file__).resolve().parents[2]))

from pycparser import c_ast  # noqa: E402

from kober.taskgen import cfront  # noqa: E402
from kober.taskgen.toolchain import TIERS, Toolchain  # noqa: E402

GCC = "/usr/bin/gcc-13"
MAX_UNIT_BYTES = 64 * 1024
MIN_INSNS_O2 = 12

# Preprocessor definitions that turn GCC-only syntax into ISO C pycparser accepts.
COMPAT_DEFINES = [
    "-D__attribute__(x)=",
    "-D__extension__=",
    "-D__inline=inline",
    "-D__inline__=inline",
    "-D__restrict=restrict",
    "-D__restrict__=restrict",
    "-D__volatile__=volatile",
    "-D__volatile=volatile",
    "-D__const=const",
    "-D__signed__=signed",
    "-D__alignof__=_Alignof",
]
ASM_SENTINEL = "__kober_asm_removed"


@dataclass(frozen=True)
class Source:
    lib: str
    version: str
    url: str
    sha256: str
    commit: str | None
    root: str  # top directory inside the archive
    spdx: str
    license_file: str
    globs: tuple[str, ...]
    include_dirs: tuple[str, ...]  # relative to root; "@musl/..." means the musl tree
    defines: tuple[str, ...] = ()


MUSL_INCLUDES = ("@musl/arch/x86_64", "@musl/arch/generic", "@gen/musl", "@musl/include")

SOURCES = (
    Source(
        lib="musl",
        version="1.2.5",
        url="https://github.com/kraj/musl/archive/refs/tags/v1.2.5.tar.gz",
        sha256="83ff394502d1c334b040ea9bc66ec48bba453585e25b05f4bde3741d8245d883",
        commit="0784374d561435f7c787a555aeab8ede699ed298",
        root="musl-1.2.5",
        spdx="MIT",
        license_file="COPYRIGHT",
        globs=tuple(
            f"src/{d}/*.c"
            for d in (
                "string", "math", "ctype", "multibyte", "stdlib", "crypt", "prng",
                "search", "time", "network", "regex", "misc", "locale", "complex",
            )
        ),
        include_dirs=("arch/x86_64", "arch/generic", "@gen/musl", "src/include", "src/internal", "include"),
        defines=("-D_XOPEN_SOURCE=700",),
    ),
    Source(
        lib="bearssl",
        version="0.6",
        url="https://bearssl.org/bearssl-0.6.tar.gz",
        sha256="6705bba1714961b41a728dfc5debbe348d2966c117649392f8c8139efc83ff14",
        commit=None,
        root="bearssl-0.6",
        spdx="MIT",
        license_file="LICENSE.txt",
        globs=("src/*/*.c", "src/*.c"),
        include_dirs=("inc", "src", *MUSL_INCLUDES),
        defines=(
            "-DBR_INT128=0", "-DBR_UMUL128=0", "-DBR_AES_X86NI=0", "-DBR_SSE2=0",
            "-DBR_RDRAND=0", "-DBR_POWER8=0", "-DBR_LE_UNALIGNED=0", "-DBR_BE_UNALIGNED=0",
        ),
    ),
    Source(
        lib="monocypher",
        version="4.0.2",
        url="https://github.com/LoupVaillant/Monocypher/archive/refs/tags/4.0.2.tar.gz",
        sha256="bc1ca30b1b2654e4e7daf2492c0d204200e55137f23fda6b7142fd7d523bd6b4",
        commit="0d85f98c9d9b0227e42cf795cb527dff372b40a4",
        root="Monocypher-4.0.2",
        spdx="BSD-2-Clause OR CC0-1.0",
        license_file="LICENCE.md",
        globs=("src/monocypher.c", "src/optional/monocypher-ed25519.c"),
        include_dirs=("src", "src/optional", *MUSL_INCLUDES),
    ),
    Source(
        lib="zlib",
        version="1.3.1",
        url="https://github.com/madler/zlib/archive/refs/tags/v1.3.1.tar.gz",
        sha256="17e88863f3600672ab49182f217281b6fc4d3c762bde361935e436a95214d05c",
        commit="51b7f2abdade71cd9bb0e7a373ef2610ec6f9daf",
        root="zlib-1.3.1",
        spdx="Zlib",
        license_file="LICENSE",
        globs=tuple(
            f"{f}.c"
            for f in ("adler32", "crc32", "deflate", "inflate", "inftrees", "inffast", "trees", "zutil",
                      "compress", "uncompr", "infback")
        ),
        include_dirs=(".", *MUSL_INCLUDES),
    ),
)


def extract_dir(base: Path, src: Source) -> Path:
    return base / f"x-{src.lib}" / src.root


def fetch(base: Path) -> None:
    for src in SOURCES:
        dest = base / f"x-{src.lib}"
        if (dest / src.root).is_dir():
            print(f"{src.lib}: present")
            continue
        dest.mkdir(parents=True, exist_ok=False)
        archive = base / f"{src.lib}-{src.version}.tar.gz"
        if not archive.exists():
            req = urllib.request.Request(src.url, headers={"User-Agent": "corpus-fetch"})
            with urllib.request.urlopen(req, timeout=120) as resp:
                archive.write_bytes(resp.read())
        digest = hashlib.sha256(archive.read_bytes()).hexdigest()
        if digest != src.sha256:
            raise SystemExit(f"{src.lib}: sha256 mismatch {digest} != {src.sha256}")
        with tarfile.open(archive) as tar:
            tar.extractall(dest, filter="data")
        print(f"{src.lib}: fetched {digest}")


def gen_musl_alltypes(base: Path) -> None:
    """Python port of musl's tools/mkalltypes.sed: bits/alltypes.h from its two .h.in inputs."""
    musl = extract_dir(base, SOURCES[0])
    out = base / "_gen" / "musl" / "bits"
    out.mkdir(parents=True, exist_ok=True)
    lines: list[str] = []
    for name in ("arch/x86_64/bits/alltypes.h.in", "include/alltypes.h.in"):
        for line in (musl / name).read_text().splitlines():
            if m := re.match(r"^TYPEDEF (.*) ([^ ]*);$", line):
                ty, nm = m.groups()
                lines += [f"#if defined(__NEED_{nm}) && !defined(__DEFINED_{nm})", f"typedef {ty} {nm};",
                          f"#define __DEFINED_{nm}", "#endif", ""]
            elif m := re.match(r"^(STRUCT|UNION) * ([^ ]*) (.*);$", line):
                kind, nm, body = m.groups()
                kw = kind.lower()
                lines += [f"#if defined(__NEED_{kw}_{nm}) && !defined(__DEFINED_{kw}_{nm})", f"{kw} {nm} {body};",
                          f"#define __DEFINED_{kw}_{nm}", "#endif", ""]
            else:
                lines.append(line)
    (out / "alltypes.h").write_text("\n".join(lines) + "\n")


def include_flags(base: Path, src: Source) -> list[str]:
    root = extract_dir(base, src)
    musl = extract_dir(base, SOURCES[0])
    flags = []
    for d in src.include_dirs:
        if d.startswith("@gen/"):
            path = base / "_gen" / d[len("@gen/"):]
        elif d.startswith("@musl/"):
            path = musl / d[len("@musl/"):]
        else:
            path = root / d
        flags.append(f"-I{path}")
    return flags


_ASM_LABEL = re.compile(r"\b(?:__asm__|__asm|asm)\s*\(\s*(?:\"[^\"]*\"\s*)+\)")
_ASM_KEYWORD = re.compile(r"\b(?:__asm__|__asm|asm)\b")
_WEAK_ALIAS = re.compile(r"extern\s+(?:__typeof__|__typeof|typeof)\s*\(\s*\w+\s*\)\s*\w+\s*;")


def scrub(text: str) -> str:
    """Remove GCC asm (statements become a sentinel call) and weak_alias typeof declarations."""
    text = _WEAK_ALIAS.sub("", text)
    text = _ASM_LABEL.sub("", text)
    out: list[str] = []
    pos = 0
    for m in _ASM_KEYWORD.finditer(text):
        if m.start() < pos:
            continue
        i = m.end()
        while True:  # skip qualifiers such as volatile / goto
            q = re.match(r"\s*(volatile|__volatile__|__volatile|goto|inline)\b", text[i:])
            if not q:
                break
            i += q.end()
        j = text.find("(", i)
        if j < 0 or text[i:j].strip():
            continue
        depth, k = 0, j
        while k < len(text):
            ch = text[k]
            if ch == '"':
                k = text.find('"', k + 1)
                while text[k - 1] == "\\":
                    k = text.find('"', k + 1)
            elif ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
                if depth == 0:
                    break
            k += 1
        out.append(text[pos : m.start()])
        out.append(f"{ASM_SENTINEL}()")
        pos = k + 1
    out.append(text[pos:])
    return "".join(out)


def preprocess(base: Path, src: Source, path: Path) -> str | None:
    cmd = [GCC, "-E", "-std=c11", "-nostdinc", *COMPAT_DEFINES, *src.defines, *include_flags(base, src), str(path)]
    proc = subprocess.run(cmd, capture_output=True, text=True, timeout=60)
    if proc.returncode != 0:
        return None
    return scrub(proc.stdout)


@dataclass
class Candidate:
    lib: str
    file: str  # path relative to the source root
    function: str
    text: str
    origin_files: list[str]


def closure_units(ast: c_ast.FileAST, main_file: str) -> list[tuple[str, str, list[str]]]:
    """(function name, unit text, origin files) for each eligible function defined in main_file."""
    items = ast.ext
    for it in items:
        cfront.canonicalize_types(it)
    by_name: dict[str, list[int]] = {}
    refs: list[set[str]] = []
    for idx, it in enumerate(items):
        for name in cfront.defines(it):
            by_name.setdefault(name, []).append(idx)
        refs.append(cfront.references(it) - cfront.defines(it) if not isinstance(it, c_ast.FuncDef)
                    else cfront.references(it))
    fwd: dict[str, list[int]] = {}
    for idx, it in enumerate(items):
        if key := cfront.is_tag_forward(it):
            fwd.setdefault(key, []).append(idx)

    results = []
    for idx, it in enumerate(items):
        if not isinstance(it, c_ast.FuncDef) or it.coord is None or it.coord.file != main_file:
            continue
        name = it.decl.name
        ftype = it.decl.type
        if name == "main" or it.param_decls or not isinstance(ftype, c_ast.FuncDecl):
            continue
        if ftype.args and any(isinstance(p, c_ast.EllipsisParam) for p in ftype.args.params):
            continue
        chosen: set[int] = {idx}
        protos: dict[int, c_ast.Node] = {}
        work = list(refs[idx])
        seen: set[str] = set()
        ok = True
        while work:
            key = work.pop()
            if key in seen or key == name:
                continue
            seen.add(key)
            if key == ASM_SENTINEL:
                ok = False
                break
            for j in by_name.get(key, []) + fwd.get(key, []):
                cand = items[j]
                if isinstance(cand, c_ast.FuncDef) and "static" not in cfront.storage(cand):
                    protos.setdefault(j, cfront.prototype_of(cand))
                    work.extend(cfront.references(cand.decl))
                    continue
                if j not in chosen:
                    chosen.add(j)
                    work.extend(refs[j])
        if not ok:
            continue
        # A non-static definition only contributes a prototype when an explicit one is absent.
        has_decl = {items[j].name for j in chosen if isinstance(items[j], c_ast.Decl)}
        out_items: list[tuple[int, c_ast.Node]] = []
        for j in sorted(chosen | set(protos)):
            if j in protos and j not in chosen:
                if items[j].decl.name not in has_decl:
                    out_items.append((j, protos[j]))
                continue
            node = items[j]
            if j == idx:
                node = copy.deepcopy(node)
                cfront.make_external(node)
            out_items.append((j, node))
        text = drop_ignored_pragmas(cfront.generate(n for _, n in out_items))
        origins = sorted({n.coord.file for _, n in out_items if n.coord is not None})
        results.append((name, text, origins))
    return results


# GCC does not implement this pragma (it compiles the same code with or without it), and the
# checker's allow-list rejects every #pragma, so it is dropped from units.
# tests/taskgen/test_corpus.py proves the objects are identical at every tier.
IGNORED_PRAGMA = "#pragma STDC FENV_ACCESS ON"


def drop_ignored_pragmas(text: str) -> str:
    return "".join(line for line in text.splitlines(keepends=True) if line.strip() != IGNORED_PRAGMA)


def scan_file(args: tuple[str, int, str]) -> tuple[list[Candidate], str | None]:
    base_s, src_idx, rel = args
    base = Path(base_s)
    src = SOURCES[src_idx]
    root = extract_dir(base, src)
    path = root / rel
    text = preprocess(base, src, path)
    if text is None:
        return [], f"{src.lib}:{rel}: preprocess failed"
    try:
        ast = cfront.parse(text)
    except cfront.ParseError as exc:
        return [], f"{src.lib}:{rel}: parse failed: {str(exc)[:120]}"
    cands = []
    for fn, unit, origins in closure_units(ast, str(path)):
        rel_origins = []
        for o in origins:
            p = Path(o)
            for r, label in ((root, ""), (extract_dir(base, SOURCES[0]), "musl:"), (base / "_gen", "generated:")):
                try:
                    rel_origins.append(label + str(p.relative_to(r)))
                    break
                except ValueError:
                    continue
            else:
                rel_origins.append(o)
        cands.append(Candidate(src.lib, rel, fn, unit, rel_origins))
    return cands, None


def validate(tc: Toolchain, cand: Candidate) -> dict | None:
    if len(cand.text.encode()) > MAX_UNIT_BYTES:
        return None
    try:
        cfront.parse(cand.text)
    except cfront.ParseError:
        return None
    insns = {}
    code_o2 = None
    for tier in TIERS:
        obj = tc.compile(cand.text, tier)
        if obj is None:
            return None
        img = tc.image(obj, cand.function)
        if img is None:
            return None
        insns[tier] = img.n_insns
        if tier == "O2":
            code_o2 = img.fn.code
    if insns["O2"] < MIN_INSNS_O2:
        return None
    return {"n_insns": insns, "o2_sha256": hashlib.sha256(code_o2).hexdigest()}


@functools.lru_cache(maxsize=None)
def copyright_notice(path: Path) -> str | None:
    text = path.read_text(errors="replace")
    for m in re.finditer(r"/\*.*?\*/", text, re.S):
        if re.search(r"copyright|permission|public domain|licen[cs]e", m.group(0), re.I):
            return m.group(0)
    return None


def spdx_and(ids: set[str]) -> str:
    """Conjunction of SPDX expressions. AND binds tighter than OR, so an OR operand gets parentheses."""
    return " AND ".join(f"({x})" if " OR " in x and len(ids) > 1 else x for x in sorted(ids))


def detect_spdx(notice: str | None, default: str) -> str:
    """SPDX id for one musl file from its notice (musl's COPYRIGHT defers to per-file notices)."""
    if not notice:
        return default
    t = " ".join(re.sub(r"(^|\n)\s*\*+", " ", notice.lower()).split())
    if "sun microsystems" in t and "freely granted" in t:
        return "SunPro"
    if "public domain" in t:
        return "LicenseRef-Public-Domain"
    if "redistribution and use in source and binary forms" in t:
        if "advertising" in t:
            return "BSD-4-Clause"
        return "BSD-3-Clause" if "neither the name" in t or " 3. " in t else "BSD-2-Clause"
    if "permission to use, copy, modify, and distribute this software for any purpose" in t:
        return "ISC"
    return default


def file_license(base: Path, lib: str, origin: str) -> str:
    """SPDX id of one origin file as recorded by scan_file ('musl:' and 'generated:' prefixes allowed)."""
    if origin.startswith("generated:"):
        return "MIT"
    if origin.startswith("musl:"):
        lib, origin = "musl", origin[len("musl:"):]
    src = next(s for s in SOURCES if s.lib == lib)
    if lib != "musl":
        return src.spdx
    return detect_spdx(copyright_notice(extract_dir(base, src) / origin), src.spdx)


def sha256_file(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def build(base: Path, out: Path, workers: int) -> None:
    gen_musl_alltypes(base)
    jobs = []
    for i, src in enumerate(SOURCES):
        root = extract_dir(base, src)
        files = sorted({p for g in src.globs for p in root.glob(g)})
        jobs += [(str(base), i, str(p.relative_to(root))) for p in files]
    print(f"scanning {len(jobs)} source files")
    candidates: list[Candidate] = []
    failures: list[str] = []
    with ProcessPoolExecutor(workers) as pool:
        for cands, err in pool.map(scan_file, jobs, chunksize=4):
            candidates += cands
            if err:
                failures.append(err)
    print(f"{len(candidates)} candidate functions, {len(failures)} files skipped")

    seen_text: set[str] = set()
    unique: list[Candidate] = []
    for c in candidates:
        h = hashlib.sha256(c.text.encode()).hexdigest()
        if h not in seen_text:
            seen_text.add(h)
            unique.append(c)

    tc = Toolchain()
    with ThreadPoolExecutor(workers) as pool:
        checks = list(pool.map(lambda c: validate(tc, c), unique))

    units_dir = out / "units"
    if units_dir.exists():
        shutil.rmtree(units_dir)
    index = []
    seen_code: set[str] = set()
    used_files: dict[str, set[str]] = {}
    for cand, info in zip(unique, checks, strict=True):
        if info is None or info["o2_sha256"] in seen_code:
            continue
        seen_code.add(info["o2_sha256"])
        stem = re.sub(r"[^A-Za-z0-9_]+", "_", re.sub(r"\.c$", "", re.sub(r"^src/", "", cand.file)))
        uid = f"{cand.lib}/{stem}/{cand.function}"
        rel = Path("units", cand.lib, f"{stem}__{cand.function}.c")
        (out / rel).parent.mkdir(parents=True, exist_ok=True)
        (out / rel).write_text(cand.text)
        index.append({
            "id": uid,
            "lib": cand.lib,
            "source_file": cand.file,
            "function": cand.function,
            "unit": str(rel),
            "unit_sha256": hashlib.sha256(cand.text.encode()).hexdigest(),
            "spdx": spdx_and({file_license(base, cand.lib, o) for o in cand.origin_files}),
            "origin_files": cand.origin_files,
            "n_insns": info["n_insns"],
        })
        used_files.setdefault(cand.lib, set()).update(cand.origin_files)

    write_manifest(base, out, index, used_files)
    (out / "index.json").write_text(json.dumps({
        "format": 1,
        "toolchain": "gcc-13 (Debian 13.3.0-16) 13.3.0",
        "min_insns_o2": MIN_INSNS_O2,
        "units": index,
    }, indent=1) + "\n")
    (out / "build-log.txt").write_text(
        f"scanned {len(jobs)} files, {len(candidates)} candidates, {len(unique)} unique texts, "
        f"{len(index)} units kept\n\nskipped files:\n" + "\n".join(sorted(failures)) + "\n"
    )
    print(f"kept {len(index)} units")


def write_manifest(base: Path, out: Path, index: list[dict], used_files: dict[str, set[str]]) -> None:
    (out / "licenses").mkdir(parents=True, exist_ok=True)
    (out / "notices").mkdir(parents=True, exist_ok=True)
    entries = []
    for src in SOURCES:
        root = extract_dir(base, src)
        lic_dst = Path("licenses", f"{src.lib}.txt")
        shutil.copyfile(root / src.license_file, out / lic_dst)
        files = []
        notices = []
        for rel in sorted(used_files.get(src.lib, ())):
            if rel.startswith("generated:"):
                files.append({"path": rel, "sha256": None, "note": "generated by corpus_build.gen_musl_alltypes"})
                continue
            if rel.startswith("musl:"):
                continue  # recorded under the musl entry
            p = root / rel
            files.append({"path": rel, "sha256": sha256_file(p), "spdx": file_license(base, src.lib, rel)})
            if notice := copyright_notice(p):
                notices.append(f"==> {rel} <==\n{notice}\n")
        if src.lib == "musl":
            others = {r[len("musl:"):] for fs in used_files.values() for r in fs if r.startswith("musl:")}
            known = {f["path"] for f in files}
            for rel in sorted(others - known):
                files.append({"path": rel, "sha256": sha256_file(root / rel), "spdx": file_license(base, "musl", rel)})
        notice_path = Path("notices", f"{src.lib}.txt")
        (out / notice_path).write_text("".join(notices) or "(no per-file notices; see the license file)\n")
        entries.append({
            "lib": src.lib,
            "version": src.version,
            "url": src.url,
            "archive_sha256": src.sha256,
            "upstream_commit": src.commit,
            "spdx": src.spdx,
            "spdx_files": sorted({f["spdx"] for f in files if f.get("spdx")}),
            "license_file": str(lic_dst),
            "notices_file": str(notice_path),
            "units": sum(1 for u in index if u["lib"] == src.lib),
            "files": files,
        })
    (out / "manifest.json").write_text(json.dumps({"format": 1, "sources": entries}, indent=1) + "\n")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    f = sub.add_parser("fetch")
    f.add_argument("--dir", type=Path, required=True)
    b = sub.add_parser("build")
    b.add_argument("--dir", type=Path, required=True)
    b.add_argument("--out", type=Path, required=True)
    b.add_argument("--workers", type=int, default=8)
    args = ap.parse_args()
    if args.cmd == "fetch":
        fetch(args.dir)
    else:
        build(args.dir.resolve(), args.out.resolve(), args.workers)


if __name__ == "__main__":
    main()
