#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")/../.."

presentation_target="${1:-windows-x64}"
if [[ "$presentation_target" != windows-x64 && "$presentation_target" != linux-x64 ]]; then
    printf 'Usage: %s [windows-x64|linux-x64]\n' "$0" >&2
    exit 2
fi
presentation_compiler="${MLC:-../MiniLangCompilerML/build/mlc_linux_x64}"
presentation_std="${MINILANG_STD:-../MiniLangCompilerML}"
if [[ ! -x "$presentation_compiler" || ! -d "$presentation_std/std" ]]; then
    printf 'Set MLC to a native MiniLang 1.3.21+ compiler and MINILANG_STD to its source/distribution directory containing std/.\n' >&2
    exit 2
fi
mkdir -p examples/presentation-surface/build
presentation_output="examples/presentation-surface/build/presentation-surface"
presentation_extra=()
if [[ "$presentation_target" == windows-x64 ]]; then
    presentation_output+=.exe
    presentation_extra=(--subsystem windows -DMINIGUI_SYSTEM_ONLY=1)
elif [[ "${MINIGUI_SYSTEM_ONLY:-0}" == 1 ]]; then
    presentation_extra=(-DMINIGUI_SYSTEM_ONLY=1)
else
    bash native/linux/build.sh "$(cd examples/presentation-surface/build && pwd)"
fi
"$presentation_compiler" examples/presentation-surface/main.ml2 "$presentation_output" \
    --target "$presentation_target" -I "$presentation_std" -I . \
    "${presentation_extra[@]}" >"examples/presentation-surface/build/$presentation_target.log" 2>&1
printf 'Built %s\n' "$presentation_output"
