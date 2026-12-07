# Linux x86-64 shell for building and testing Kober on any host with Docker.
# On Apple Silicon it runs under Rosetta. bubblewrap comes from bookworm (0.8):
# trixie's 0.11 uses a mount syscall Rosetta does not translate. The sandbox
# binary is not part of any verdict, so its version does not affect results.
# PLATFORM=linux/arm64 builds a native arm64 variant for the Mac localnet only:
# it adds Debian's x86-64 cross compiler and binutils for the dev checker.
ARG PLATFORM=linux/amd64
FROM --platform=$PLATFORM debian:trixie-slim
RUN echo 'deb http://deb.debian.org/debian bookworm main' > /etc/apt/sources.list.d/bookworm.list \
 && printf 'Package: *\nPin: release n=bookworm\nPin-Priority: 100\n' > /etc/apt/preferences.d/bookworm \
 && apt-get update -qq \
 && apt-get install -y -qq --no-install-recommends gcc-13=13.3.0-16 binutils python3 python3-venv \
      curl ca-certificates git xz-utils procps jq \
 && if [ "$(dpkg --print-architecture)" != amd64 ]; then \
      apt-get install -y -qq --no-install-recommends \
        gcc-13-x86-64-linux-gnu=13.3.0-16cross1 binutils-x86-64-linux-gnu=2.44-3; fi \
 && apt-get install -y -qq --no-install-recommends -t bookworm bubblewrap \
 && rm -rf /var/lib/apt/lists/*
RUN curl -LsSf https://astral.sh/uv/install.sh | env UV_INSTALL_DIR=/usr/local/bin sh
ARG UID=1000
RUN useradd -m -u "$UID" -U dev
USER dev
RUN mkdir -p /home/dev/.cache /home/dev/venv
ENV UV_CACHE_DIR=/home/dev/.cache/uv UV_PROJECT_ENVIRONMENT=/home/dev/venv
