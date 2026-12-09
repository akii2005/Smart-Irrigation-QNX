#!/bin/sh
# Run in a fresh QNX target directory containing the three compiled executables.
set -eu
mode=${1:-baseline}; host=${2:-10.0.2.2}
case "$mode" in baseline|resolved) ;; *) echo 'usage: sh run_demo.sh baseline|resolved HOST_IP'; exit 2;; esac
./ipc_security_broker > "$mode-broker.log" 2>&1 & b=$!
trap 'kill "$b" 2>/dev/null || true' EXIT
sleep 1
./telemetry_genai_client "$host" > "$mode-telemetry.log" 2>&1 & t=$!
./sensor_node "$mode" > "$mode-node.log" 2>&1 || { cat "$mode-node.log"; kill "$t" 2>/dev/null || true; exit 1; }
wait "$t" || echo 'WARNING: telemetry did not complete; inspect log'
cat "$mode-node.log"; cat "$mode-broker.log"; cat "$mode-telemetry.log"
