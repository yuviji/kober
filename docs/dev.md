# Developing Kober

The checker compiles for x86-64 Linux with a pinned GCC 13.3.0 inside a
bubblewrap sandbox, so the Python parts run on Linux. On any other host
(including Apple Silicon Macs) use the dev container:

```sh
scripts/dev/linux.sh 'uv sync && ./toolchain/fetch.sh && uv run pytest -q'
scripts/dev/linux.sh            # interactive shell
```

- The image (`scripts/dev/Dockerfile`) is Debian trixie built for the machine's
  own architecture, never emulated:
  - **amd64**: `gcc-13=13.3.0-16` and binutils, the Season 1 toolchain.
  - **arm64** (Apple Silicon): Debian's x86-64 cross compiler
    `gcc-13-x86-64-linux-gnu=13.3.0-16cross1` with
    `binutils-x86-64-linux-gnu=2.44-3`, built from the same GCC and binutils
    sources. `/usr/bin/gcc-13` links to `x86_64-linux-gnu-gcc-13`, so dev
    tools that call `gcc-13` get the same x86-64 compiler.
  Both carry bubblewrap, Python 3 and uv. The tag is
  `kober-dev:<arch>-<Dockerfile hash>`, so editing the Dockerfile builds a
  fresh image.
- The checker never uses the image's compiler. `kober toolchain fetch` unpacks
  its own sha256-pinned set from `toolchain/packages.lock`, chosen by host
  architecture. On arm64 that set has its own `toolchain_id`
  (`gcc-13.3.0-16cross1-x86_64-on-aarch64`), so its verdicts carry a
  different `checker_version` from a Season validator's. arm64 is a
  development host: see `docs/toolchain-parity.md` for how far its output has
  been shown to equal the Season toolchain's.
- An x86-64 process under emulation (Rosetta, qemu-user) is refused: when
  `/proc/cpuinfo` has no x86 `flags` line, the checker and `checker_version()`
  raise `ToolchainError` instead of reporting the Season `toolchain_id`. The
  bits would be the Season's, but the CPU-time limits would fall elsewhere.
- On Apple Silicon, run the subnet tests and the localnet natively in the
  arm64 image, never an emulated amd64 one: `scripts/localnet/container.sh up`
  builds it with Debian's x86-64 cross compiler
  (`gcc-13-x86-64-linux-gnu=13.3.0-16cross1`,
  `binutils-x86-64-linux-gnu=2.44-3`, from the same GCC and binutils sources),
  then `scripts/localnet/container.sh exec 'cd subnet && uv run pytest -q ../tests/subnet'`.
- The checker needs `bwrap` and `prlimit` (util-linux, present on every
  Debian and Ubuntu system) on the host.
- The repository is mounted at its real path, so git worktrees resolve. The
  Linux virtualenv lives in a Docker volume per checkout and architecture,
  never in `.venv`.
- On Linux hosts with Ubuntu's AppArmor user-namespace restriction, allow
  unprivileged user namespaces first
  (`sudo sysctl -w kernel.apparmor_restrict_unprivileged_userns=0`), as CI does.

The judge page in `web/` is plain Node (`npm ci && npm run build`) and runs anywhere.

CI (`.github/workflows/ci.yml`) runs the web build, the checker and task
generator tests, and the subnet tests in this same image on native x86-64, only
for the parts a change touches. Its dispatch-only `parity` job writes the
x86-64 parity table, and its `limitprobe` job measures how the two
preprocessor bombs end at 1, 2 and 4 workers:

```sh
gh workflow run ci.yml --ref <branch> -f parity=true
gh workflow run ci.yml --ref <branch> -f limitprobe=true
```
