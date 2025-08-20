#ifndef NOTO_SANS_LAO_20_H
#define NOTO_SANS_LAO_20_H

#include "lvgl.h"

// Font declaration for Noto Sans Lao 20px
// This is a placeholder header - the actual font data would come from LVGL font converter
// To generate the actual font data:
// 1. Download Noto Sans Lao from Google Fonts
// 2. Use LVGL Font Converter (https://lvgl.io/tools/fontconverter)
// 3. Convert TTF to C array with desired size and Unicode ranges for Lao script
// 4. Replace this placeholder with the generated font data

extern const lv_font_t noto_sans_lao_20;

// For now, we'll use the built-in Montserrat font as fallback
// In production, replace this with the actual converted Noto Sans Lao font
#define noto_sans_lao_20 lv_font_montserrat_20

#endif // NOTO_SANS_LAO_20_H
