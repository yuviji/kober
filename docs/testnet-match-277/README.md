# A live exact match: NetUID 691, round 277

Miner UID 4 answered this private task on Bittensor testnet on Dec 21, 2026. Validator UID 2 judged it exact.

| File | What it is |
| --- | --- |
| `target.o` | The object the validator sent: function `fn_82cd43acb6`, 270 instructions at `-Os` |
| `context.h` | The header the validator sent |
| `task.json` | The task's public fields: symbol, tier, flags, toolchain and checker version |
| `recovered.c` | The miner's answer, byte for byte as the validator stored it |

`recovered.c` is what Claude Opus 5.6 wrote on its third call, in 238 seconds. It worked from the listing, `context.h`
and a Ghidra draft; it never saw the task's own source.

Check it from the repo root:

```sh
D=docs/testnet-match-277
uv run kober verify $D/target.o $D/recovered.c --symbol fn_82cd43acb6 --opt Os --header $D/context.h
# MATCH     fn_82cd43acb6  -Os  identical bytes, relocations and rodata
```

The sha256 digests of `target.o` and `recovered.c` are the `object_sha256` and `source_sha256` of the verdict record for
task `e2dffd6ef03faaac302f7e4a` ([docs/testnet-opus-round.json](../testnet-opus-round.json)). The validator never issues
this task again. The target was generated from the corpus in `corpus/`; its licences are in `corpus/NOTICES.txt`.
