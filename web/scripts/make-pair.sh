#!/usr/bin/env bash
# Regenerate web/data from web/pairs/<id>/ with the real checker (Season flags).
# Needs the repo's Linux environment: run it in the dev container on a Mac
# (scripts/dev/linux.sh 'web/scripts/make-pair.sh pair hash31 hash31').
#
# usage: web/scripts/make-pair.sh pair|near <pair-id> <symbol>
set -euo pipefail
exec uv run python "$(dirname "$0")/make_pair.py" "$@"
