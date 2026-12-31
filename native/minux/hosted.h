// Copyright 2026 Nils Kopal. SPDX-License-Identifier: Apache-2.0
#pragma once
// The surface owns the sole desktop pipe. Hosted controls compose onto a
// snapshot and consume input before it reaches the owner-drawn content.
void *hostSurface();
int hostRead(int *packet);
bool hostRefresh();
void hostPaint(void *target, int width, int height);
bool hostInput(int kind, int *packet, int width, int height);
bool hostDirty();
void hostBox(void *target, int x, int y, int w, int h, unsigned color, int radius = 0);
void hostText(void *target, int x, int y, int w, int h, const char *label, unsigned color, int size,
              int weight, bool centered = false);
int hostWidth(const char *text, int size, int weight);
void hostLine(void *target, int x, int y, int x2, int y2, unsigned color);
