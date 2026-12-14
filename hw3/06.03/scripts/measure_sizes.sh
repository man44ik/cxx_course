#!/usr/bin/env bash
###############################################################################

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "$SCRIPT_DIR/common.sh"

###############################################################################

prepare_build_dir
cd "$BUILD_DIR"

mkdir -p "$B1" "$B2"

run_full_0601() {
    rm -rf "$B1"
    mkdir -p "$B1"

    "$CXX" "${COMMON_FLAGS[@]}" -c "$SOURCE_0601/main.cpp" -o "$B1/main.o"
    "$CXX" "${COMMON_FLAGS[@]}" -c "$SOURCE_0601/Rational.cpp" -o "$B1/Rational.o"
    "$CXX" "$B1/main.o" "$B1/Rational.o" -o "$B1/app"
}

run_full_0602() {
    run_std_module

    rm -rf "$B2"
    mkdir -p "$B2"

    "$CXX" "${COMMON_FLAGS[@]}" "${MODULE_FLAGS[@]}" \
        -c "$SOURCE_0602/Rational_details.cppm" -o "$B2/Rational_details.o"
    "$CXX" "${COMMON_FLAGS[@]}" "${MODULE_FLAGS[@]}" \
        -c "$SOURCE_0602/Rational.cppm" -o "$B2/Rational.o"
    "$CXX" "${COMMON_FLAGS[@]}" "${MODULE_FLAGS[@]}" \
        -c "$SOURCE_0602/Rational.cpp" -o "$B2/Rational_impl.o"
    "$CXX" "${COMMON_FLAGS[@]}" "${MODULE_FLAGS[@]}" \
        -c "$SOURCE_0602/main.cpp" -o "$B2/main.o"
    "$CXX" "$B2/Rational_details.o" "$B2/Rational.o" \
        "$B2/Rational_impl.o" "$B2/main.o" -o "$B2/app"
}

run_full_0601
run_full_0602

print_size() {
    local label="$1"
    local path="$2"
    local bytes
    bytes="$(stat -c '%s' "$path")"
    local kib
    kib="$(awk -v bytes="$bytes" 'BEGIN { printf "%.1f", bytes / 1024 }')"
    printf "    %-34s %10s bytes (%s KiB)\n" "$label" "$bytes" "$kib"
}

###############################################################################
# Report
###############################################################################

echo
echo "========================================================================"
echo "06.03. Размеры объектных файлов, исполняемых файлов и gcm.cache"
echo "========================================================================"
echo "Компилятор : $("$CXX" --version | head -n 1)"
echo "Флаги      : ${COMMON_FLAGS[*]}"
echo "Модули     : ${MODULE_FLAGS[*]}, стандартный модуль: --compile-std-module"
echo "========================================================================"
echo
echo "06.01 (заголовочные файлы)"
print_size "Rational.o" "$B1/Rational.o"
print_size "main.o" "$B1/main.o"
print_size "app" "$B1/app"
echo
echo "06.02 (модули)"
print_size "Rational_details.o" "$B2/Rational_details.o"
print_size "Rational.o" "$B2/Rational.o"
print_size "Rational_impl.o" "$B2/Rational_impl.o"
print_size "main.o" "$B2/main.o"
print_size "app" "$B2/app"
echo
echo "gcm.cache"
print_size "std.gcm" "gcm.cache/std.gcm"
print_size "std.compat.gcm" "gcm.cache/std.compat.gcm"
print_size "rational-details.gcm" "gcm.cache/rational-details.gcm"
print_size "rational.gcm" "gcm.cache/rational.gcm"
echo "========================================================================"
