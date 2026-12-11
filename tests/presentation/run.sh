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
