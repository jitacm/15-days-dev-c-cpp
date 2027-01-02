#include "bmp.h"
#include "filters.h"
#include "image.h"
#include "ppm.h"
#include "transform.h"

#include <stdio.h>
#include <stdlib.h>

static int tests_run = 0;
static int tests_passed = 0;

#define ASSERT_TRUE(cond, msg)                                                      \
    do {                                                                            \
        if (!(cond)) {                                                              \
            fprintf(stderr, "  [FAIL] %s (line %d)\n", (msg), __LINE__);           \
            return false;                                                           \
        }                                                                           \
    } while (0)

#define RUN_TEST(fn)                                                                \
    do {                                                                            \
        tests_run++;                                                                \
        printf("Running %-40s ... ", #fn);                                          \
        if (fn()) {                                                                 \
            tests_passed++;                                                         \
            printf("PASS\n");                                                       \
        } else {                                                                    \
            printf("FAIL\n");                                                       \
        }                                                                           \
    } while (0)

static bool test_bmp_loading(void) {
    Image img;
    img_init_empty(&img);
    char err[256] = {0};

    /* data/landscape.bmp is 165x110 (requires 1 byte of BMP row padding) */
    ASSERT_TRUE(bmp_load("data/landscape.bmp", &img, err, sizeof(err)), err);
    ASSERT_TRUE(img.width == 165 && img.height == 110, "dimensions 165x110");
    ASSERT_TRUE(img.format == IMG_FMT_BMP_24, "format BMP 24-bit");
    ASSERT_TRUE(img_pixel_count(&img) == 165U * 110U, "pixel count matches");

    img_free(&img);
    return true;
}

static bool test_ppm_loading(void) {
    Image img;
    img_init_empty(&img);
    char err[256] = {0};

    ASSERT_TRUE(ppm_load("data/color_grid.ppm", &img, err, sizeof(err)), err);
    ASSERT_TRUE(img.width == 128 && img.height == 96, "dimensions 128x96");
    ASSERT_TRUE(img.format == IMG_FMT_PPM_P6, "format PPM P6");

    img_free(&img);
    return true;
}

static bool test_grayscale_conversion(void) {
    Image img;
    img_init_empty(&img);
    ASSERT_TRUE(img_allocate(&img, 2, 1, IMG_FMT_PPM_P6), "alloc");
    ASSERT_TRUE(img_set_pixel(&img, 0, 0, (Pixel){100, 150, 200}), "set px0");
    ASSERT_TRUE(img_set_pixel(&img, 1, 0, (Pixel){255, 0, 0}), "set px1");

    ASSERT_TRUE(filter_grayscale(&img), "grayscale");
    Pixel p0 = {0, 0, 0};
    Pixel p1 = {0, 0, 0};
    ASSERT_TRUE(img_get_pixel(&img, 0, 0, &p0), "get p0");
    ASSERT_TRUE(img_get_pixel(&img, 1, 0, &p1), "get p1");

    /* 0.299*100 + 0.587*150 + 0.114*200 = 29.9 + 88.05 + 22.8 = 140.75 -> 141 */
    ASSERT_TRUE(p0.r == 141 && p0.g == 141 && p0.b == 141, "luminance rounded to 141");
    /* 0.299*255 = 76.245 -> 76 */
    ASSERT_TRUE(p1.r == 76 && p1.g == 76 && p1.b == 76, "pure red luminance 76");

    img_free(&img);
    return true;
}

static bool test_negative_transformation(void) {
    Image img;
    img_init_empty(&img);
    ASSERT_TRUE(img_allocate(&img, 1, 1, IMG_FMT_PPM_P6), "alloc");
    ASSERT_TRUE(img_set_pixel(&img, 0, 0, (Pixel){10, 128, 255}), "set");
    ASSERT_TRUE(filter_negative(&img), "negative");

    Pixel out = {0, 0, 0};
    ASSERT_TRUE(img_get_pixel(&img, 0, 0, &out), "get");
    ASSERT_TRUE(out.r == 245 && out.g == 127 && out.b == 0, "negative values exact");

    img_free(&img);
    return true;
}

static bool test_brightness_clamping(void) {
    Image img;
    img_init_empty(&img);
    ASSERT_TRUE(img_allocate(&img, 2, 1, IMG_FMT_PPM_P6), "alloc");
    ASSERT_TRUE(img_set_pixel(&img, 0, 0, (Pixel){240, 20, 100}), "set 0");
    ASSERT_TRUE(img_set_pixel(&img, 1, 0, (Pixel){10, 250, 120}), "set 1");

    ASSERT_TRUE(filter_brightness(&img, 50), "brighten +50");
    Pixel p0 = {0, 0, 0};
    ASSERT_TRUE(img_get_pixel(&img, 0, 0, &p0), "get p0");
    ASSERT_TRUE(p0.r == 255 && p0.g == 70 && p0.b == 150, "clamped at 255");

    ASSERT_TRUE(filter_brightness(&img, -200), "darken -200");
    Pixel p1 = {0, 0, 0};
    ASSERT_TRUE(img_get_pixel(&img, 1, 0, &p1), "get p1");
    ASSERT_TRUE(p1.r == 0 && p1.g == 55 && p1.b == 0, "clamped at 0 after prior +50 clamp");

    img_free(&img);
    return true;
}

static bool test_horizontal_flipping(void) {
    Image img;
    img_init_empty(&img);
    ASSERT_TRUE(img_allocate(&img, 3, 2, IMG_FMT_PPM_P6), "alloc");
    img_set_pixel(&img, 0, 0, (Pixel){1, 0, 0});
    img_set_pixel(&img, 1, 0, (Pixel){2, 0, 0});
    img_set_pixel(&img, 2, 0, (Pixel){3, 0, 0});

    ASSERT_TRUE(transform_flip_horizontal(&img), "flip H");
    Pixel p0 = {0, 0, 0}, p1 = {0, 0, 0}, p2 = {0, 0, 0};
    img_get_pixel(&img, 0, 0, &p0);
    img_get_pixel(&img, 1, 0, &p1);
    img_get_pixel(&img, 2, 0, &p2);
    ASSERT_TRUE(p0.r == 3 && p1.r == 2 && p2.r == 1, "row reversed");

    img_free(&img);
    return true;
}

static bool test_non_square_image_rotation(void) {
    Image img;
    img_init_empty(&img);
    ASSERT_TRUE(img_allocate(&img, 3, 2, IMG_FMT_PPM_P6), "alloc 3x2");
    /* Put marker at top-left (0,0) and bottom-right (2,1) */
    img_set_pixel(&img, 0, 0, (Pixel){11, 22, 33});
    img_set_pixel(&img, 2, 1, (Pixel){44, 55, 66});

    ASSERT_TRUE(transform_rotate_90_cw(&img), "rotate 90 cw");
    ASSERT_TRUE(img.width == 2 && img.height == 3, "dimensions swapped to 2x3");

    Pixel topRight = {0, 0, 0}, botLeft = {0, 0, 0};
    img_get_pixel(&img, 1, 0, &topRight);
    img_get_pixel(&img, 0, 2, &botLeft);
    ASSERT_TRUE(topRight.r == 11 && topRight.g == 22 && topRight.b == 33, "(0,0) moved to (1,0)");
    ASSERT_TRUE(botLeft.r == 44 && botLeft.g == 55 && botLeft.b == 66, "(2,1) moved to (0,2)");

    ASSERT_TRUE(transform_rotate_270_cw(&img), "rotate 270 cw restores 3x2");
    ASSERT_TRUE(img.width == 3 && img.height == 2, "restored 3x2");

    Pixel origTL = {0, 0, 0};
    img_get_pixel(&img, 0, 0, &origTL);
    ASSERT_TRUE(origTL.r == 11 && origTL.g == 22 && origTL.b == 33, "original (0,0) restored");

    img_free(&img);
    return true;
}

static bool test_blur_filtering(void) {
    Image img;
    img_init_empty(&img);
    ASSERT_TRUE(img_allocate(&img, 3, 3, IMG_FMT_PPM_P6), "alloc 3x3");
    /* Center pixel 90, all 8 surrounding pixels 0 -> average = 90 / 9 = 10 */
    img_set_pixel(&img, 1, 1, (Pixel){90, 180, 27});

    ASSERT_TRUE(filter_box_blur(&img), "box blur");
    Pixel center = {0, 0, 0};
    Pixel corner = {0, 0, 0};
    img_get_pixel(&img, 1, 1, &center);
    img_get_pixel(&img, 0, 0, &corner);
    ASSERT_TRUE(center.r == 10 && center.g == 20 && center.b == 3, "center 3x3 average exact");
    /* Corner (0,0) has 4 valid neighbors: (0,0),(1,0),(0,1),(1,1) -> 90/4 = 22.5 -> 23 */
    ASSERT_TRUE(corner.r == 23 && corner.g == 45 && corner.b == 7, "corner neighbor clamping exact");

    img_free(&img);
    return true;
}

static bool test_malformed_image_rejection(void) {
    const char *bad_bmp = "output/test_bad.bmp";
    const char *bad_ppm = "output/test_bad.ppm";

    FILE *fb = fopen(bad_bmp, "wb");
    ASSERT_TRUE(fb != NULL, "create bad bmp");
    fwrite("NOT_A_BMP", 1, 9, fb);
    fclose(fb);

    FILE *fp = fopen(bad_ppm, "wb");
    ASSERT_TRUE(fp != NULL, "create bad ppm");
    fprintf(fp, "P3\n2 2\n255\n0 0 0\n");
    fclose(fp);

    Image img;
    img_init_empty(&img);
    char err[256] = {0};

    ASSERT_TRUE(!bmp_load(bad_bmp, &img, err, sizeof(err)), "malformed BMP rejected");
    ASSERT_TRUE(!ppm_load(bad_ppm, &img, err, sizeof(err)), "non-P6 PPM rejected");

    remove(bad_bmp);
    remove(bad_ppm);
    img_free(&img);
    return true;
}

static bool test_save_and_reload_pixel_comparison(void) {
    /* Load 5-pixel-wide BMP (width 5 => 15 bytes + 1 padding byte) and round-trip through PPM and BMP */
    Image src;
    img_init_empty(&src);
    ASSERT_TRUE(img_allocate(&src, 5, 3, IMG_FMT_BMP_24), "alloc 5x3");
    for (uint32_t y = 0; y < src.height; y++) {
        for (uint32_t x = 0; x < src.width; x++) {
            Pixel px = {(uint8_t)(x * 40U + 10U), (uint8_t)(y * 70U + 20U), (uint8_t)((x + y) * 30U)};
            img_set_pixel(&src, x, y, px);
        }
    }

    char err[256] = {0};
    const char *bmp_out = "output/test_rt.bmp";
    const char *ppm_out = "output/test_rt.ppm";
    ASSERT_TRUE(bmp_save(bmp_out, &src, err, sizeof(err)), err);
    ASSERT_TRUE(ppm_save(ppm_out, &src, err, sizeof(err)), err);

    Image reloaded_bmp;
    Image reloaded_ppm;
    img_init_empty(&reloaded_bmp);
    img_init_empty(&reloaded_ppm);
    ASSERT_TRUE(bmp_load(bmp_out, &reloaded_bmp, err, sizeof(err)), err);
    ASSERT_TRUE(ppm_load(ppm_out, &reloaded_ppm, err, sizeof(err)), err);

    ASSERT_TRUE(reloaded_bmp.width == 5 && reloaded_bmp.height == 3, "BMP dimensions preserved");
    ASSERT_TRUE(reloaded_ppm.width == 5 && reloaded_ppm.height == 3, "PPM dimensions preserved");

    for (uint32_t y = 0; y < 3; y++) {
        for (uint32_t x = 0; x < 5; x++) {
            Pixel a = {0, 0, 0}, b = {0, 0, 0}, c = {0, 0, 0};
            img_get_pixel(&src, x, y, &a);
            img_get_pixel(&reloaded_bmp, x, y, &b);
            img_get_pixel(&reloaded_ppm, x, y, &c);
            ASSERT_TRUE(a.r == b.r && a.g == b.g && a.b == b.b, "BMP pixel exact match");
            ASSERT_TRUE(a.r == c.r && a.g == c.g && a.b == c.b, "PPM pixel exact match");
        }
    }

    remove(bmp_out);
    remove(ppm_out);
    img_free(&src);
    img_free(&reloaded_bmp);
    img_free(&reloaded_ppm);
    return true;
}
static bool test_sepia_filter(void) {
    Image img;
    img_init_empty(&img);
    ASSERT_TRUE(img_allocate(&img, 2, 1, IMG_FMT_PPM_P6), "alloc");
    ASSERT_TRUE(img_set_pixel(&img, 0, 0, (Pixel){100, 150, 200}), "set px0");
    ASSERT_TRUE(img_set_pixel(&img, 1, 0, (Pixel){255, 255, 255}), "set px1");

    ASSERT_TRUE(filter_sepia(&img), "sepia");
    Pixel p0 = {0, 0, 0};
    Pixel p1 = {0, 0, 0};
    ASSERT_TRUE(img_get_pixel(&img, 0, 0, &p0), "get p0");
    ASSERT_TRUE(img_get_pixel(&img, 1, 0, &p1), "get p1");

    ASSERT_TRUE(p0.r == 192 && p0.g == 171 && p0.b == 134, "sepia values exact");
    ASSERT_TRUE(p1.r == 255 && p1.g == 255 && p1.b == 239, "sepia clamped at 255");

    img_free(&img);
    return true;
}
static bool test_threshold_filter(void) {
    Image img;
    img_init_empty(&img);
    ASSERT_TRUE(img_allocate(&img, 2, 1, IMG_FMT_PPM_P6), "alloc");
    ASSERT_TRUE(img_set_pixel(&img, 0, 0, (Pixel){100, 150, 200}), "set px0");
    ASSERT_TRUE(img_set_pixel(&img, 1, 0, (Pixel){10, 20, 30}), "set px1");

    ASSERT_TRUE(!filter_threshold(&img, 300), "threshold above 255 rejected");
    ASSERT_TRUE(filter_threshold(&img, 128), "threshold 128");
    Pixel p0 = {0, 0, 0};
    Pixel p1 = {0, 0, 0};
    ASSERT_TRUE(img_get_pixel(&img, 0, 0, &p0), "get p0");
    ASSERT_TRUE(img_get_pixel(&img, 1, 0, &p1), "get p1");

    ASSERT_TRUE(p0.r == 255 && p0.g == 255 && p0.b == 255, "bright pixel becomes white");
    ASSERT_TRUE(p1.r == 0 && p1.g == 0 && p1.b == 0, "dark pixel becomes black");

    img_free(&img);
    return true;
}
static bool test_contrast_filter(void) {
    Image img;
    img_init_empty(&img);
    ASSERT_TRUE(img_allocate(&img, 1, 1, IMG_FMT_PPM_P6), "alloc");
    ASSERT_TRUE(img_set_pixel(&img, 0, 0, (Pixel){100, 150, 200}), "set px");

    ASSERT_TRUE(!filter_contrast(&img, 101), "contrast above 100 rejected");
    ASSERT_TRUE(filter_contrast(&img, 100), "contrast +100 percent");

    Pixel p = {0, 0, 0};
    ASSERT_TRUE(img_get_pixel(&img, 0, 0, &p), "get p");
    ASSERT_TRUE(p.r == 72 && p.g == 172 && p.b == 255, "contrast values clamped");

    img_free(&img);
    return true;
}

int main(void) {
    printf("==================================================\n");
    printf("        PixelLab Automated Verification Suite     \n");
    printf("==================================================\n");

    RUN_TEST(test_bmp_loading);
    RUN_TEST(test_ppm_loading);
    RUN_TEST(test_grayscale_conversion);
    RUN_TEST(test_negative_transformation);
    RUN_TEST(test_brightness_clamping);
    RUN_TEST(test_horizontal_flipping);
    RUN_TEST(test_non_square_image_rotation);
    RUN_TEST(test_blur_filtering);
    RUN_TEST(test_malformed_image_rejection);
    RUN_TEST(test_save_and_reload_pixel_comparison);
    RUN_TEST(test_sepia_filter);
    RUN_TEST(test_threshold_filter);
    RUN_TEST(test_contrast_filter);
    printf("==================================================\n");
    printf("Results: %d / %d tests passed.\n", tests_passed, tests_run);
    printf("==================================================\n");

    return (tests_passed == tests_run) ? EXIT_SUCCESS : EXIT_FAILURE;
}
