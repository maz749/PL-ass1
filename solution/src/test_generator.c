#include <stdio.h>
#include "../include/image.h"
#include "../include/bmp.h"

int main() {
    struct image img = image_create(4, 4);

    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            int idx = y * 4 + x;
            if (x < 2 && y < 2) {
                img.data[idx].r = 255;
                img.data[idx].g = 0;
                img.data[idx].b = 0;
            } else if (x >= 2 && y < 2) {
                img.data[idx].r = 0;
                img.data[idx].g = 255;
                img.data[idx].b = 0;
            } else if (x < 2 && y >= 2) {
                img.data[idx].r = 0;
                img.data[idx].g = 0;
                img.data[idx].b = 255;
            } else {
                img.data[idx].r = 255;
                img.data[idx].g = 255;
                img.data[idx].b = 0;
            }
        }
    }

    write_bmp_to_file("test.bmp", &img);
    image_destroy(&img);

    printf("Test BMP file created: test.bmp\n");
    return 0;
}
