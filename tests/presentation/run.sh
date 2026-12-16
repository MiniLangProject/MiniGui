#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")/../.."
presentation_compiler="${MLC:-../MiniLangCompilerML/build/mlc_linux_x64}"
presentation_std="${MINILANG_STD:-../MiniLangCompilerML}"
if [[ ! -x "$presentation_compiler" || ! -d "$presentation_std/std" ]]; then
    printf 'Set MLC to a native MiniLang 1.3.21+ compiler and MINILANG_STD to the directory containing std/.\n' >&2
    exit 2
fi
mkdir -p tests/tmp/presentation
for presentation_suite in input_unicode layout_commands recording_contract clipboard_contract composition dock_interaction; do
    presentation_output="tests/tmp/presentation/$presentation_suite"
    "$presentation_compiler" "tests/presentation/$presentation_suite.ml2" "$presentation_output" \
        --target linux-x64 -DMINIGUI_SYSTEM_ONLY=1 -I "$presentation_std" -I . >"$presentation_output.build.log" 2>&1
    if [[ "$presentation_suite" == recording_contract ]]; then
        "$presentation_output" tests/tmp/presentation/recording.svg
    else
        "$presentation_output"
    fi
done
if [[ "${TEST_NATIVE_SURFACE:-0}" == 1 ]]; then
    native_output="$PWD/tests/tmp/presentation/native-surface"
    bash native/linux/build.sh "$native_output"
    "$presentation_compiler" tests/presentation/native_surface_smoke.ml2 "$native_output/smoke" \
        --target linux-x64 -I "$presentation_std" -I . >"$native_output/smoke.build.log" 2>&1
    GDK_BACKEND=x11 LIBGL_ALWAYS_SOFTWARE=1 xvfb-run -a "$native_output/smoke" --clipboard
fi
