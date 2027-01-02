#include "bmp.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint16_t read_u16_le(const uint8_t *p) {
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

static uint32_t read_u32_le(const uint8_t *p) {
    return (uint32_t)p[0] |
           ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}

static int32_t read_i32_le(const uint8_t *p) {
    uint32_t u = read_u32_le(p);
    int32_t s = 0;
    memcpy(&s, &u, sizeof(s));
    return s;
}

static void write_u16_le(uint8_t *p, uint16_t val) {
    p[0] = (uint8_t)(val & 0xFFU);
    p[1] = (uint8_t)((val >> 8) & 0xFFU);
}

static void write_u32_le(uint8_t *p, uint32_t val) {
    p[0] = (uint8_t)(val & 0xFFU);
    p[1] = (uint8_t)((val >> 8) & 0xFFU);
    p[2] = (uint8_t)((val >> 16) & 0xFFU);
    p[3] = (uint8_t)((val >> 24) & 0xFFU);
}

static void set_err(char *err_buf, size_t err_size, const char *msg) {
    if (err_buf != NULL && err_size > 0) {
        snprintf(err_buf, err_size, "%s", msg);
    }
}

bool bmp_load(const char *path, Image *out_img, char *err_buf, size_t err_size) {
    if (path == NULL || out_img == NULL) {
        set_err(err_buf, err_size, "Invalid arguments to bmp_load.");
        return false;
    }

    FILE *fp = fopen(path, "rb");
    if (fp == NULL) {
        set_err(err_buf, err_size, "Unable to open BMP file for reading.");
        return false;
    }

    uint8_t header[54];
    if (fread(header, 1, 54, fp) != 54) {
        fclose(fp);
        set_err(err_buf, err_size, "Truncated or invalid BMP header.");
        return false;
    }

    if (header[0] != 'B' || header[1] != 'M') {
        fclose(fp);
        set_err(err_buf, err_size, "Invalid BMP signature (expected 'BM').");
        return false;
    }

    uint32_t pixel_offset = read_u32_le(header + 10);
    uint32_t dib_size = read_u32_le(header + 14);
    int32_t raw_width = read_i32_le(header + 18);
    int32_t raw_height = read_i32_le(header + 22);
    uint16_t planes = read_u16_le(header + 26);
    uint16_t bpp = read_u16_le(header + 28);
    uint32_t compression = read_u32_le(header + 30);

    if (dib_size < 40 || pixel_offset < 54) {
        fclose(fp);
        set_err(err_buf, err_size, "Unsupported BMP DIB header size or pixel offset.");
        return false;
    }
    if (planes != 1 || bpp != 24 || compression != 0) {
        fclose(fp);
        set_err(err_buf, err_size, "Only uncompressed 24-bit RGB BMP files are supported.");
        return false;
    }
    if (raw_width <= 0 || raw_height == 0 || raw_height == INT32_MIN) {
        fclose(fp);
        set_err(err_buf, err_size, "Invalid BMP image dimensions.");
        return false;
    }

    bool top_down = (raw_height < 0);
    uint32_t width = (uint32_t)raw_width;
    uint32_t height = top_down ? (uint32_t)(-raw_height) : (uint32_t)raw_height;

    if (width > PIXELLAB_MAX_DIM || height > PIXELLAB_MAX_DIM) {
        fclose(fp);
        set_err(err_buf, err_size, "BMP dimensions exceed maximum supported size.");
        return false;
    }

    if (fseek(fp, (long)pixel_offset, SEEK_SET) != 0) {
        fclose(fp);
        set_err(err_buf, err_size, "Failed seeking to BMP pixel data.");
        return false;
    }

    size_t row_data_bytes = (size_t)width * 3U;
    size_t row_stride = ((row_data_bytes + 3U) / 4U) * 4U;

    uint8_t *row_buf = (uint8_t *)malloc(row_stride);
    if (row_buf == NULL) {
        fclose(fp);
        set_err(err_buf, err_size, "Out of memory allocating BMP row buffer.");
        return false;
    }

    Image loaded;
    img_init_empty(&loaded);
    if (!img_allocate(&loaded, width, height, IMG_FMT_BMP_24)) {
        free(row_buf);
        fclose(fp);
        set_err(err_buf, err_size, "Failed allocating image pixel buffer.");
        return false;
    }

    for (uint32_t file_row = 0; file_row < height; file_row++) {
        if (fread(row_buf, 1, row_stride, fp) != row_stride) {
            img_free(&loaded);
            free(row_buf);
            fclose(fp);
            set_err(err_buf, err_size, "Unexpected end of BMP pixel data (truncated file).");
            return false;
        }

        uint32_t dst_y = top_down ? file_row : (height - 1U - file_row);
        for (uint32_t x = 0; x < width; x++) {
            size_t bgr_idx = (size_t)x * 3U;
            Pixel px;
            px.b = row_buf[bgr_idx];
            px.g = row_buf[bgr_idx + 1U];
            px.r = row_buf[bgr_idx + 2U];
            img_set_pixel(&loaded, x, dst_y, px);
        }
    }

    free(row_buf);
    fclose(fp);

    img_free(out_img);
    *out_img = loaded;
    return true;
}

