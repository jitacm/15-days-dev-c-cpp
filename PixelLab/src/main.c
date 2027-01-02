#include "bmp.h"
#include "filters.h"
#include "image.h"
#include "ppm.h"
#include "transform.h"
#include "utils.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    Image current;
    Image original;
    char source_path[256];
    uint32_t orig_width;
    uint32_t orig_height;
    ImageFormat orig_format;
} PixelLabState;

static bool ends_with_ci(const char *str, const char *suffix) {
    size_t slen = strlen(str);
    size_t suflen = strlen(suffix);
    if (slen < suflen) {
        return false;
    }
    const char *tail = str + (slen - suflen);
    for (size_t i = 0; i < suflen; i++) {
        if (tolower((unsigned char)tail[i]) != tolower((unsigned char)suffix[i])) {
            return false;
        }
    }
    return true;
}

static void print_banner(void) {
    printf("\n");
    printf("+======================================================================+\n");
    printf("|                PIXELLAB - IMAGE PROCESSING LABORATORY                |\n");
    printf("|        24-bit BMP & PPM P6 Pixel Filters & Matrix Transforms         |\n");
    printf("+======================================================================+\n");
}

static void print_menu(const PixelLabState *state) {
    printf("\n");
    if (img_is_valid(&state->current)) {
        printf("  [Loaded: %s | %lu x %lu px | %s]\n",
               state->source_path,
               (unsigned long)state->current.width,
               (unsigned long)state->current.height,
               img_format_name(state->current.format));
    } else {
        printf("  [Loaded: None]\n");
    }

    printf("+----------------------------------------------------------------------+\n");
    printf("|  1. Load Image                                                       |\n");
    printf("|  2. View Image Information                                           |\n");
    printf("|  3. Convert to Grayscale                                             |\n");
    printf("|  4. Apply Negative                                                   |\n");
    printf("|  5. Adjust Brightness                                                |\n");
    printf("|  6. Flip Image                                                       |\n");
    printf("|  7. Rotate Image                                                     |\n");
    printf("|  8. Apply Blur                                                       |\n");
    printf("|  9. Save Image                                                       |\n");
    printf("| 10. Restore Original Image                                           |\n");
    printf("| 11. Apply Sepia Filter                                               |\n");
    printf("| 12. Apply Threshold (Black and White)                                |\n");
    printf("| 13. Adjust Contrast                                                  |\n");
    printf("| 14. Exit                                                             |\n");
    printf("+----------------------------------------------------------------------+\n");
}

static void handle_load(PixelLabState *state) {
    printf("\n  Sample Images (or select 5 for custom path):\n");
    printf("    1. data/landscape.bmp\n");
    printf("    2. data/architecture.bmp\n");
    printf("    3. data/nature.ppm\n");
    printf("    4. data/color_grid.ppm\n");
    printf("    5. Custom image file path (.bmp or .ppm)\n");

    int choice = 0;
    if (!pl_prompt_int("  Select image (1-5): ", &choice) || choice < 1 || choice > 5) {
        printf("  [Error] Invalid selection.\n");
        return;
    }

    char path[256] = {0};
    if (choice == 1) {
        snprintf(path, sizeof(path), "data/landscape.bmp");
    } else if (choice == 2) {
        snprintf(path, sizeof(path), "data/architecture.bmp");
    } else if (choice == 3) {
        snprintf(path, sizeof(path), "data/nature.ppm");
    } else if (choice == 4) {
        snprintf(path, sizeof(path), "data/color_grid.ppm");
    } else {
        if (!pl_prompt_string("  Enter image path (.bmp / .ppm): ", path, sizeof(path))) {
            printf("  [Error] File path cannot be empty.\n");
            return;
        }
    }

    Image loaded;
    img_init_empty(&loaded);
    char err_buf[256] = {0};
    bool ok = false;

    if (ends_with_ci(path, ".bmp")) {
        ok = bmp_load(path, &loaded, err_buf, sizeof(err_buf));
    } else if (ends_with_ci(path, ".ppm")) {
        ok = ppm_load(path, &loaded, err_buf, sizeof(err_buf));
    } else {
        printf("  [Error] Unsupported file extension. Use .bmp or .ppm.\n");
        return;
    }

    if (!ok) {
        printf("  [Error] %s\n", err_buf[0] != '\0' ? err_buf : "Failed loading image.");
        img_free(&loaded);
        return;
    }

    Image backup;
    img_init_empty(&backup);
    if (!img_clone(&loaded, &backup)) {
        printf("  [Error] Failed creating original image backup.\n");
        img_free(&loaded);
        return;
    }

    img_free(&state->current);
    img_free(&state->original);
    state->current = loaded;
    state->original = backup;
    snprintf(state->source_path, sizeof(state->source_path), "%s", path);
    state->orig_width = loaded.width;
    state->orig_height = loaded.height;
    state->orig_format = loaded.format;

    printf("  [OK] Loaded '%s' (%lu x %lu px, %s).\n",
           state->source_path,
           (unsigned long)state->current.width,
           (unsigned long)state->current.height,
           img_format_name(state->current.format));
}

