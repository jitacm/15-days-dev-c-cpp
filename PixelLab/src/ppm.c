#include "ppm.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void set_err(char *err_buf, size_t err_size, const char *msg) {
    if (err_buf != NULL && err_size > 0) {
        snprintf(err_buf, err_size, "%s", msg);
    }
}

static bool read_ppm_token(FILE *fp, char *buf, size_t buf_size) {
    int ch = fgetc(fp);
    while (ch != EOF) {
        if (isspace((unsigned char)ch)) {
            ch = fgetc(fp);
            continue;
        }
        if (ch == '#') {
            while (ch != EOF && ch != '\n') {
                ch = fgetc(fp);
            }
            continue;
        }
        break;
    }

    if (ch == EOF) {
        return false;
    }

    size_t len = 0;
    while (ch != EOF && !isspace((unsigned char)ch) && ch != '#') {
        if (len + 1U >= buf_size) {
            return false;
        }
        buf[len++] = (char)ch;
        ch = fgetc(fp);
    }
    buf[len] = '\0';

    if (ch == '#') {
        ungetc(ch, fp);
    } else if (ch == '\r') {
        int next_ch = fgetc(fp);
        if (next_ch != '\n' && next_ch != EOF) {
            ungetc(next_ch, fp);
        }
    }

    return len > 0;
}
static bool parse_u32_token(const char *tok, uint32_t *out_val) {
    if (tok == NULL || tok[0] == '\0' || tok[0] == '-') {
        return false;
    }
    char *endptr = NULL;
    errno = 0;
    unsigned long v = strtoul(tok, &endptr, 10);
    if (errno == ERANGE || endptr == tok || *endptr != '\0' || v > UINT32_MAX) {
        return false;
    }
    *out_val = (uint32_t)v;
    return true;
}

bool ppm_load(const char *path, Image *out_img, char *err_buf, size_t err_size) {
    if (path == NULL || out_img == NULL) {
        set_err(err_buf, err_size, "Invalid arguments to ppm_load.");
        return false;
    }

    FILE *fp = fopen(path, "rb");
    if (fp == NULL) {
        set_err(err_buf, err_size, "Unable to open PPM file for reading.");
        return false;
    }

    char magic[16] = {0};
    char w_tok[32] = {0};
    char h_tok[32] = {0};
    char max_tok[32] = {0};

    if (!read_ppm_token(fp, magic, sizeof(magic)) || strcmp(magic, "P6") != 0) {
        fclose(fp);
        set_err(err_buf, err_size, "Invalid PPM header: expected 'P6' binary magic.");
        return false;
    }

    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t maxval = 0;
    if (!read_ppm_token(fp, w_tok, sizeof(w_tok)) ||
        !read_ppm_token(fp, h_tok, sizeof(h_tok)) ||
        !read_ppm_token(fp, max_tok, sizeof(max_tok)) ||
        !parse_u32_token(w_tok, &width) ||
        !parse_u32_token(h_tok, &height) ||
        !parse_u32_token(max_tok, &maxval)) {
        fclose(fp);
        set_err(err_buf, err_size, "Malformed PPM dimensions or max color value.");
        return false;
    }

    if (width == 0 || height == 0 || width > PIXELLAB_MAX_DIM || height > PIXELLAB_MAX_DIM) {
        fclose(fp);
        set_err(err_buf, err_size, "PPM dimensions are out of supported bounds.");
        return false;
    }
    if (maxval != 255U) {
        fclose(fp);
        set_err(err_buf, err_size, "Only PPM P6 images with max color value 255 are supported.");
        return false;
    }

    Image loaded;
    img_init_empty(&loaded);
    if (!img_allocate(&loaded, width, height, IMG_FMT_PPM_P6)) {
        fclose(fp);
        set_err(err_buf, err_size, "Failed allocating pixel buffer for PPM image.");
        return false;
    }

    size_t count = img_pixel_count(&loaded);
    if (count > SIZE_MAX / 3U) {
        img_free(&loaded);
        fclose(fp);
        set_err(err_buf, err_size, "PPM byte count overflow.");
        return false;
    }
    size_t raw_bytes = count * 3U;
    uint8_t *raw = (uint8_t *)malloc(raw_bytes);
    if (raw == NULL) {
        img_free(&loaded);
        fclose(fp);
        set_err(err_buf, err_size, "Out of memory reading PPM pixel stream.");
        return false;
    }

    if (fread(raw, 1, raw_bytes, fp) != raw_bytes) {
        free(raw);
        img_free(&loaded);
        fclose(fp);
        set_err(err_buf, err_size, "Truncated PPM pixel payload.");
        return false;
    }

    for (size_t i = 0; i < count; i++) {
        loaded.pixels[i].r = raw[i * 3U];
        loaded.pixels[i].g = raw[i * 3U + 1U];
        loaded.pixels[i].b = raw[i * 3U + 2U];
    }

    free(raw);
    fclose(fp);

    img_free(out_img);
    *out_img = loaded;
    return true;
}

bool ppm_save(const char *path, const Image *img, char *err_buf, size_t err_size) {
    if (path == NULL || !img_is_valid(img)) {
        set_err(err_buf, err_size, "Invalid image or path for PPM export.");
        return false;
    }

    size_t count = img_pixel_count(img);
    if (count > SIZE_MAX / 3U) {
        set_err(err_buf, err_size, "Image size overflow during PPM export.");
        return false;
    }
    size_t raw_bytes = count * 3U;
    uint8_t *raw = (uint8_t *)malloc(raw_bytes);
    if (raw == NULL) {
        set_err(err_buf, err_size, "Out of memory preparing PPM output buffer.");
        return false;
    }

    for (size_t i = 0; i < count; i++) {
        raw[i * 3U] = img->pixels[i].r;
        raw[i * 3U + 1U] = img->pixels[i].g;
        raw[i * 3U + 2U] = img->pixels[i].b;
    }

    FILE *fp = fopen(path, "wb");
    if (fp == NULL) {
        free(raw);
        set_err(err_buf, err_size, "Unable to open destination PPM file for writing.");
        return false;
    }

    if (fprintf(fp, "P6\n%lu %lu\n255\n",
                (unsigned long)img->width,
                (unsigned long)img->height) < 0) {
        fclose(fp);
        free(raw);
        remove(path);
        set_err(err_buf, err_size, "Failed writing PPM header.");
        return false;
    }

    if (fwrite(raw, 1, raw_bytes, fp) != raw_bytes) {
        fclose(fp);
        free(raw);
        remove(path);
        set_err(err_buf, err_size, "Failed writing PPM pixel data.");
        return false;
    }

    free(raw);
    if (fclose(fp) != 0) {
        remove(path);
        set_err(err_buf, err_size, "Failed finalizing PPM file on disk.");
        return false;
    }

    return true;
}
