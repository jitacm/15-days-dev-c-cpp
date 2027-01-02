#ifndef PIXELLAB_TRANSFORM_H
#define PIXELLAB_TRANSFORM_H

#include "image.h"

#include <stdbool.h>

bool transform_flip_horizontal(Image *img);
bool transform_flip_vertical(Image *img);
bool transform_rotate_90_cw(Image *img);
bool transform_rotate_180(Image *img);
bool transform_rotate_270_cw(Image *img);

#endif /* PIXELLAB_TRANSFORM_H */
