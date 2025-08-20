#include "relay_screen.h"
#include "../utils/activity_manager.h"
#include "../utils/relay_control.h"
#include "../fonts/noto_sans_lao_20.h"

// Global variables
extern lv_obj_t *currentScreen;

// Forward declarations - will be resolved by including headers in main
extern void createHomeScreen();
extern void updateBlynk();

// Event handler for screen touch
static void screen_touch_event_cb(lv_event_t *e) {
    resetInactivityTimer();
}

// Event handler for relay switches
static void relay_switch_event_cb(lv_event_t *e) {
    lv_obj_t *obj = lv_event_get_target(e);
    uint32_t idx = (uint32_t)(intptr_t)lv_obj_get_user_data(obj);
    bool state = lv_obj_has_state(obj, LV_STATE_CHECKED);
    
    resetInactivityTimer();
    setRelayState(idx + 1, state);
    updateBlynk();
}

// Event handler for master switch
static void master_switch_event_cb(lv_event_t *e) {
    lv_obj_t *obj = lv_event_get_target(e);
    bool state = lv_obj_has_state(obj, LV_STATE_CHECKED);
    
    resetInactivityTimer();
    setAllRelays(state);
    updateBlynk();
}

// Event handler for navigation
static void navigation_event_cb(lv_event_t *e) {
    lv_obj_t *target = lv_event_get_target(e);
    const char *target_name = (const char*)lv_obj_get_user_data(target);
    
    resetInactivityTimer();
    
    if (strcmp(target_name, "back") == 0) {
        createHomeScreen();
    }
}

// Create relay control screen for a specific zone
void createRelayScreen(int zone) {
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
    
    // Create back button
    lv_obj_t *backBtn = lv_btn_create(header);
    lv_obj_set_size(backBtn, 50, 50);
    lv_obj_align(backBtn, LV_ALIGN_LEFT_MID, 10, 0);
    lv_obj_set_style_bg_color(backBtn, lv_color_hex(0x252525), LV_PART_MAIN);
    lv_obj_set_style_radius(backBtn, 25, LV_PART_MAIN);
    lv_obj_set_user_data(backBtn, (void*)"back");
    lv_obj_add_event_cb(backBtn, navigation_event_cb, LV_EVENT_CLICKED, NULL);
    
    // Add touch event handler to back button
    lv_obj_add_event_cb(backBtn, screen_touch_event_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(backBtn, screen_touch_event_cb, LV_EVENT_RELEASED, NULL);
    
    lv_obj_t *backIcon = lv_label_create(backBtn);
    lv_label_set_text(backIcon, LV_SYMBOL_LEFT);
    lv_obj_set_style_text_color(backIcon, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(backIcon, &lv_font_montserrat_24, LV_PART_MAIN);
    lv_obj_center(backIcon);
    
    // Create title
    char titleText[30];
    snprintf(titleText, sizeof(titleText), "Zone %d Control", zone);
    lv_obj_t *title = lv_label_create(header);
    lv_label_set_text(title, titleText);
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_28, LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_CENTER, 0, 0);
    
    // Create relay controls container
    lv_obj_t *container = lv_obj_create(scr);
    lv_obj_set_size(container, 440, 350);
    lv_obj_align(container, LV_ALIGN_CENTER, 0, 20);
    lv_obj_set_style_bg_color(container, lv_color_hex(0x1A1A1A), LV_PART_MAIN);
    lv_obj_set_style_border_width(container, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(container, 15, LV_PART_MAIN);
    
    // Create master switch control
    lv_obj_t *masterLabel = lv_label_create(container);
    lv_label_set_text(masterLabel, "Master Switch");
    lv_obj_set_style_text_color(masterLabel, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(masterLabel, &noto_sans_lao_20, LV_PART_MAIN); // Using Noto Sans Lao font
    lv_obj_align(masterLabel, LV_ALIGN_TOP_LEFT, 30, 20);
    
    masterSwitch = lv_switch_create(container);
    lv_obj_set_size(masterSwitch, 70, 35);
    lv_obj_align(masterSwitch, LV_ALIGN_TOP_RIGHT, -30, 20);
    lv_obj_add_event_cb(masterSwitch, master_switch_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
    
    // Add touch event handler to master switch
    lv_obj_add_event_cb(masterSwitch, screen_touch_event_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(masterSwitch, screen_touch_event_cb, LV_EVENT_RELEASED, NULL);
    
    // Set initial master switch state
    bool allOn = true;
    for (int i = 0; i < 4; i++) {
        if (!relayStates[i]) {
            allOn = false;
            break;
        }
    }
    if (allOn) {
        lv_obj_add_state(masterSwitch, LV_STATE_CHECKED);
    }
    
    // Create separator
    lv_obj_t *separator = lv_obj_create(container);
    lv_obj_set_size(separator, 380, 2);
    lv_obj_align(separator, LV_ALIGN_TOP_MID, 0, 70);
    lv_obj_set_style_bg_color(separator, lv_color_hex(0x333333), LV_PART_MAIN);
    lv_obj_set_style_border_width(separator, 0, LV_PART_MAIN);
    
    // Create relay controls
    for (int i = 0; i < 4; i++) {
        int y_pos = 90 + i * 60;
        
        // Relay label
        char relay_label[20];
        snprintf(relay_label, sizeof(relay_label), "Light %d", i+1);
        lv_obj_t *label = lv_label_create(container);
        lv_label_set_text(label, relay_label);
        lv_obj_set_style_text_color(label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
        lv_obj_set_style_text_font(label, &noto_sans_lao_20, LV_PART_MAIN); // Using Noto Sans Lao font
        lv_obj_align(label, LV_ALIGN_TOP_LEFT, 30, y_pos);
        
        // Status indicator (LED-like)
        statusIndicators[i] = lv_obj_create(container);
        lv_obj_set_size(statusIndicators[i], 25, 25);
        lv_obj_align(statusIndicators[i], LV_ALIGN_TOP_LEFT, 180, y_pos);
        lv_obj_set_style_radius(statusIndicators[i], LV_RADIUS_CIRCLE, LV_PART_MAIN);
        lv_obj_set_style_bg_color(statusIndicators[i], relayStates[i] ? lv_color_hex(0x00FF00) : lv_color_hex(0x505050), LV_PART_MAIN);
        lv_obj_set_style_bg_opa(statusIndicators[i], LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_border_width(statusIndicators[i], 0, LV_PART_MAIN);
        
        // Toggle switch
        relaySwitches[i] = lv_switch_create(container);
        lv_obj_set_size(relaySwitches[i], 70, 35);
        lv_obj_align(relaySwitches[i], LV_ALIGN_TOP_RIGHT, -30, y_pos);
        lv_obj_set_user_data(relaySwitches[i], (void*)(intptr_t)i);
        lv_obj_add_event_cb(relaySwitches[i], relay_switch_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
        
        // Add touch event handler to relay switches
        lv_obj_add_event_cb(relaySwitches[i], screen_touch_event_cb, LV_EVENT_PRESSED, NULL);
        lv_obj_add_event_cb(relaySwitches[i], screen_touch_event_cb, LV_EVENT_RELEASED, NULL);
        
        // Set initial state
        if (relayStates[i]) {
            lv_obj_add_state(relaySwitches[i], LV_STATE_CHECKED);
        }
    }
    
    lv_scr_load(scr);
    resetInactivityTimer();
}
