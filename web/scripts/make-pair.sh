#!/usr/bin/env bash
# Regenerate data/<id>.json from pairs/<id>/target.c and pairs/<id>/recovered.c.
#
# Both files are compiled with the pinned toolchain and flags, the symbol's
# .text section is extracted from each object, and the two are compared byte
# for byte. Any difference aborts without writing the JSON, so the page can
# only ever show a pair that truly compiles to identical bytes.
#
# usage: scripts/make-pair.sh <pair-id> <symbol>
set -euo pipefail

if [[ $# -ne 2 ]]; then
  echo "usage: $0 <pair-id> <symbol>" >&2
  exit 2
fi
id=$1
sym=$2

web=$(cd "$(dirname "$0")/.." && pwd)
src=$web/pairs/$id
out=$web/data/$id.json

CC=/usr/bin/gcc-13
TOOLCHAIN_ID=gcc-13.3.0-16-x86_64-linux-gnu
FLAGS=(-O2 -c -std=c11 -ffunction-sections -fno-asynchronous-unwind-tables -fcf-protection=none -fno-stack-protector -g0)

fail() {
  echo "make-pair: $*" >&2
  exit 1
}

for tool in "$CC" objcopy objdump readelf cmp sha256sum node; do
  command -v "$tool" >/dev/null || fail "missing $tool"
done
version=$("$CC" --version | head -n1)
[[ $version == *"(Debian 13.3.0-16) 13.3.0" ]] || fail "need Debian gcc-13 13.3.0-16, found: $version"
[[ $("$CC" -dumpmachine) == x86_64-linux-gnu ]] || fail "need an x86_64-linux-gnu target"

work=$(mktemp -d)
trap 'rm -rf "$work" "$out.tmp"' EXIT

for side in target recovered; do
  [[ -f $src/$side.c ]] || fail "missing $src/$side.c"
  "$CC" "${FLAGS[@]}" "$src/$side.c" -o "$work/$side.o"
  objcopy -O binary --only-section=".text.$sym" "$work/$side.o" "$work/$side.bin"
  [[ -s $work/$side.bin ]] || fail "$side.c does not define $sym in .text.$sym"
  # The checker masks relocation sites; until it lands, only relocation-free
  # functions are accepted here.
  if readelf -rW "$work/$side.o" | grep -qF "'.rela.text.$sym'"; then
    fail "$side.o has relocations in .text.$sym; use the checker for those"
  fi
  objdump -d -w -M intel --section=".text.$sym" "$work/$side.o" >"$work/$side.dis"
done

if ! cmp "$work/target.bin" "$work/recovered.bin"; then
  fail "target.c and recovered.c do not compile to the same bytes; nothing written"
fi

node "$web/scripts/pair-json.mjs" \
  --id "$id" --symbol "$sym" --toolchain "$TOOLCHAIN_ID" --flags="${FLAGS[*]}" \
  --src "$src" --work "$work" >"$out.tmp"
mv "$out.tmp" "$out"

echo "match: $(stat -c %s "$work/target.bin") bytes, sha256 $(sha256sum "$work/target.bin" | cut -d' ' -f1)"
echo "wrote ${out#"$web"/}"