static void handle_info(const PixelLabState *state) {
    if (!img_is_valid(&state->current)) {
        printf("\n  [!] No image is currently loaded.\n");
        return;
    }

    printf("\n+----------------------------------------------------------------------+\n");
    printf("|                          IMAGE INFORMATION                           |\n");
    printf("+--------------------------------------+-------------------------------+\n");
    printf("| %-36s | %-29.29s |\n", "Source Path", state->source_path);
    printf("| %-36s | %-29s |\n", "File Format", img_format_name(state->orig_format));
    printf("| %-36s | %26lu px |\n", "Original Width", (unsigned long)state->orig_width);
    printf("| %-36s | %26lu px |\n", "Original Height", (unsigned long)state->orig_height);
    printf("| %-36s | %26lu px |\n", "Current Width", (unsigned long)state->current.width);
    printf("| %-36s | %26lu px |\n", "Current Height", (unsigned long)state->current.height);
    printf("| %-36s | %29lu |\n", "Total Pixels", (unsigned long)img_pixel_count(&state->current));
    printf("| %-36s | %23lu bytes |\n", "Pixel Buffer Size (RGB)",
           (unsigned long)img_buffer_bytes(&state->current));
    printf("+--------------------------------------+-------------------------------+\n");
}

static void handle_brightness(PixelLabState *state) {
    if (!img_is_valid(&state->current)) {
        printf("\n  [Error] Load an image first.\n");
        return;
    }

    int delta = 0;
    if (!pl_prompt_int("  Enter brightness adjustment (-255 to +255): ", &delta) ||
        delta < -255 || delta > 255) {
        printf("  [Error] Brightness delta must be an integer between -255 and +255.\n");
        return;
    }

    if (filter_brightness(&state->current, delta)) {
        printf("  [OK] Brightness adjusted by %+d (values clamped to 0..255).\n", delta);
    } else {
        printf("  [Error] Brightness adjustment failed.\n");
    }
}

static void handle_flip(PixelLabState *state) {
    if (!img_is_valid(&state->current)) {
        printf("\n  [Error] Load an image first.\n");
        return;
    }

    printf("\n  Flip Direction:\n");
    printf("    1. Horizontal Flip (left-right)\n");
    printf("    2. Vertical Flip (top-bottom)\n");
    int dir = 0;
    if (!pl_prompt_int("  Select direction (1-2): ", &dir) || (dir != 1 && dir != 2)) {
        printf("  [Error] Invalid flip direction.\n");
        return;
    }

    bool ok = (dir == 1) ? transform_flip_horizontal(&state->current)
                         : transform_flip_vertical(&state->current);
    if (ok) {
        printf("  [OK] Applied %s flip.\n", dir == 1 ? "horizontal" : "vertical");
    } else {
        printf("  [Error] Flip transformation failed.\n");
    }
}

static void handle_rotate(PixelLabState *state) {
    if (!img_is_valid(&state->current)) {
        printf("\n  [Error] Load an image first.\n");
        return;
    }

    printf("\n  Rotation Angle (Clockwise):\n");
    printf("    1. 90 degrees\n");
    printf("    2. 180 degrees\n");
    printf("    3. 270 degrees\n");
    int opt = 0;
    if (!pl_prompt_int("  Select rotation (1-3): ", &opt) || opt < 1 || opt > 3) {
        printf("  [Error] Invalid rotation selection.\n");
        return;
    }

    bool ok = false;
    if (opt == 1) {
        ok = transform_rotate_90_cw(&state->current);
    } else if (opt == 2) {
        ok = transform_rotate_180(&state->current);
    } else {
        ok = transform_rotate_270_cw(&state->current);
    }

    if (ok) {
        printf("  [OK] Rotated image. Current dimensions: %lu x %lu px.\n",
               (unsigned long)state->current.width,
               (unsigned long)state->current.height);
    } else {
        printf("  [Error] Rotation failed.\n");
    }
}

static void handle_save(const PixelLabState *state) {
    if (!img_is_valid(&state->current)) {
        printf("\n  [Error] Load an image first.\n");
        return;
    }

    printf("\n  Output Format:\n");
    printf("    1. PPM P6 (.ppm)\n");
    printf("    2. 24-bit Uncompressed BMP (.bmp)\n");
    int fmt = 0;
    if (!pl_prompt_int("  Select format (1-2): ", &fmt) || (fmt != 1 && fmt != 2)) {
        printf("  [Error] Invalid output format selection.\n");
        return;
    }

    char out_path[256] = {0};
    if (!pl_prompt_string("  Enter destination file path (e.g. output/result.bmp): ",
                          out_path, sizeof(out_path))) {
        printf("  [Error] Destination path cannot be empty.\n");
        return;
    }

    if (pl_paths_equal(out_path, state->source_path)) {
        if (!pl_prompt_confirm("  Warning: This will overwrite the original source image. Confirm?")) {
            printf("  Save cancelled to preserve original image.\n");
            return;
        }
    } else if (pl_file_exists(out_path)) {
        if (!pl_prompt_confirm("  Destination file already exists. Overwrite?")) {
            printf("  Save cancelled.\n");
            return;
        }
    }

    char err_buf[256] = {0};
    bool ok = (fmt == 1)
                  ? ppm_save(out_path, &state->current, err_buf, sizeof(err_buf))
                  : bmp_save(out_path, &state->current, err_buf, sizeof(err_buf));

    if (ok) {
        printf("  [OK] Saved %lu x %lu px image to '%s'.\n",
               (unsigned long)state->current.width,
               (unsigned long)state->current.height,
               out_path);
    } else {
        printf("  [Error] %s\n", err_buf[0] != '\0' ? err_buf : "Failed saving image.");
    }
}

