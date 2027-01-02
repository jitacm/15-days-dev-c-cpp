#ifndef PIXELLAB_BMP_H
#define PIXELLAB_BMP_H

#include "image.h"

#include <stdbool.h>

bool bmp_load(const char *path, Image *out_img, char *err_buf, size_t err_size);
bool bmp_save(const char *path, const Image *img, char *err_buf, size_t err_size);

#endif /* PIXELLAB_BMP_H */
