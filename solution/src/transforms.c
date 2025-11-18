#include "transforms.h"
#include <string.h>

struct image transform_none(const struct image* source) {
    return image_copy(source);
}

struct image rotate_cw90(const struct image* source) {
    struct image result = image_create(source->height, source->width);
    if (result.data == NULL) {
        return result;
    }

    for (uint64_t y = 0; y < source->height; y++) {
        for (uint64_t x = 0; x < source->width; x++) {
            uint64_t src_index = y * source->width + x;
            uint64_t dst_x = source->height - 1 - y;
            uint64_t dst_y = x;
            uint64_t dst_index = dst_y * result.width + dst_x;
            result.data[dst_index] = source->data[src_index];
        }
    }

    return result;
}

struct image rotate_ccw90(const struct image* source) {
    struct image result = image_create(source->height, source->width);
    if (result.data == NULL) {
        return result;
    }

    for (uint64_t y = 0; y < source->height; y++) {
        for (uint64_t x = 0; x < source->width; x++) {
            uint64_t src_index = y * source->width + x;
            uint64_t dst_x = y;
            uint64_t dst_y = source->width - 1 - x;
            uint64_t dst_index = dst_y * result.width + dst_x;
            result.data[dst_index] = source->data[src_index];
        }
    }

    return result;
}

struct image flip_horizontal(const struct image* source) {
    struct image result = image_create(source->width, source->height);
    if (result.data == NULL) {
        return result;
    }

    for (uint64_t y = 0; y < source->height; y++) {
        for (uint64_t x = 0; x < source->width; x++) {
            uint64_t src_index = y * source->width + x;
            uint64_t dst_x = source->width - 1 - x;
            uint64_t dst_index = y * result.width + dst_x;
            result.data[dst_index] = source->data[src_index];
        }
    }

    return result;
}

struct image flip_vertical(const struct image* source) {
    struct image result = image_create(source->width, source->height);
    if (result.data == NULL) {
        return result;
    }

    for (uint64_t y = 0; y < source->height; y++) {
        for (uint64_t x = 0; x < source->width; x++) {
            uint64_t src_index = y * source->width + x;
            uint64_t dst_y = source->height - 1 - y;
            uint64_t dst_index = dst_y * result.width + x;
            result.data[dst_index] = source->data[src_index];
        }
    }

    return result;
}
