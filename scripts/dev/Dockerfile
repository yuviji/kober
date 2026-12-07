# Linux shell for building and testing Kober, native on amd64 and arm64.
# Both images carry GCC 13.3.0 and binutils 2.44 generating x86-64 code:
#   amd64  Debian's gcc-13 (the Season 1 toolchain)
#   arm64  Debian's x86-64 cross compiler built from the same sources
#          (x86_64-linux-gnu-gcc-13, also linked as /usr/bin/gcc-13 so dev
#          tools that call gcc-13 get the same x86-64 compiler)
# The checker itself never uses these: it compiles with its own sha256-pinned
# copy (toolchain/packages.lock), selected by host architecture.
# PLATFORM defaults to the build's own platform; scripts/localnet/container.sh
# passes it explicitly (always the Docker host's own architecture).
ARG PLATFORM=$TARGETPLATFORM
FROM --platform=$PLATFORM debian:trixie-slim
RUN arch=$(dpkg --print-architecture) \
 && case "$arch" in \
      amd64) gcc="gcc-13=13.3.0-16 binutils" ;; \
      arm64) gcc="gcc-13-x86-64-linux-gnu=13.3.0-16cross1 cpp-13-x86-64-linux-gnu=13.3.0-16cross1 binutils-x86-64-linux-gnu=2.44-3" ;; \
      *) echo "unsupported architecture $arch" >&2; exit 1 ;; \
    esac \
 && apt-get update -qq \
 && apt-get install -y -qq --no-install-recommends $gcc bubblewrap python3 python3-venv \
      curl ca-certificates git xz-utils procps jq \
 && if [ "$arch" = arm64 ]; then ln -s x86_64-linux-gnu-gcc-13 /usr/bin/gcc-13; fi \
 && rm -rf /var/lib/apt/lists/*
RUN curl -LsSf https://astral.sh/uv/install.sh | env UV_INSTALL_DIR=/usr/local/bin sh
ARG UID=1000
RUN useradd -m -u "$UID" -U dev
USER dev
# Debian's ~/.bash_logout runs when a login shell (bash -lc) leaves through `exit`, with errexit still on
# from the caller's `set -e`; its failing `[ -x ... ] && ...` then turns `exit 0` into exit status 1.
RUN rm -f /home/dev/.bash_logout && mkdir -p /home/dev/.cache /home/dev/venv
ENV UV_CACHE_DIR=/home/dev/.cache/uv UV_PROJECT_ENVIRONMENT=/home/dev/venv
