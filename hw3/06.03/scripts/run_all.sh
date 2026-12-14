#!/usr/bin/env bash
###############################################################################

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CASE_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"

OUTPUT="${1:-$CASE_DIR/results.txt}"

bash "$SCRIPT_DIR/measure_times.sh" > "$OUTPUT"
bash "$SCRIPT_DIR/measure_sizes.sh" >> "$OUTPUT"

cat "$OUTPUT"
