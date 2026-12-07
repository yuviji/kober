# Developing Kober

The checker compiles for x86-64 Linux with a pinned GCC 13.3.0-16 inside a
bubblewrap sandbox, so the Python parts run on Linux. On any other x86-64
host use the dev container (Apple Silicon: see the arm64 note below):

```sh
scripts/dev/linux.sh 'uv sync && ./toolchain/fetch.sh && uv run pytest -q'
scripts/dev/linux.sh            # interactive shell
```

- The image (`scripts/dev/Dockerfile`) is Debian trixie for x86-64 with
  `gcc-13=13.3.0-16`, binutils, Python 3 and uv.
- On Apple Silicon, run the subnet tests and the localnet natively in the
  arm64 image, never an emulated amd64 one: `scripts/localnet/container.sh up`
  builds it with Debian's x86-64 cross compiler
  (`gcc-13-x86-64-linux-gnu=13.3.0-16cross1`,
  `binutils-x86-64-linux-gnu=2.44-3`, from the same GCC and binutils sources),
  then `scripts/localnet/container.sh exec 'cd subnet && uv run pytest -q ../tests/subnet'`.
- bubblewrap comes from Debian bookworm (0.8). The sandbox is not part of any
  verdict.
- The repository is mounted at its real path, so git worktrees resolve. The
  Linux virtualenv lives in a Docker volume per checkout, never in `.venv`.
- On Linux hosts with Ubuntu's AppArmor user-namespace restriction, allow
  unprivileged user namespaces first
  (`sudo sysctl -w kernel.apparmor_restrict_unprivileged_userns=0`), as CI does.

The judge page in `web/` is plain Node (`npm ci && npm run build`) and runs anywhere.

CI (`.github/workflows/ci.yml`) runs the web build, the checker and task
generator tests, and the subnet tests in this same image, only for the parts a
change touches.
