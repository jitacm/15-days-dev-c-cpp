#ifndef PIXELLAB_IMAGE_H
#define PIXELLAB_IMAGE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define PIXELLAB_MAX_DIM 16384U

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} Pixel;

typedef enum {
    IMG_FMT_NONE = 0,
    IMG_FMT_PPM_P6 = 1,
    IMG_FMT_BMP_24 = 2
} ImageFormat;

typedef struct {
    uint32_t width;
    uint32_t height;
    ImageFormat format;
    Pixel *pixels;
} Image;

void img_init_empty(Image *img);
bool img_allocate(Image *img, uint32_t width, uint32_t height, ImageFormat format);
bool img_clone(const Image *src, Image *dst);
void img_free(Image *img);

bool img_is_valid(const Image *img);
bool img_get_pixel(const Image *img, uint32_t x, uint32_t y, Pixel *out);
bool img_set_pixel(Image *img, uint32_t x, uint32_t y, Pixel px);
size_t img_pixel_count(const Image *img);
size_t img_buffer_bytes(const Image *img);
const char *img_format_name(ImageFormat format);

#endif /* PIXELLAB_IMAGE_H */
