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
for presentation_suite in counters_contract history_contract chart_gallery input_unicode layout_commands recording_contract clipboard_contract composition dock_interaction; do
    presentation_output="tests/tmp/presentation/$presentation_suite"
    "$presentation_compiler" "tests/presentation/$presentation_suite.ml2" "$presentation_output" \
        --target linux-x64 -DMINIGUI_SYSTEM_ONLY=1 -I "$presentation_std" -I . >"$presentation_output.build.log" 2>&1
    if [[ "$presentation_suite" == recording_contract ]]; then
        "$presentation_output" tests/tmp/presentation/recording.svg
    elif [[ "$presentation_suite" == chart_gallery ]]; then
        "$presentation_output" tests/tmp/presentation/charts.svg
    else
        "$presentation_output"
    fi
done
if [[ "${TEST_NATIVE_SURFACE:-0}" == 1 || "${TEST_NATIVE_VIEW_HOST:-0}" == 1 ||
      "${TEST_NATIVE_AUTOMATION:-0}" == 1 || "${TEST_NATIVE_FLOATING_DOCK:-0}" == 1 ||
      "${TEST_NATIVE_WAYLAND_DOCK:-0}" == 1 || "${TEST_NATIVE_RICH_TEXT:-0}" == 1 ||
      "${TEST_NATIVE_RICH_TEXT_VISUAL:-0}" == 1 || "${TEST_NATIVE_CODE_EDITOR:-0}" == 1 ||
      "${TEST_NATIVE_ACTION_BARS:-0}" == 1 ]]; then
    native_output="$PWD/tests/tmp/presentation/native-surface"
    bash native/linux/build.sh "$native_output"
fi
if [[ "${TEST_NATIVE_FLOATING_DOCK:-0}" == 1 ]]; then
    "$presentation_compiler" tests/presentation/floating_dock_x11.ml2 "$native_output/floating-dock" \
        --target linux-x64 -I "$presentation_std" -I . >"$native_output/floating-dock.build.log" 2>&1
    for scale in 1 2; do
        GDK_BACKEND=x11 GDK_SCALE="$scale" GTK_CSD=0 xvfb-run -a -s '-screen 0 1600x1000x24' \
            python3 tests/presentation/floating_dock_x11.py "$native_output/floating-dock"
    done
fi
if [[ "${TEST_NATIVE_WAYLAND_DOCK:-0}" == 1 ]]; then
    "$presentation_compiler" tests/presentation/floating_dock_wayland.ml2 "$native_output/floating-dock-wayland" \
        --target linux-x64 -I "$presentation_std" -I . >"$native_output/floating-dock-wayland.build.log" 2>&1
    NO_AT_BRIDGE=1 xvfb-run -a -s '-screen 0 1280x900x24' \
        python3 tests/presentation/floating_dock_wayland.py "$native_output/floating-dock-wayland"
fi
if [[ "${TEST_NATIVE_AUTOMATION:-0}" == 1 ]]; then (
    "$presentation_compiler" tests/presentation/automation_surface_smoke.ml2 "$native_output/automation" \
        --target linux-x64 -I "$presentation_std" -I . >"$native_output/automation.build.log" 2>&1
    atspi_runtime=$(mktemp -d /tmp/minigui-atspi.XXXXXX)
    trap 'rm -rf -- "$atspi_runtime"' EXIT
    for scale in 1 2; do
        install -d -m 700 "$atspi_runtime/$scale"
        XDG_RUNTIME_DIR="$atspi_runtime/$scale" GDK_BACKEND=x11 GDK_SCALE="$scale" \
            dbus-run-session -- xvfb-run -a /usr/bin/python3 tests/presentation/automation_atspi.py "$native_output/automation"
    done
); fi
if [[ "${TEST_NATIVE_SURFACE:-0}" == 1 ]]; then
    "$presentation_compiler" tests/presentation/native_surface_smoke.ml2 "$native_output/smoke" \
        --target linux-x64 -I "$presentation_std" -I . >"$native_output/smoke.build.log" 2>&1
    GDK_BACKEND=x11 LIBGL_ALWAYS_SOFTWARE=1 xvfb-run -a "$native_output/smoke" --clipboard
fi
if [[ "${TEST_NATIVE_RICH_TEXT:-0}" == 1 ]]; then
    "$presentation_compiler" tests/presentation/rich_text_roundtrip.ml2 "$native_output/rich-text" \
        --target linux-x64 -I "$presentation_std" -I . >"$native_output/rich-text.build.log" 2>&1
    GDK_BACKEND=x11 NO_AT_BRIDGE=1 xvfb-run -a \
        "$native_output/rich-text" "$native_output/rich-text-roundtrip.rtf" --clipboard
fi
if [[ "${TEST_NATIVE_RICH_TEXT_VISUAL:-0}" == 1 ]]; then
    "$presentation_compiler" tests/presentation/rich_text_list_smoke.ml2 "$native_output/rich-text-list" \
        --target linux-x64 -I "$presentation_std" -I . >"$native_output/rich-text-list.build.log" 2>&1
    for scale in 1 2; do
        GDK_BACKEND=x11 GDK_SCALE="$scale" NO_AT_BRIDGE=1 xvfb-run -a -s '-screen 0 1600x1000x24' \
            python3 tests/presentation/rich_text_list_smoke.py "$native_output/rich-text-list"
    done
fi
if [[ "${TEST_NATIVE_CODE_EDITOR:-0}" == 1 ]]; then
    for editor_suite in code_editor_indent code_editor_gutter code_editor_json code_editor_languages; do
        "$presentation_compiler" "tests/presentation/$editor_suite.ml2" "$native_output/$editor_suite" \
            --target linux-x64 -I "$presentation_std" -I . >"$native_output/$editor_suite.build.log" 2>&1
        for scale in 1 2; do
            GDK_BACKEND=x11 GDK_SCALE="$scale" NO_AT_BRIDGE=1 xvfb-run -a \
                python3 "tests/presentation/$editor_suite.py" "$native_output/$editor_suite"
        done
    done
fi
if [[ "${TEST_NATIVE_VIEW_HOST:-0}" == 1 ]]; then
    "$presentation_compiler" tests/presentation/native_view_host_smoke.ml2 "$native_output/view-host" \
        --target linux-x64 -I "$presentation_std" -I . >"$native_output/view-host.build.log" 2>&1
    for scale in 1 2; do
        GDK_BACKEND=x11 GDK_SCALE="$scale" xvfb-run -a -s '-screen 0 1600x1000x24' \
            python3 tests/presentation/native_view_host_smoke.py "$native_output/view-host"
    done
fi
if [[ "${TEST_NATIVE_ACTION_BARS:-0}" == 1 ]]; then
    "$presentation_compiler" tests/presentation/action_bar_smoke.ml2 "$native_output/action-bar" \
        --target linux-x64 -I "$presentation_std" -I . >"$native_output/action-bar.build.log" 2>&1
    for scale in 1 2; do
        GDK_BACKEND=x11 GDK_SCALE="$scale" NO_AT_BRIDGE=1 xvfb-run -a \
            python3 tests/presentation/action_bar_smoke.py "$native_output/action-bar"
    done
fi
