#include "transform.h"

#include <stdlib.h>

bool transform_flip_horizontal(Image *img) {
    if (!img_is_valid(img)) {
        return false;
    }

    for (uint32_t y = 0; y < img->height; y++) {
        for (uint32_t x = 0; x < img->width / 2U; x++) {
            uint32_t mirror_x = img->width - 1U - x;
            Pixel left = {0, 0, 0};
            Pixel right = {0, 0, 0};
            img_get_pixel(img, x, y, &left);
            img_get_pixel(img, mirror_x, y, &right);
            img_set_pixel(img, x, y, right);
            img_set_pixel(img, mirror_x, y, left);
        }
    }
    return true;
}

bool transform_flip_vertical(Image *img) {
    if (!img_is_valid(img)) {
        return false;
    }

    for (uint32_t y = 0; y < img->height / 2U; y++) {
        uint32_t mirror_y = img->height - 1U - y;
        for (uint32_t x = 0; x < img->width; x++) {
            Pixel top = {0, 0, 0};
            Pixel bottom = {0, 0, 0};
            img_get_pixel(img, x, y, &top);
            img_get_pixel(img, x, mirror_y, &bottom);
            img_set_pixel(img, x, y, bottom);
            img_set_pixel(img, x, mirror_y, top);
        }
    }
    return true;
}

bool transform_rotate_90_cw(Image *img) {
    if (!img_is_valid(img)) {
        return false;
    }

    Image rotated;
    img_init_empty(&rotated);
    if (!img_allocate(&rotated, img->height, img->width, img->format)) {
        return false;
    }

    for (uint32_t y = 0; y < img->height; y++) {
        for (uint32_t x = 0; x < img->width; x++) {
            Pixel px = {0, 0, 0};
            img_get_pixel(img, x, y, &px);
            uint32_t new_x = img->height - 1U - y;
            uint32_t new_y = x;
            img_set_pixel(&rotated, new_x, new_y, px);
        }
    }

    free(img->pixels);
    img->pixels = rotated.pixels;
    img->width = rotated.width;
    img->height = rotated.height;
    return true;
}

bool transform_rotate_180(Image *img) {
    if (!img_is_valid(img)) {
        return false;
    }

    Image rotated;
    img_init_empty(&rotated);
    if (!img_allocate(&rotated, img->width, img->height, img->format)) {
        return false;
    }

    for (uint32_t y = 0; y < img->height; y++) {
        for (uint32_t x = 0; x < img->width; x++) {
            Pixel px = {0, 0, 0};
            img_get_pixel(img, x, y, &px);
            img_set_pixel(&rotated, img->width - 1U - x, img->height - 1U - y, px);
        }
    }

    free(img->pixels);
    img->pixels = rotated.pixels;
    return true;
}

bool transform_rotate_270_cw(Image *img) {
    if (!img_is_valid(img)) {
        return false;
    }

    Image rotated;
    img_init_empty(&rotated);
    if (!img_allocate(&rotated, img->height, img->width, img->format)) {
        return false;
    }

    for (uint32_t y = 0; y < img->height; y++) {
        for (uint32_t x = 0; x < img->width; x++) {
            Pixel px = {0, 0, 0};
            img_get_pixel(img, x, y, &px);
            uint32_t new_x = y;
            uint32_t new_y = img->width - 1U - x;
            img_set_pixel(&rotated, new_x, new_y, px);
        }
    }

    free(img->pixels);
    img->pixels = rotated.pixels;
    img->width = rotated.width;
    img->height = rotated.height;
    return true;
}
