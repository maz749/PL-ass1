#include "bmp.h"
#include <stdlib.h>
#include <string.h>

#define BMP_SIGNATURE 0x4D42

static uint32_t calculate_padding(uint32_t width) {
    uint32_t row_size = width * sizeof(struct pixel);
    return (4 - (row_size % 4)) % 4;
}

enum read_status from_bmp(FILE* in, struct image* img) {
    if (in == NULL || img == NULL) {
        return READ_ERROR;
    }

    struct bmp_header header;

    if (fread(&header, sizeof(struct bmp_header), 1, in) != 1) {
        return READ_INVALID_HEADER;
    }

    if (header.bfType != BMP_SIGNATURE) {
        return READ_INVALID_SIGNATURE;
    }

    if (header.biBitCount != 24) {
        return READ_INVALID_BITS;
    }

    *img = image_create(header.biWidth, header.biHeight);
    if (img->data == NULL) {
        return READ_ERROR;
    }

    uint32_t padding = calculate_padding(header.biWidth);

    fseek(in, header.bOffBits, SEEK_SET);

    for (uint32_t y = 0; y < header.biHeight; y++) {
        uint32_t row_index = header.biHeight - 1 - y;

        for (uint32_t x = 0; x < header.biWidth; x++) {
            struct pixel* p = &img->data[row_index * header.biWidth + x];
            if (fread(p, sizeof(struct pixel), 1, in) != 1) {
                image_destroy(img);
                return READ_ERROR;
            }
        }

        if (padding > 0) {
            fseek(in, padding, SEEK_CUR);
        }
    }

    return READ_OK;
}

enum write_status to_bmp(FILE* out, const struct image* img) {
    if (out == NULL || img == NULL || img->data == NULL) {
        return WRITE_ERROR;
    }

    uint32_t padding = calculate_padding(img->width);
    uint32_t row_size = img->width * sizeof(struct pixel) + padding;
    uint32_t image_size = row_size * img->height;

    struct bmp_header header = {
        .bfType = BMP_SIGNATURE,
        .bfileSize = sizeof(struct bmp_header) + image_size,
        .bfReserved = 0,
        .bOffBits = sizeof(struct bmp_header),
        .biSize = 40,
        .biWidth = img->width,
        .biHeight = img->height,
        .biPlanes = 1,
        .biBitCount = 24,
        .biCompression = 0,
        .biSizeImage = image_size,
        .biXPelsPerMeter = 0,
        .biYPelsPerMeter = 0,
        .biClrUsed = 0,
        .biClrImportant = 0
    };

    if (fwrite(&header, sizeof(struct bmp_header), 1, out) != 1) {
        return WRITE_ERROR;
    }

    uint8_t padding_bytes[3] = {0, 0, 0};

    for (uint32_t y = 0; y < img->height; y++) {
        uint32_t row_index = img->height - 1 - y;

        for (uint32_t x = 0; x < img->width; x++) {
            const struct pixel* p = &img->data[row_index * img->width + x];
            if (fwrite(p, sizeof(struct pixel), 1, out) != 1) {
                return WRITE_ERROR;
            }
        }

        if (padding > 0) {
            if (fwrite(padding_bytes, 1, padding, out) != padding) {
                return WRITE_ERROR;
            }
        }
    }

    return WRITE_OK;
}

enum read_status read_bmp_from_file(const char* filename, struct image* img) {
    if (filename == NULL || img == NULL) {
        return READ_ERROR;
    }

    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        return READ_ERROR;
    }

    enum read_status status = from_bmp(file, img);

    if (fclose(file) != 0) {
        if (status == READ_OK) {
            image_destroy(img);
        }
        return READ_ERROR;
    }

    return status;
}

enum write_status write_bmp_to_file(const char* filename, const struct image* img) {
    if (filename == NULL || img == NULL) {
        return WRITE_ERROR;
    }

    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        return WRITE_ERROR;
    }

    enum write_status status = to_bmp(file, img);

    if (fclose(file) != 0) {
        return WRITE_ERROR;
    }

    return status;
}
