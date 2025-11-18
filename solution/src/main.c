#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "image.h"
#include "bmp.h"
#include "transforms.h"

typedef struct image (*transform_func)(const struct image*);

static transform_func get_transform(const char* transform_name) {
    if (strcmp(transform_name, "none") == 0) {
        return transform_none;
    } else if (strcmp(transform_name, "cw90") == 0) {
        return rotate_cw90;
    } else if (strcmp(transform_name, "ccw90") == 0) {
        return rotate_ccw90;
    } else if (strcmp(transform_name, "fliph") == 0) {
        return flip_horizontal;
    } else if (strcmp(transform_name, "flipv") == 0) {
        return flip_vertical;
    }
    return NULL;
}

static const char* read_status_to_string(enum read_status status) {
    switch (status) {
        case READ_OK:
            return "Success";
        case READ_INVALID_SIGNATURE:
            return "Invalid BMP signature";
        case READ_INVALID_BITS:
            return "Invalid bit count (only 24-bit BMP supported)";
        case READ_INVALID_HEADER:
            return "Invalid BMP header";
        case READ_ERROR:
            return "Read error";
        default:
            return "Unknown error";
    }
}

static const char* write_status_to_string(enum write_status status) {
    switch (status) {
        case WRITE_OK:
            return "Success";
        case WRITE_ERROR:
            return "Write error";
        default:
            return "Unknown error";
    }
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <source-image> <transformed-image> <transformation>\n", argv[0]);
        fprintf(stderr, "Transformations: none, cw90, ccw90, fliph, flipv\n");
        return EINVAL;
    }

    const char* source_path = argv[1];
    const char* dest_path = argv[2];
    const char* transform_name = argv[3];

    transform_func transform = get_transform(transform_name);
    if (transform == NULL) {
        fprintf(stderr, "Error: Unknown transformation '%s'\n", transform_name);
        fprintf(stderr, "Available transformations: none, cw90, ccw90, fliph, flipv\n");
        return EINVAL;
    }

    struct image source_image;
    enum read_status read_stat = read_bmp_from_file(source_path, &source_image);
    if (read_stat != READ_OK) {
        fprintf(stderr, "Error reading file '%s': %s\n", source_path, read_status_to_string(read_stat));
        return EIO;
    }

    if (source_image.data == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for image\n");
        return ENOMEM;
    }

    struct image transformed_image = transform(&source_image);
    if (transformed_image.data == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for transformed image\n");
        image_destroy(&source_image);
        return ENOMEM;
    }

    enum write_status write_stat = write_bmp_to_file(dest_path, &transformed_image);
    if (write_stat != WRITE_OK) {
        fprintf(stderr, "Error writing file '%s': %s\n", dest_path, write_status_to_string(write_stat));
        image_destroy(&source_image);
        image_destroy(&transformed_image);
        return EIO;
    }

    image_destroy(&source_image);
    image_destroy(&transformed_image);

    return 0;
}
