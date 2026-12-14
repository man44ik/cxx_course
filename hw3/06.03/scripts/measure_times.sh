#!/usr/bin/env bash
###############################################################################

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "$SCRIPT_DIR/common.sh"

###############################################################################

prepare_build_dir
cd "$BUILD_DIR"

mkdir -p "$B1" "$B2"

###############################################################################
# 06.01: header files
###############################################################################

measure_samples "$BUILD_DIR/samples/0601-main.times" \
    "$CXX" "${COMMON_FLAGS[@]}" \
    -c "$SOURCE_0601/main.cpp" -o "$B1/main.o"

measure_samples "$BUILD_DIR/samples/0601-rational.times" \
    "$CXX" "${COMMON_FLAGS[@]}" \
    -c "$SOURCE_0601/Rational.cpp" -o "$B1/Rational.o"

measure_samples "$BUILD_DIR/samples/0601-link.times" \
    "$CXX" "$B1/main.o" "$B1/Rational.o" -o "$B1/app"

run_full_0601() {
    rm -rf "$B1"
    mkdir -p "$B1"

    "$CXX" "${COMMON_FLAGS[@]}" -c "$SOURCE_0601/main.cpp" -o "$B1/main.o"
    "$CXX" "${COMMON_FLAGS[@]}" -c "$SOURCE_0601/Rational.cpp" -o "$B1/Rational.o"
    "$CXX" "$B1/main.o" "$B1/Rational.o" -o "$B1/app"
}

measure_samples "$BUILD_DIR/samples/0601-full.times" run_full_0601

###############################################################################
# 06.02: modules
###############################################################################

measure_samples "$BUILD_DIR/samples/0602-std.times" run_std_module

measure_samples "$BUILD_DIR/samples/0602-details.times" \
    "$CXX" "${COMMON_FLAGS[@]}" "${MODULE_FLAGS[@]}" \
    -c "$SOURCE_0602/Rational_details.cppm" -o "$B2/Rational_details.o"

measure_samples "$BUILD_DIR/samples/0602-interface.times" \
    "$CXX" "${COMMON_FLAGS[@]}" "${MODULE_FLAGS[@]}" \
    -c "$SOURCE_0602/Rational.cppm" -o "$B2/Rational.o"

measure_samples "$BUILD_DIR/samples/0602-impl.times" \
    "$CXX" "${COMMON_FLAGS[@]}" "${MODULE_FLAGS[@]}" \
    -c "$SOURCE_0602/Rational.cpp" -o "$B2/Rational_impl.o"

measure_samples "$BUILD_DIR/samples/0602-main.times" \
    "$CXX" "${COMMON_FLAGS[@]}" "${MODULE_FLAGS[@]}" \
    -c "$SOURCE_0602/main.cpp" -o "$B2/main.o"

measure_samples "$BUILD_DIR/samples/0602-link.times" \
    "$CXX" "$B2/Rational_details.o" "$B2/Rational.o" \
    "$B2/Rational_impl.o" "$B2/main.o" -o "$B2/app"

run_full_0602_warm() {
    rm -rf "$B2"
    mkdir -p "$B2"

    rm -f gcm.cache/rational.gcm gcm.cache/rational-details.gcm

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

run_full_0602_cold() {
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

measure_samples "$BUILD_DIR/samples/0602-full-warm.times" run_full_0602_warm

measure_samples "$BUILD_DIR/samples/0602-full-cold.times" run_full_0602_cold

###############################################################################
# Report
###############################################################################

echo "========================================================================"
echo "06.03. Время сборки решений 06.01 и 06.02"
echo "========================================================================"
echo "Компилятор : $("$CXX" --version | head -n 1)"
echo "Повторов   : $REPEATS на каждое измерение"
echo "Флаги      : ${COMMON_FLAGS[*]}"
echo "Модули     : ${MODULE_FLAGS[*]}, стандартный модуль: --compile-std-module"
echo "========================================================================"
echo
echo "06.01 (заголовочные файлы)"
printf "  Компиляция main.cpp -> main.o          : %s\n" "$(stats "$BUILD_DIR/samples/0601-main.times")"
printf "  Компиляция Rational.cpp -> Rational.o  : %s\n" "$(stats "$BUILD_DIR/samples/0601-rational.times")"
printf "  Линковка объектных файлов              : %s\n" "$(stats "$BUILD_DIR/samples/0601-link.times")"
printf "  Полная сборка                          : %s\n" "$(stats "$BUILD_DIR/samples/0601-full.times")"
echo
echo "06.02 (модули)"
printf "  Сборка модуля std                      : %s\n" "$(stats "$BUILD_DIR/samples/0602-std.times")"
printf "  Компиляция Rational_details.cppm       : %s\n" "$(stats "$BUILD_DIR/samples/0602-details.times")"
printf "  Компиляция Rational.cppm               : %s\n" "$(stats "$BUILD_DIR/samples/0602-interface.times")"
printf "  Компиляция Rational.cpp                : %s\n" "$(stats "$BUILD_DIR/samples/0602-impl.times")"
printf "  Компиляция main.cpp                    : %s\n" "$(stats "$BUILD_DIR/samples/0602-main.times")"
printf "  Линковка объектных файлов              : %s\n" "$(stats "$BUILD_DIR/samples/0602-link.times")"
printf "  Полная сборка (std уже собран)         : %s\n" "$(stats "$BUILD_DIR/samples/0602-full-warm.times")"
printf "  Полная сборка (с нуля, включая std)    : %s\n" "$(stats "$BUILD_DIR/samples/0602-full-cold.times")"
echo "========================================================================"
