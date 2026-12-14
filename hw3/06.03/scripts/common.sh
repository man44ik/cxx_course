#!/usr/bin/env bash
###############################################################################

set -euo pipefail

export LC_ALL=C
export TIMEFORMAT='%3R'

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CASE_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
ROOT_DIR="$(cd "$CASE_DIR/../.." && pwd)"

SOURCE_0601="$ROOT_DIR/hw3/06.01"
SOURCE_0602="$ROOT_DIR/hw3/06.02"

BUILD_DIR="${BUILD_DIR:-$CASE_DIR/build}"
REPEATS="${REPEATS:-5}"

CXX="${CXX:-g++}"
COMMON_FLAGS=(-std=c++23 -Wall -Wextra -Wpedantic -Werror)
MODULE_FLAGS=(-fmodules)

B1="$BUILD_DIR/0601"
B2="$BUILD_DIR/0602"

###############################################################################

prepare_build_dir() {
    rm -rf "$BUILD_DIR"
    mkdir -p "$BUILD_DIR/samples" "$BUILD_DIR/gcm.cache"
}

time_command() {
    local log="$1"
    shift
    { time "$@" > /dev/null; } 2> "$log"
    tail -n 1 "$log"
}

measure_samples() {
    local samples="$1"
    shift

    : > "$samples"

    local log="$BUILD_DIR/time.log"

    for ((iteration = 1; iteration <= REPEATS; ++iteration)); do
        local value
        value="$(time_command "$log" "$@")"
        echo "$value" >> "$samples"
    done
}

stats() {
    python3 - "$1" <<'PY'
import statistics
import sys

values = [float(line) for line in open(sys.argv[1]) if line.strip()]
print(
    f"median={statistics.median(values):.3f} s, "
    f"mean={statistics.mean(values):.3f} s, "
    f"samples=[{', '.join(f'{value:.3f}' for value in values)}]"
)
PY
}

run_std_module() {
    rm -rf gcm.cache
    mkdir -p gcm.cache

    "$CXX" "${COMMON_FLAGS[@]}" "${MODULE_FLAGS[@]}" \
        --compile-std-module -x c++ -c /dev/null -o "$BUILD_DIR/std_probe.o"
}

###############################################################################
