#ifndef PIXELLAB_PPM_H
#define PIXELLAB_PPM_H

#include "image.h"

#include <stdbool.h>

bool ppm_load(const char *path, Image *out_img, char *err_buf, size_t err_size);
bool ppm_save(const char *path, const Image *img, char *err_buf, size_t err_size);

#endif /* PIXELLAB_PPM_H */
