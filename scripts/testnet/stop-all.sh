#!/usr/bin/env bash
# Stop every Kober testnet process this job started on this host (tmux sessions named kober-*).
# Nothing on chain changes: registrations, stake and published axons stay; validators simply stop setting weights.
for s in $(tmux ls -F '#{session_name}' 2>/dev/null | grep '^kober-'); do
  tmux kill-session -t "$s" && echo "stopped $s"
done
