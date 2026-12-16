// SPDX-License-Identifier: Apache-2.0
#ifndef MINIGUI_IMAGE_LAYOUT_H
#define MINIGUI_IMAGE_LAYOUT_H

#include <limits.h>
#include <stdint.h>

typedef enum {
  MINIGUI_IMAGE_NONE,
  MINIGUI_IMAGE_FILL,
  MINIGUI_IMAGE_UNIFORM,
  MINIGUI_IMAGE_UNIFORM_TO_FILL
} MiniGuiImageStretch;

typedef struct {
  int x, y, width, height;
} MiniGuiImageRect;

static inline int minigui_image_extent(int source, int target, int basis,
                                       int cover) {
  int64_t product = (int64_t)source * target;
  if (cover)
    product += basis - 1;
  int64_t rounded = product / basis;
  if (rounded < 1)
    return 1;
  return rounded > INT_MAX ? INT_MAX : (int)rounded;
}

static inline MiniGuiImageRect
minigui_image_rect(int source_width, int source_height, int width, int height,
                   MiniGuiImageStretch stretch) {
  MiniGuiImageRect rect = {0, 0, 0, 0};
  if (source_width <= 0 || source_height <= 0 || width <= 0 || height <= 0)
    return rect;
  rect.width = source_width;
  rect.height = source_height;
  if (stretch == MINIGUI_IMAGE_FILL) {
    rect.width = width;
    rect.height = height;
  } else if (stretch == MINIGUI_IMAGE_UNIFORM ||
             stretch == MINIGUI_IMAGE_UNIFORM_TO_FILL) {
    int cover = stretch == MINIGUI_IMAGE_UNIFORM_TO_FILL;
    int by_width = (int64_t)width * source_height <= (int64_t)height * source_width;
    if (cover)
      by_width = !by_width;
    if (by_width) {
      rect.width = width;
      rect.height = minigui_image_extent(source_height, width, source_width, cover);
    } else {
      rect.width = minigui_image_extent(source_width, height, source_height, cover);
      rect.height = height;
    }
  }
  rect.x = (width - rect.width) / 2;
  rect.y = (height - rect.height) / 2;
  return rect;
}

#endif
