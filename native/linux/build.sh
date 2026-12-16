#!/usr/bin/env bash
# SPDX-License-Identifier: Apache-2.0
set -euo pipefail
cd "$(dirname "$0")"
out="${1:-../../build/native/linux-x64}"
mkdir -p "$out"
packages=(gtk+-3.0 gtksourceview-4 ayatana-appindicator3-0.1 gmodule-2.0)
cc -std=c11 -fPIC -shared -O2 -Wall -Wextra -Wno-unused-parameter \
  minigui_gtk.c minigui_surface.c minigui_accessibility.c minigui_dock_wayland.c \
  minigui_rtf.c minigui_rtf_import.c minigui_rtf_export.c minigui_rtf_picture.c \
  minigui_rtf_history.c minigui_rtf_lists.c minigui_rtf_spans.c \
  -o "$out/libminigui_gtk.so" \
  $(pkg-config --cflags "${packages[@]}" webkit2gtk-4.1) \
  $(pkg-config --libs "${packages[@]}") -lm
