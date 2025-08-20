#include "startup_screen.h"
#include "../utils/activity_manager.h"
#include "../utils/wifi_utils.h"
#include "../utils/time_utils.h"
#include "../fonts/noto_sans_lao_20.h"
#include <WiFi.h>

// Global variables
extern lv_obj_t *currentScreen;

// Forward declaration - will be resolved by including home_screen.h in main
extern void createHomeScreen();

// Event handler for screen touch
static void screen_touch_event_cb(lv_event_t *e) {
    resetInactivityTimer();
}

// Event handler for navigation
static void navigation_event_cb(lv_event_t *e) {
    lv_obj_t *target = lv_event_get_target(e);
    const char *target_name = (const char*)lv_obj_get_user_data(target);
    
    resetInactivityTimer();
    
    if (strcmp(target_name, "home") == 0) {
        createHomeScreen();
    }
}

// Create startup screen with clock
void createStartupScreen() {
    if (currentScreen) {
        lv_obj_del(currentScreen);
    }
    
    lv_obj_t *scr = lv_obj_create(NULL);
    currentScreen = scr;
    isStartupScreen = true;
    
    // Set background color (dark theme)
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x121212), LV_PART_MAIN);
    
    // Add touch event handler to the screen
    lv_obj_add_event_cb(scr, screen_touch_event_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(scr, screen_touch_event_cb, LV_EVENT_RELEASED, NULL);
    
    // Create clock label
    clockLabel = lv_label_create(scr);
    lv_label_set_text(clockLabel, "00:00:00");
    lv_obj_set_style_text_color(clockLabel, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(clockLabel, &lv_font_montserrat_48, LV_PART_MAIN);
    lv_obj_align(clockLabel, LV_ALIGN_CENTER, 0, -50);
    
    // Create date label
    lv_obj_t *dateLabel = lv_label_create(scr);
    lv_label_set_text(dateLabel, "Monday, January 1");
    lv_obj_set_style_text_color(dateLabel, lv_color_hex(0xCCCCCC), LV_PART_MAIN);
    lv_obj_set_style_text_font(dateLabel, &noto_sans_lao_20, LV_PART_MAIN); // Using Noto Sans Lao font
    lv_obj_align(dateLabel, LV_ALIGN_CENTER, 0, 10);
    
    // Create WiFi status icon
    wifiStatusIcon = lv_label_create(scr);
    lv_obj_set_style_text_font(wifiStatusIcon, &lv_font_montserrat_24, LV_PART_MAIN);
    lv_obj_align(wifiStatusIcon, LV_ALIGN_TOP_RIGHT, -20, 20);
    updateWiFiStatus();
    
    // Create tap to continue label
    lv_obj_t *tapLabel = lv_label_create(scr);
    lv_label_set_text(tapLabel, "Tap to continue");
    lv_obj_set_style_text_color(tapLabel, lv_color_hex(0x888888), LV_PART_MAIN);
    lv_obj_set_style_text_font(tapLabel, &noto_sans_lao_20, LV_PART_MAIN); // Using Noto Sans Lao font
    lv_obj_align(tapLabel, LV_ALIGN_BOTTOM_MID, 0, -20);
    
    // Make the screen clickable to navigate to home
    lv_obj_add_flag(scr, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_user_data(scr, (void*)"home");
    lv_obj_add_event_cb(scr, navigation_event_cb, LV_EVENT_CLICKED, NULL);
    
    lv_scr_load(scr);
    resetInactivityTimer();
}
