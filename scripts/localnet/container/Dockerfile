# Linux x86-64 dev shell for Kober on Apple Silicon (runs under Rosetta).
# bubblewrap comes from bookworm (0.8): trixie's 0.11 uses a syscall Rosetta does not translate.
FROM --platform=linux/amd64 debian:trixie-slim
RUN echo 'deb http://deb.debian.org/debian bookworm main' > /etc/apt/sources.list.d/bookworm.list \
 && printf 'Package: *\nPin: release n=bookworm\nPin-Priority: 100\n' > /etc/apt/preferences.d/bookworm \
 && apt-get update -qq \
 && apt-get install -y -qq --no-install-recommends gcc-13=13.3.0-16 binutils python3 python3-venv curl ca-certificates git xz-utils procps jq \
 && apt-get install -y -qq --no-install-recommends -t bookworm bubblewrap \
 && rm -rf /var/lib/apt/lists/*
RUN curl -LsSf https://astral.sh/uv/install.sh | env UV_INSTALL_DIR=/usr/local/bin sh
RUN useradd -m -u 501 -U dev
USER dev
ENV UV_CACHE_DIR=/home/dev/.cache/uv