static void handle_threshold(PixelLabState *state) {
    if (!img_is_valid(&state->current)) {
        printf("\n  [Error] Load an image first.\n");
        return;
    }

    int threshold = 0;
    if (!pl_prompt_int("  Enter threshold value (0 to 255): ", &threshold) ||
        threshold < 0 || threshold > 255) {
        printf("  [Error] Threshold must be an integer between 0 and 255.\n");
        return;
    }

    if (filter_threshold(&state->current, threshold)) {
        printf("  [OK] Applied threshold %d. Image is now black and white.\n", threshold);
    } else {
        printf("  [Error] Threshold filter failed.\n");
    }
}
static void handle_contrast(PixelLabState *state) {
    if (!img_is_valid(&state->current)) {
        printf("\n  [Error] Load an image first.\n");
        return;
    }

    int percent = 0;
    if (!pl_prompt_int("  Enter contrast adjustment (-100 to +100 percent): ", &percent) ||
        percent < -100 || percent > 100) {
        printf("  [Error] Contrast must be an integer between -100 and +100.\n");
        return;
    }

    if (filter_contrast(&state->current, percent)) {
        printf("  [OK] Contrast adjusted by %+d percent.\n", percent);
    } else {
        printf("  [Error] Contrast adjustment failed.\n");
    }
}

static void handle_restore(PixelLabState *state) {
    if (!img_is_valid(&state->original)) {
        printf("\n  [Error] No original image loaded to restore.\n");
        return;
    }

    if (img_clone(&state->original, &state->current)) {
        printf("  [OK] Restored original image (%lu x %lu px).\n",
               (unsigned long)state->current.width,
               (unsigned long)state->current.height);
    } else {
        printf("  [Error] Failed restoring original image.\n");
    }
}

int main(void) {
    PixelLabState state;
    img_init_empty(&state.current);
    img_init_empty(&state.original);
    state.source_path[0] = '\0';
    state.orig_width = 0;
    state.orig_height = 0;
    state.orig_format = IMG_FMT_NONE;

    print_banner();

    bool running = true;
    while (running) {
        print_menu(&state);
        int choice = 0;
        if (!pl_prompt_int("Select an option (1-14): ", &choice)) {
            if (feof(stdin)) {
                printf("\nEnd of input detected. Exiting PixelLab safely.\n");
                break;
            }
            printf("\n  [Error] Please enter a valid integer option (1-14).\n");
            continue;
        }

        switch (choice) {
            case 1:
                handle_load(&state);
                break;
            case 2:
                handle_info(&state);
                break;
            case 3:
                if (!img_is_valid(&state.current)) {
                    printf("\n  [Error] Load an image first.\n");
                } else if (filter_grayscale(&state.current)) {
                    printf("  [OK] Converted image to luminance grayscale.\n");
                }
                break;
            case 4:
                if (!img_is_valid(&state.current)) {
                    printf("\n  [Error] Load an image first.\n");
                } else if (filter_negative(&state.current)) {
                    printf("  [OK] Applied RGB color negative.\n");
                }
                break;
            case 5:
                handle_brightness(&state);
                break;
            case 6:
                handle_flip(&state);
                break;
            case 7:
                handle_rotate(&state);
                break;
            case 8:
                if (!img_is_valid(&state.current)) {
                    printf("\n  [Error] Load an image first.\n");
                } else if (filter_box_blur(&state.current)) {
                    printf("  [OK] Applied 3x3 box blur filter.\n");
                } else {
                    printf("  [Error] Box blur allocation failed.\n");
                }
                break;
            case 9:
                handle_save(&state);
                break;
            case 10:
                handle_restore(&state);
                break;
            case 11:
                if (!img_is_valid(&state.current)) {
                    printf("\n  [Error] Load an image first.\n");
                } else if (filter_sepia(&state.current)) {
                    printf("  [OK] Applied sepia filter.\n");
                }
                break;
            case 12:
                handle_threshold(&state);
                break;
            case 13:
                handle_contrast(&state);
                break;
            case 14:
                if (pl_prompt_confirm("Are you sure you want to exit PixelLab?")) {
                    running = false;
                }
                break;
            default:
                printf("\n  [Error] Option %d is out of range (1-14).\n", choice);
                break;
        }

        if (running && !feof(stdin)) {
            pl_wait_enter();
        }
    }

    img_free(&state.current);
    img_free(&state.original);
    printf("Goodbye! All image buffers released.\n");
    return 0;
}
