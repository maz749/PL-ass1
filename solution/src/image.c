#include "image.h"
#include <stdlib.h>
#include <string.h>

struct image image_create(uint64_t width, uint64_t height) {
    struct image img;
    img.width = width;
    img.height = height;
    img.data = malloc(sizeof(struct pixel) * width * height);
    if (img.data == NULL) {
        img.width = 0;
        img.height = 0;
    }
    return img;
}

void image_destroy(struct image* img) {
    if (img != NULL && img->data != NULL) {
        free(img->data);
        img->data = NULL;
        img->width = 0;
        img->height = 0;
    }
}

struct image image_copy(const struct image* source) {
    struct image copy = image_create(source->width, source->height);
    if (copy.data != NULL) {
        memcpy(copy.data, source->data, sizeof(struct pixel) * source->width * source->height);
    }
    return copy;
}
