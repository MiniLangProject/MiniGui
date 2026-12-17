#!/usr/bin/env bash
# SPDX-License-Identifier: Apache-2.0
set -euo pipefail
root="$(cd "$(dirname "$0")/../.." && pwd)"
cd "$root"
compiler="../MiniLangCompilerPy/mlc_win64.py"
if [[ $# -gt 0 ]]; then compiler="$1"; fi
out="$root/tests/tmp/cross-platform"
mkdir -p "$out"
compile() {
  if [[ "$compiler" == *.py ]]; then python3 "$compiler" "$@"; else "$compiler" "$@"; fi
}
bash native/linux/build.sh
cp build/native/linux-x64/libminigui_gtk.so "$out/"
packages=(gtk+-3.0 gtksourceview-4 ayatana-appindicator3-0.1 gmodule-2.0)
cc -std=c11 -O1 -g tests/minigui/linux_backend_test.c \
  native/linux/minigui_rtf.c native/linux/minigui_rtf_import.c native/linux/minigui_rtf_export.c \
  native/linux/minigui_rtf_picture.c \
  native/linux/minigui_rtf_history.c native/linux/minigui_rtf_lists.c native/linux/minigui_rtf_spans.c \
  -o "$out/linux-backend-test" \
  $(pkg-config --cflags "${packages[@]}" webkit2gtk-4.1) \
  $(pkg-config --libs "${packages[@]}") -lm
GDK_BACKEND=x11 LIBGL_ALWAYS_SOFTWARE=1 xvfb-run -a "$out/linux-backend-test"
compile tests/minigui/cross_platform_smoke.ml "$out/cross-smoke" --target linux-x64 -I . -I ../MiniLangCompilerPy
GDK_BACKEND=x11 LIBGL_ALWAYS_SOFTWARE=1 xvfb-run -a "$out/cross-smoke"
compile tests/minigui/file_dialog_api_smoke.ml "$out/file-dialog-api-smoke" --target linux-x64 -I . -I ../MiniLangCompilerPy
GDK_BACKEND=x11 LIBGL_ALWAYS_SOFTWARE=1 xvfb-run -a "$out/file-dialog-api-smoke"
compile tests/minigui/resize_smoke.ml "$out/resize-smoke" --target linux-x64 -I . -I ../MiniLangCompilerPy
GDK_BACKEND=x11 LIBGL_ALWAYS_SOFTWARE=1 xvfb-run -a "$out/resize-smoke"
compile tools/minigui.ml "$out/minigui" --target linux-x64 -I . -I ../MiniLangCompilerPy
cp examples/reusable-control/{app.mson,app.ml,counter.mson,counter.ml} "$out/"
cp tests/minigui/component_factory_smoke.ml "$out/"
"$out/minigui" generate "$out/counter.mson" --component Counter --output "$out/counter.gui.ml"
"$out/minigui" generate "$out/counter.mson" --component CounterCaption --output "$out/counter_caption.gui.ml"
"$out/minigui" generate "$out/app.mson" --output "$out/reusable-control.gui.ml"
compile "$out/reusable-control.gui.ml" "$out/reusable-control" --target linux-x64 -I . -I ../MiniLangCompilerPy
compile "$out/component_factory_smoke.ml" "$out/component-factory-smoke" --target linux-x64 -I . -I ../MiniLangCompilerPy
GDK_BACKEND=x11 LIBGL_ALWAYS_SOFTWARE=1 xvfb-run -a "$out/component-factory-smoke"
cp tests/minigui/view_host_smoke.ml2 "$out/"
compile "$out/view_host_smoke.ml2" "$out/view-host-smoke" --target linux-x64 -I . -I ../MiniLangCompilerPy
GDK_BACKEND=x11 LIBGL_ALWAYS_SOFTWARE=1 xvfb-run -a "$out/view-host-smoke"
cp tests/minigui/codebehind_modern_{app,counter}.ml2 "$out/"
"$out/minigui" generate "$out/counter.mson" --component Counter --code-behind codebehind_modern_counter.ml2 --output "$out/counter.gui.ml"
"$out/minigui" generate "$out/app.mson" --code-behind codebehind_modern_app.ml2 --output "$out/reusable-control-modern.gui.ml"
compile "$out/reusable-control-modern.gui.ml" "$out/reusable-control-modern" --target linux-x64 -I . -I ../MiniLangCompilerPy
compile "$out/component_factory_smoke.ml" "$out/component-factory-smoke-modern" --target linux-x64 -I . -I ../MiniLangCompilerPy
GDK_BACKEND=x11 LIBGL_ALWAYS_SOFTWARE=1 xvfb-run -a "$out/component-factory-smoke-modern"
for example in hello-gui customer-form control-gallery advanced-controls; do
  "$out/minigui" build "examples/$example/app.mson" --target linux-x64 \
    --compiler "$compiler" --library-dir . --output "$out/$example"
  set +e
  GDK_BACKEND=x11 LIBGL_ALWAYS_SOFTWARE=1 timeout 3s xvfb-run -a "$out/$example" > "$out/$example.log" 2>&1
  status=$?
  set -e
  if [[ $status != 124 ]] || grep -Eq 'Error occured|CRITICAL|Segmentation fault' "$out/$example.log"; then
    cat "$out/$example.log"
    echo "FAIL: $example startup (status $status)" >&2
    exit 1
  fi
  echo "PASS: $example native Linux build and startup"
done
echo "MiniGui Linux tests OK"