bool bmp_save(const char *path, const Image *img, char *err_buf, size_t err_size) {
    if (path == NULL || !img_is_valid(img)) {
        set_err(err_buf, err_size, "Invalid image or destination path for BMP export.");
        return false;
    }

    size_t row_data_bytes = (size_t)img->width * 3U;
    size_t row_stride = ((row_data_bytes + 3U) / 4U) * 4U;
    if (row_stride > UINT32_MAX / img->height) {
        set_err(err_buf, err_size, "Image too large for 32-bit BMP file header.");
        return false;
    }
    uint32_t pixel_array_size = (uint32_t)(row_stride * (size_t)img->height);
    if (pixel_array_size > UINT32_MAX - 54U) {
        set_err(err_buf, err_size, "BMP file size exceeds 32-bit header capacity.");
        return false;
    }
    uint32_t file_size = 54U + pixel_array_size;

    uint8_t header[54];
    memset(header, 0, sizeof(header));
    header[0] = 'B';
    header[1] = 'M';
    write_u32_le(header + 2, file_size);
    write_u32_le(header + 10, 54U);
    write_u32_le(header + 14, 40U);
    write_u32_le(header + 18, img->width);
    write_u32_le(header + 22, img->height);
    write_u16_le(header + 26, 1U);
    write_u16_le(header + 28, 24U);
    write_u32_le(header + 30, 0U);
    write_u32_le(header + 34, pixel_array_size);

    uint8_t *row_buf = (uint8_t *)calloc(row_stride, 1);
    if (row_buf == NULL) {
        set_err(err_buf, err_size, "Out of memory allocating BMP output row buffer.");
        return false;
    }

    FILE *fp = fopen(path, "wb");
    if (fp == NULL) {
        free(row_buf);
        set_err(err_buf, err_size, "Unable to open destination BMP file for writing.");
        return false;
    }

    if (fwrite(header, 1, 54, fp) != 54) {
        fclose(fp);
        free(row_buf);
        remove(path);
        set_err(err_buf, err_size, "Failed writing BMP header.");
        return false;
    }

    for (uint32_t file_row = 0; file_row < img->height; file_row++) {
        uint32_t src_y = img->height - 1U - file_row;
        memset(row_buf, 0, row_stride);
        for (uint32_t x = 0; x < img->width; x++) {
            Pixel px = {0, 0, 0};
            img_get_pixel(img, x, src_y, &px);
            size_t bgr_idx = (size_t)x * 3U;
            row_buf[bgr_idx] = px.b;
            row_buf[bgr_idx + 1U] = px.g;
            row_buf[bgr_idx + 2U] = px.r;
        }
        if (fwrite(row_buf, 1, row_stride, fp) != row_stride) {
            fclose(fp);
            free(row_buf);
            remove(path);
            set_err(err_buf, err_size, "Failed writing BMP pixel row.");
            return false;
        }
    }

    free(row_buf);
    if (fclose(fp) != 0) {
        remove(path);
        set_err(err_buf, err_size, "Failed finalizing BMP file on disk.");
        return false;
    }

    return true;
}
