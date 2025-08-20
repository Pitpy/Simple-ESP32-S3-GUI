#include "home_screen.h"
#include "../utils/activity_manager.h"
#include "../fonts/noto_sans_lao_20.h"
#include <WiFi.h>

// Global variables
extern lv_obj_t *currentScreen;
lv_obj_t *zoneLabels[3] = {NULL, NULL, NULL};

// Forward declarations - will be resolved by including relay_screen.h in main
extern void createRelayScreen(int zone);

// Event handler for screen touch
static void screen_touch_event_cb(lv_event_t *e) {
    resetInactivityTimer();
}

// Event handler for navigation
static void navigation_event_cb(lv_event_t *e) {
    lv_obj_t *target = lv_event_get_target(e);
    const char *target_name = (const char*)lv_obj_get_user_data(target);
    
    resetInactivityTimer();
    
    if (strcmp(target_name, "zone1") == 0) {
        createRelayScreen(1);
    } else if (strcmp(target_name, "zone2") == 0) {
        createRelayScreen(2);
    } else if (strcmp(target_name, "zone3") == 0) {
        createRelayScreen(3);
    }
}

// Create home screen with device buttons
void createHomeScreen() {
    if (currentScreen) {
        lv_obj_del(currentScreen);
    }
    
    lv_obj_t *scr = lv_obj_create(NULL);
    currentScreen = scr;
    isStartupScreen = false;
    
    // Set background color (dark theme)
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x121212), LV_PART_MAIN);
    
    // Add touch event handler to the screen
    lv_obj_add_event_cb(scr, screen_touch_event_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(scr, screen_touch_event_cb, LV_EVENT_RELEASED, NULL);
    
    // Create header
    lv_obj_t *header = lv_obj_create(scr);
    lv_obj_set_size(header, 480, 70);
    lv_obj_align(header, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_style_bg_color(header, lv_color_hex(0x1E1E1E), LV_PART_MAIN);
    lv_obj_set_style_border_width(header, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(header, 0, LV_PART_MAIN);
    
    // Create WiFi status icon in header
    lv_obj_t *wifiHeaderIcon = lv_label_create(header);
    lv_obj_set_style_text_font(wifiHeaderIcon, &lv_font_montserrat_20, LV_PART_MAIN);
    lv_obj_align(wifiHeaderIcon, LV_ALIGN_LEFT_MID, 20, 0);
    if (WiFi.status() == WL_CONNECTED) {
        lv_label_set_text(wifiHeaderIcon, LV_SYMBOL_WIFI);
        lv_obj_set_style_text_color(wifiHeaderIcon, lv_color_hex(0x00FF00), LV_PART_MAIN);
    } else {
        lv_label_set_text(wifiHeaderIcon, LV_SYMBOL_WARNING);
        lv_obj_set_style_text_color(wifiHeaderIcon, lv_color_hex(0xFF0000), LV_PART_MAIN);
    }
    
    // Create title
    lv_obj_t *title = lv_label_create(header);
    lv_label_set_text(title, "Light Control Center");
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_28, LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_CENTER, 0, 0);
    
    // Create device buttons container
    lv_obj_t *container = lv_obj_create(scr);
    lv_obj_set_size(container, 440, 320);
    lv_obj_align(container, LV_ALIGN_CENTER, 0, 20);
    lv_obj_set_style_bg_color(container, lv_color_hex(0x1A1A1A), LV_PART_MAIN);
    lv_obj_set_style_border_width(container, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(container, 15, LV_PART_MAIN);
    
    // Create device buttons
    const char *zoneNames[] = {"Zone 1", "Zone 2", "Zone 3"};
    
    for (int i = 0; i < 3; i++) {
        // Create button
        lv_obj_t *btn = lv_btn_create(container);
        lv_obj_set_size(btn, 380, 80);
        lv_obj_align(btn, LV_ALIGN_TOP_MID, 0, 20 + i * 100);
        lv_obj_set_style_bg_color(btn, lv_color_hex(0x252525), LV_PART_MAIN);
        lv_obj_set_style_bg_color(btn, lv_color_hex(0x353535), LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_set_style_radius(btn, 12, LV_PART_MAIN);
        
        // Add touch event handler
        lv_obj_add_event_cb(btn, screen_touch_event_cb, LV_EVENT_PRESSED, NULL);
        lv_obj_add_event_cb(btn, screen_touch_event_cb, LV_EVENT_RELEASED, NULL);
        
        // Set user data for navigation
        char zone_id[10];
        snprintf(zone_id, sizeof(zone_id), "zone%d", i+1);
        lv_obj_set_user_data(btn, (void*)zone_id);
        lv_obj_add_event_cb(btn, navigation_event_cb, LV_EVENT_CLICKED, NULL);
        
        // Create icon
        lv_obj_t *icon = lv_label_create(btn);
        lv_label_set_text(icon, LV_SYMBOL_LIGHTBULB);
        lv_obj_set_style_text_color(icon, lv_color_hex(0xFFD700), LV_PART_MAIN);
        lv_obj_set_style_text_font(icon, &lv_font_montserrat_32, LV_PART_MAIN);
        lv_obj_align(icon, LV_ALIGN_LEFT_MID, 20, 0);
        
        // Create zone label
        zoneLabels[i] = lv_label_create(btn);
        lv_label_set_text(zoneLabels[i], zoneNames[i]);
        lv_obj_set_style_text_color(zoneLabels[i], lv_color_hex(0xFFFFFF), LV_PART_MAIN);
        lv_obj_set_style_text_font(zoneLabels[i], &noto_sans_lao_20, LV_PART_MAIN); // Using Noto Sans Lao font
        lv_obj_align(zoneLabels[i], LV_ALIGN_LEFT_MID, 70, 0);
        
        // Create arrow icon
        lv_obj_t *arrow = lv_label_create(btn);
        lv_label_set_text(arrow, LV_SYMBOL_RIGHT);
        lv_obj_set_style_text_color(arrow, lv_color_hex(0x888888), LV_PART_MAIN);
        lv_obj_set_style_text_font(arrow, &lv_font_montserrat_24, LV_PART_MAIN);
        lv_obj_align(arrow, LV_ALIGN_RIGHT_MID, -20, 0);
    }
    
    lv_scr_load(scr);
    resetInactivityTimer();
}
