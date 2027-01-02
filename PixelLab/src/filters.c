#include "filters.h"

#include <stdlib.h>

static uint8_t clamp_channel(int value) {
    if (value < 0) {
        return 0U;
    }
    if (value > 255) {
        return 255U;
    }
    return (uint8_t)value;
}

bool filter_grayscale(Image *img) {
    if (!img_is_valid(img)) {
        return false;
    }

    size_t count = img_pixel_count(img);
    for (size_t i = 0; i < count; i++) {
        Pixel px = img->pixels[i];
        double lum = 0.299 * (double)px.r + 0.587 * (double)px.g + 0.114 * (double)px.b;
        uint8_t gray = clamp_channel((int)(lum + 0.5));
        img->pixels[i].r = gray;
        img->pixels[i].g = gray;
        img->pixels[i].b = gray;
    }
    return true;
}

bool filter_negative(Image *img) {
    if (!img_is_valid(img)) {
        return false;
    }

    size_t count = img_pixel_count(img);
    for (size_t i = 0; i < count; i++) {
        img->pixels[i].r = (uint8_t)(255U - img->pixels[i].r);
        img->pixels[i].g = (uint8_t)(255U - img->pixels[i].g);
        img->pixels[i].b = (uint8_t)(255U - img->pixels[i].b);
    }
    return true;
}

bool filter_brightness(Image *img, int delta) {
    if (!img_is_valid(img)) {
        return false;
    }

    size_t count = img_pixel_count(img);
    for (size_t i = 0; i < count; i++) {
        img->pixels[i].r = clamp_channel((int)img->pixels[i].r + delta);
        img->pixels[i].g = clamp_channel((int)img->pixels[i].g + delta);
        img->pixels[i].b = clamp_channel((int)img->pixels[i].b + delta);
    }
    return true;
}

bool filter_box_blur(Image *img) {
    if (!img_is_valid(img)) {
        return false;
    }

    Image blurred;
    img_init_empty(&blurred);
    if (!img_allocate(&blurred, img->width, img->height, img->format)) {
        return false;
    }

    /* Border pixels average only valid in-bounds neighbors to preserve brightness. */
    for (uint32_t y = 0; y < img->height; y++) {
        for (uint32_t x = 0; x < img->width; x++) {
            uint32_t sum_r = 0;
            uint32_t sum_g = 0;
            uint32_t sum_b = 0;
            uint32_t neighbors = 0;

            for (int dy = -1; dy <= 1; dy++) {
                int64_t ny = (int64_t)y + (int64_t)dy;
                if (ny < 0 || ny >= (int64_t)img->height) {
                    continue;
                }
                for (int dx = -1; dx <= 1; dx++) {
                    int64_t nx = (int64_t)x + (int64_t)dx;
                    if (nx < 0 || nx >= (int64_t)img->width) {
                        continue;
                    }
                    Pixel sample = {0, 0, 0};
                    img_get_pixel(img, (uint32_t)nx, (uint32_t)ny, &sample);
                    sum_r += sample.r;
                    sum_g += sample.g;
                    sum_b += sample.b;
                    neighbors++;
                }
            }

            Pixel out_px;
            out_px.r = (uint8_t)((sum_r + neighbors / 2U) / neighbors);
            out_px.g = (uint8_t)((sum_g + neighbors / 2U) / neighbors);
            out_px.b = (uint8_t)((sum_b + neighbors / 2U) / neighbors);
            img_set_pixel(&blurred, x, y, out_px);
        }
    }

    free(img->pixels);
    img->pixels = blurred.pixels;
    return true;
}

bool filter_sepia(Image *img) {
    if (!img_is_valid(img)) {
        return false;
    }

    size_t count = img_pixel_count(img);
    for (size_t i = 0; i < count; i++) {
        Pixel px = img->pixels[i];
        double tr = 0.393 * (double)px.r + 0.769 * (double)px.g + 0.189 * (double)px.b;
        double tg = 0.349 * (double)px.r + 0.686 * (double)px.g + 0.168 * (double)px.b;
        double tb = 0.272 * (double)px.r + 0.534 * (double)px.g + 0.131 * (double)px.b;
        img->pixels[i].r = clamp_channel((int)(tr + 0.5));
        img->pixels[i].g = clamp_channel((int)(tg + 0.5));
        img->pixels[i].b = clamp_channel((int)(tb + 0.5));
    }
    return true;
}

bool filter_threshold(Image *img, int threshold) {
    if (!img_is_valid(img) || threshold < 0 || threshold > 255) {
        return false;
    }

    size_t count = img_pixel_count(img);
    for (size_t i = 0; i < count; i++) {
        Pixel px = img->pixels[i];
        double lum = 0.299 * (double)px.r + 0.587 * (double)px.g + 0.114 * (double)px.b;
        uint8_t value = ((int)(lum + 0.5) >= threshold) ? 255U : 0U;
        img->pixels[i].r = value;
        img->pixels[i].g = value;
        img->pixels[i].b = value;
    }
    return true;
}

static uint8_t contrast_channel(uint8_t channel, double factor) {
    double value = ((double)channel - 128.0) * factor + 128.0;
    if (value < 0.0) {
        return 0U;
    }
    if (value > 255.0) {
        return 255U;
    }
    return (uint8_t)(value + 0.5);
}

bool filter_contrast(Image *img, int percent) {
    if (!img_is_valid(img) || percent < -100 || percent > 100) {
        return false;
    }

    double factor = 1.0 + (double)percent / 100.0;
    size_t count = img_pixel_count(img);
    for (size_t i = 0; i < count; i++) {
        img->pixels[i].r = contrast_channel(img->pixels[i].r, factor);
        img->pixels[i].g = contrast_channel(img->pixels[i].g, factor);
        img->pixels[i].b = contrast_channel(img->pixels[i].b, factor);
    }
    return true;
}
