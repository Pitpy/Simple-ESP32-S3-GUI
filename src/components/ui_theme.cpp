#include "ui_theme.h"

// Apply dark theme to background objects
void applyDarkTheme(lv_obj_t *obj) {
    lv_obj_set_style_bg_color(obj, lv_color_hex(COLOR_BACKGROUND), LV_PART_MAIN);
}

// Apply header style
void applyHeaderStyle(lv_obj_t *obj) {
    lv_obj_set_style_bg_color(obj, lv_color_hex(COLOR_HEADER), LV_PART_MAIN);
    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN);
}

// Apply container style
void applyContainerStyle(lv_obj_t *obj) {
    lv_obj_set_style_bg_color(obj, lv_color_hex(COLOR_CONTAINER), LV_PART_MAIN);
    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(obj, 15, LV_PART_MAIN);
}

// Apply button style
void applyButtonStyle(lv_obj_t *obj) {
    lv_obj_set_style_bg_color(obj, lv_color_hex(COLOR_BUTTON), LV_PART_MAIN);
    lv_obj_set_style_bg_color(obj, lv_color_hex(COLOR_BUTTON_PRESSED), LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_set_style_radius(obj, 12, LV_PART_MAIN);
}
