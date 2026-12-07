# Developing Kober

The checker compiles for x86-64 Linux with a pinned GCC 13.3.0-16 inside a
bubblewrap sandbox, so the Python parts run on Linux. On any other host
(including Apple Silicon Macs) use the dev container:

```sh
scripts/dev/linux.sh 'uv sync && ./toolchain/fetch.sh && uv run pytest -q'
scripts/dev/linux.sh            # interactive shell
```

- The image (`scripts/dev/Dockerfile`) is Debian trixie for x86-64 with
  `gcc-13=13.3.0-16`, binutils, Python 3 and uv. On Apple Silicon it runs under
  Rosetta, about three to four times slower than native.
- The checker needs `bwrap` and `prlimit` (util-linux, present on every
  Debian and Ubuntu system) on the host.
- bubblewrap comes from Debian bookworm (0.8). Trixie's 0.11 uses a mount
  syscall Rosetta does not translate. The sandbox is not part of any verdict.
- The repository is mounted at its real path, so git worktrees resolve. The
  Linux virtualenv lives in a Docker volume per checkout, never in `.venv`.
- On Linux hosts with Ubuntu's AppArmor user-namespace restriction, allow
  unprivileged user namespaces first
  (`sudo sysctl -w kernel.apparmor_restrict_unprivileged_userns=0`), as CI does.

The judge page in `web/` is plain Node (`npm ci && npm run build`) and runs anywhere.

CI (`.github/workflows/ci.yml`) runs the web build, the checker and task
generator tests, and the subnet tests in this same image, only for the parts a
change touches.
