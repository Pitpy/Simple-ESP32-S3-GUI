#ifndef UI_THEME_H
#define UI_THEME_H

#include "lvgl.h"

// Color definitions for dark theme
#define COLOR_BACKGROUND 0x121212
#define COLOR_HEADER 0x1E1E1E
#define COLOR_CONTAINER 0x1A1A1A
#define COLOR_BUTTON 0x252525
#define COLOR_BUTTON_PRESSED 0x353535
#define COLOR_TEXT_PRIMARY 0xFFFFFF
#define COLOR_TEXT_SECONDARY 0xCCCCCC
#define COLOR_TEXT_MUTED 0x888888
#define COLOR_SEPARATOR 0x333333
#define COLOR_SUCCESS 0x00FF00
#define COLOR_ERROR 0xFF0000
#define COLOR_WARNING 0xFFD700
#define COLOR_INDICATOR_OFF 0x505050

// UI theme functions
void applyDarkTheme(lv_obj_t *obj);
void applyHeaderStyle(lv_obj_t *obj);
void applyContainerStyle(lv_obj_t *obj);
void applyButtonStyle(lv_obj_t *obj);

#endif // UI_THEME_H
