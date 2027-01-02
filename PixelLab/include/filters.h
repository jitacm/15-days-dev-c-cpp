#ifndef PIXELLAB_FILTERS_H
#define PIXELLAB_FILTERS_H

#include "image.h"

#include <stdbool.h>

bool filter_grayscale(Image *img);
bool filter_negative(Image *img);
bool filter_brightness(Image *img, int delta);
bool filter_box_blur(Image *img);
bool filter_sepia(Image *img);
bool filter_threshold(Image *img, int threshold);
bool filter_contrast(Image *img, int percent);
#endif /* PIXELLAB_FILTERS_H */
