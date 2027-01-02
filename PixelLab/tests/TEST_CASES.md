# PixelLab Manual & Automated Test Cases

| Test ID | Test Scenario | Input | Expected Output | Verification Method |
| :--- | :--- | :--- | :--- | :--- |
| PL-01 | BMP loading (padded rows) | `data/landscape.bmp` (165x110) | Loads 165x110 pixels cleanly handling row padding | `test_bmp_loading` |
| PL-02 | PPM P6 loading | `data/color_grid.ppm` (128x96) | Loads 128x96 RGB pixel buffer | `test_ppm_loading` |
| PL-03 | Grayscale conversion | `(100,150,200)` and `(255,0,0)` | `(141,141,141)` and `(76,76,76)` | `test_grayscale_conversion` |
| PL-04 | Negative transformation | `(10,128,255)` | `(245,127,0)` | `test_negative_transformation` |
| PL-05 | Brightness clamping | `+50` on `240`; `-200` on `10` | Clamped to `255` and `0` | `test_brightness_clamping` |
| PL-06 | Horizontal flipping | 3x2 row `[1, 2, 3]` | Reversed to `[3, 2, 1]` | `test_horizontal_flipping` |
| PL-07 | Non-square rotation | 3x2 image rotated 90 CW then 270 CW | Dimensions become 2x3 then restore to 3x2 | `test_non_square_image_rotation` |
| PL-08 | 3x3 Box blur | 3x3 image with `(90,180,27)` center | Center `(10,20,3)`, corner `(23,45,7)` | `test_blur_filtering` |
| PL-09 | Malformed image rejection | Truncated BMP and P3 ASCII PPM | Both rejected cleanly with `false` | `test_malformed_image_rejection` |
| PL-10 | Save & reload comparison | 5x3 padded BMP & PPM round-trip | All 15 pixels match identically | `test_save_and_reload_pixel_comparison` |
| PL-11 | Sepia filter | `(100,150,200)` and `(255,255,255)` | `(192,171,134)` and clamped `(255,255,239)` | `test_sepia_filter` |
| PL-12 | Threshold filter | `(100,150,200)` and `(10,20,30)` at threshold `128` | White `(255,255,255)` and black `(0,0,0)`; `300` rejected | `test_threshold_filter` |
| PL-13 | Contrast filter | `(100,150,200)` at `+100%` | `(72,172,255)` with clamping; `101` rejected | `test_contrast_filter` |
