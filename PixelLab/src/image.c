#include "image.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

void img_init_empty(Image *img) {
    if (img == NULL) {
        return;
    }
    img->width = 0;
    img->height = 0;
    img->format = IMG_FMT_NONE;
    img->pixels = NULL;
}

bool img_allocate(Image *img, uint32_t width, uint32_t height, ImageFormat format) {
    if (img == NULL || width == 0 || height == 0) {
        return false;
    }
    if (width > PIXELLAB_MAX_DIM || height > PIXELLAB_MAX_DIM) {
        return false;
    }

    size_t w = (size_t)width;
    size_t h = (size_t)height;
    if (w > SIZE_MAX / h) {
        return false;
    }
    size_t count = w * h;
    if (count > SIZE_MAX / sizeof(Pixel)) {
        return false;
    }

    Pixel *buf = (Pixel *)calloc(count, sizeof(Pixel));
    if (buf == NULL) {
        return false;
    }

    img_free(img);
    img->width = width;
    img->height = height;
    img->format = format;
    img->pixels = buf;
    return true;
}

bool img_clone(const Image *src, Image *dst) {
    if (!img_is_valid(src) || dst == NULL) {
        return false;
    }

    Image copy;
    img_init_empty(&copy);
    if (!img_allocate(&copy, src->width, src->height, src->format)) {
        return false;
    }

    size_t bytes = img_buffer_bytes(src);
    memcpy(copy.pixels, src->pixels, bytes);

    img_free(dst);
    *dst = copy;
    return true;
}

void img_free(Image *img) {
    if (img == NULL) {
        return;
    }
    free(img->pixels);
    img->pixels = NULL;
    img->width = 0;
    img->height = 0;
    img->format = IMG_FMT_NONE;
}

bool img_is_valid(const Image *img) {
    return img != NULL && img->width > 0 && img->height > 0 && img->pixels != NULL;
}

bool img_get_pixel(const Image *img, uint32_t x, uint32_t y, Pixel *out) {
    if (!img_is_valid(img) || out == NULL) {
        return false;
    }
    if (x >= img->width || y >= img->height) {
        return false;
    }
    size_t idx = (size_t)y * (size_t)img->width + (size_t)x;
    *out = img->pixels[idx];
    return true;
}

bool img_set_pixel(Image *img, uint32_t x, uint32_t y, Pixel px) {
    if (!img_is_valid(img)) {
        return false;
    }
    if (x >= img->width || y >= img->height) {
        return false;
    }
    size_t idx = (size_t)y * (size_t)img->width + (size_t)x;
    img->pixels[idx] = px;
    return true;
}

size_t img_pixel_count(const Image *img) {
    if (!img_is_valid(img)) {
        return 0;
    }
    return (size_t)img->width * (size_t)img->height;
}

size_t img_buffer_bytes(const Image *img) {
    return img_pixel_count(img) * sizeof(Pixel);
}

const char *img_format_name(ImageFormat format) {
    switch (format) {
        case IMG_FMT_PPM_P6:
            return "PPM P6 (Binary RGB)";
        case IMG_FMT_BMP_24:
            return "BMP (24-bit Uncompressed)";
        default:
            return "None";
    }
}
