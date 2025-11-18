#ifndef TRANSFORMS_H
#define TRANSFORMS_H

#include "image.h"

struct image rotate_cw90(const struct image* source);

struct image rotate_ccw90(const struct image* source);

struct image flip_horizontal(const struct image* source);

struct image flip_vertical(const struct image* source);

struct image transform_none(const struct image* source);

#endif
