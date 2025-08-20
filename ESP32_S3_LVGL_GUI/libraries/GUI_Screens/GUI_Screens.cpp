#include "GUI_Screens.h"
#include "Activity_Manager.h"
#include "WiFi_Utils.h"
#include "Time_Utils.h"
#include "Relay_Control.h"
#include "UI_Theme.h"
#include <WiFi.h>

// Global variables
lv_obj_t *currentScreen = NULL;
lv_obj_t *clockLabel = NULL;
lv_obj_t *zoneLabels[3] = {NULL, NULL, NULL};

// Forward declarations
extern void updateBlynk();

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
    } else if (strcmp(target_name, "zone1") == 0) {
        createRelayScreen(1);
    } else if (strcmp(target_name, "zone2") == 0) {
        createRelayScreen(2);
    } else if (strcmp(target_name, "zone3") == 0) {
        createRelayScreen(3);
    } else if (strcmp(target_name, "back") == 0) {
        createHomeScreen();
    }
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

// Create startup screen with clock
void createStartupScreen() {
    if (currentScreen) {
        lv_obj_del(currentScreen);
    }
    
    lv_obj_t *scr = lv_obj_create(NULL);
    currentScreen = scr;
    isStartupScreen = true;
    
    // Apply dark theme
    applyDarkTheme(scr);
    
    // Add touch event handler to the screen
    lv_obj_add_event_cb(scr, screen_touch_event_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(scr, screen_touch_event_cb, LV_EVENT_RELEASED, NULL);
    
    // Create clock label
    clockLabel = lv_label_create(scr);
    lv_label_set_text(clockLabel, "00:00:00");
    lv_obj_set_style_text_color(clockLabel, lv_color_hex(COLOR_TEXT_PRIMARY), LV_PART_MAIN);
    lv_obj_set_style_text_font(clockLabel, &lv_font_montserrat_48, LV_PART_MAIN);
    lv_obj_align(clockLabel, LV_ALIGN_CENTER, 0, -50);
    
    // Create date label
    lv_obj_t *dateLabel = lv_label_create(scr);
    lv_label_set_text(dateLabel, "Monday, January 1");
    lv_obj_set_style_text_color(dateLabel, lv_color_hex(COLOR_TEXT_SECONDARY), LV_PART_MAIN);
    lv_obj_set_style_text_font(dateLabel, &lv_font_montserrat_24, LV_PART_MAIN);
    lv_obj_align(dateLabel, LV_ALIGN_CENTER, 0, 10);
    
    // Create WiFi status icon
    wifiStatusIcon = lv_label_create(scr);
    lv_obj_set_style_text_font(wifiStatusIcon, &lv_font_montserrat_24, LV_PART_MAIN);
    lv_obj_align(wifiStatusIcon, LV_ALIGN_TOP_RIGHT, -20, 20);
    updateWiFiStatus();
    
    // Create tap to continue label
    lv_obj_t *tapLabel = lv_label_create(scr);
    lv_label_set_text(tapLabel, "Tap to continue");
    lv_obj_set_style_text_color(tapLabel, lv_color_hex(COLOR_TEXT_MUTED), LV_PART_MAIN);
    lv_obj_set_style_text_font(tapLabel, &lv_font_montserrat_20, LV_PART_MAIN);
    lv_obj_align(tapLabel, LV_ALIGN_BOTTOM_MID, 0, -20);
    
    // Make the screen clickable to navigate to home
    lv_obj_add_flag(scr, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_user_data(scr, (void*)"home");
    lv_obj_add_event_cb(scr, navigation_event_cb, LV_EVENT_CLICKED, NULL);
    
    lv_scr_load(scr);
    resetInactivityTimer();
}

// Create home screen with device buttons
void createHomeScreen() {
    if (currentScreen) {
        lv_obj_del(currentScreen);
    }
    
    lv_obj_t *scr = lv_obj_create(NULL);
    currentScreen = scr;
    isStartupScreen = false;
    
    // Apply dark theme
    applyDarkTheme(scr);
    
    // Add touch event handler to the screen
    lv_obj_add_event_cb(scr, screen_touch_event_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(scr, screen_touch_event_cb, LV_EVENT_RELEASED, NULL);
    
    // Create header
    lv_obj_t *header = lv_obj_create(scr);
    lv_obj_set_size(header, 480, 70);
    lv_obj_align(header, LV_ALIGN_TOP_MID, 0, 0);
    applyHeaderStyle(header);
    
    // Create WiFi status icon in header
    lv_obj_t *wifiHeaderIcon = lv_label_create(header);
    lv_obj_set_style_text_font(wifiHeaderIcon, &lv_font_montserrat_20, LV_PART_MAIN);
    lv_obj_align(wifiHeaderIcon, LV_ALIGN_LEFT_MID, 20, 0);
    if (WiFi.status() == WL_CONNECTED) {
        lv_label_set_text(wifiHeaderIcon, LV_SYMBOL_WIFI);
        lv_obj_set_style_text_color(wifiHeaderIcon, lv_color_hex(COLOR_SUCCESS), LV_PART_MAIN);
    } else {
        lv_label_set_text(wifiHeaderIcon, LV_SYMBOL_WARNING);
        lv_obj_set_style_text_color(wifiHeaderIcon, lv_color_hex(COLOR_ERROR), LV_PART_MAIN);
    }
    
    // Create title
    lv_obj_t *title = lv_label_create(header);
    lv_label_set_text(title, "Light Control Center");
    lv_obj_set_style_text_color(title, lv_color_hex(COLOR_TEXT_PRIMARY), LV_PART_MAIN);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_28, LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_CENTER, 0, 0);
    
    // Create device buttons container
    lv_obj_t *container = lv_obj_create(scr);
    lv_obj_set_size(container, 440, 320);
    lv_obj_align(container, LV_ALIGN_CENTER, 0, 20);
    applyContainerStyle(container);
    
    // Create device buttons
    const char *zoneNames[] = {"Zone 1", "Zone 2", "Zone 3"};
    
    for (int i = 0; i < 3; i++) {
        // Create button
        lv_obj_t *btn = lv_btn_create(container);
        lv_obj_set_size(btn, 380, 80);
        lv_obj_align(btn, LV_ALIGN_TOP_MID, 0, 20 + i * 100);
        applyButtonStyle(btn);
        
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
        lv_obj_set_style_text_color(icon, lv_color_hex(COLOR_WARNING), LV_PART_MAIN);
        lv_obj_set_style_text_font(icon, &lv_font_montserrat_32, LV_PART_MAIN);
        lv_obj_align(icon, LV_ALIGN_LEFT_MID, 20, 0);
        
        // Create zone label
        zoneLabels[i] = lv_label_create(btn);
        lv_label_set_text(zoneLabels[i], zoneNames[i]);
        lv_obj_set_style_text_color(zoneLabels[i], lv_color_hex(COLOR_TEXT_PRIMARY), LV_PART_MAIN);
        lv_obj_set_style_text_font(zoneLabels[i], &lv_font_montserrat_28, LV_PART_MAIN);
        lv_obj_align(zoneLabels[i], LV_ALIGN_LEFT_MID, 70, 0);
        
        // Create arrow icon
        lv_obj_t *arrow = lv_label_create(btn);
        lv_label_set_text(arrow, LV_SYMBOL_RIGHT);
        lv_obj_set_style_text_color(arrow, lv_color_hex(COLOR_TEXT_MUTED), LV_PART_MAIN);
        lv_obj_set_style_text_font(arrow, &lv_font_montserrat_24, LV_PART_MAIN);
        lv_obj_align(arrow, LV_ALIGN_RIGHT_MID, -20, 0);
    }
    
    lv_scr_load(scr);
    resetInactivityTimer();
}

// Create relay control screen for a specific zone
void createRelayScreen(int zone) {
    if (currentScreen) {
        lv_obj_del(currentScreen);
    }
    
    lv_obj_t *scr = lv_obj_create(NULL);
    currentScreen = scr;
    isStartupScreen = false;
    
    // Apply dark theme
    applyDarkTheme(scr);
    
    // Add touch event handler to the screen
    lv_obj_add_event_cb(scr, screen_touch_event_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(scr, screen_touch_event_cb, LV_EVENT_RELEASED, NULL);
    
    // Create header
    lv_obj_t *header = lv_obj_create(scr);
    lv_obj_set_size(header, 480, 70);
    lv_obj_align(header, LV_ALIGN_TOP_MID, 0, 0);
    applyHeaderStyle(header);
    
    // Create back button
    lv_obj_t *backBtn = lv_btn_create(header);
    lv_obj_set_size(backBtn, 50, 50);
    lv_obj_align(backBtn, LV_ALIGN_LEFT_MID, 10, 0);
    lv_obj_set_style_bg_color(backBtn, lv_color_hex(COLOR_BUTTON), LV_PART_MAIN);
    lv_obj_set_style_radius(backBtn, 25, LV_PART_MAIN);
    lv_obj_set_user_data(backBtn, (void*)"back");
    lv_obj_add_event_cb(backBtn, navigation_event_cb, LV_EVENT_CLICKED, NULL);
    
    // Add touch event handler to back button
    lv_obj_add_event_cb(backBtn, screen_touch_event_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(backBtn, screen_touch_event_cb, LV_EVENT_RELEASED, NULL);
    
    lv_obj_t *backIcon = lv_label_create(backBtn);
    lv_label_set_text(backIcon, LV_SYMBOL_LEFT);
    lv_obj_set_style_text_color(backIcon, lv_color_hex(COLOR_TEXT_PRIMARY), LV_PART_MAIN);
    lv_obj_set_style_text_font(backIcon, &lv_font_montserrat_24, LV_PART_MAIN);
    lv_obj_center(backIcon);
    
    // Create title
    char titleText[30];
    snprintf(titleText, sizeof(titleText), "Zone %d Control", zone);
    lv_obj_t *title = lv_label_create(header);
    lv_label_set_text(title, titleText);
    lv_obj_set_style_text_color(title, lv_color_hex(COLOR_TEXT_PRIMARY), LV_PART_MAIN);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_28, LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_CENTER, 0, 0);
    
    // Create relay controls container
    lv_obj_t *container = lv_obj_create(scr);
    lv_obj_set_size(container, 440, 350);
    lv_obj_align(container, LV_ALIGN_CENTER, 0, 20);
    applyContainerStyle(container);
    
    // Create master switch control
    lv_obj_t *masterLabel = lv_label_create(container);
    lv_label_set_text(masterLabel, "Master Switch");
    lv_obj_set_style_text_color(masterLabel, lv_color_hex(COLOR_TEXT_PRIMARY), LV_PART_MAIN);
    lv_obj_set_style_text_font(masterLabel, &lv_font_montserrat_24, LV_PART_MAIN);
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
    lv_obj_set_style_bg_color(separator, lv_color_hex(COLOR_SEPARATOR), LV_PART_MAIN);
    lv_obj_set_style_border_width(separator, 0, LV_PART_MAIN);
    
    // Create relay controls
    for (int i = 0; i < 4; i++) {
        int y_pos = 90 + i * 60;
        
        // Relay label
        char relay_label[20];
        snprintf(relay_label, sizeof(relay_label), "Light %d", i+1);
        lv_obj_t *label = lv_label_create(container);
        lv_label_set_text(label, relay_label);
        lv_obj_set_style_text_color(label, lv_color_hex(COLOR_TEXT_PRIMARY), LV_PART_MAIN);
        lv_obj_set_style_text_font(label, &lv_font_montserrat_24, LV_PART_MAIN);
        lv_obj_align(label, LV_ALIGN_TOP_LEFT, 30, y_pos);
        
        // Status indicator (LED-like)
        statusIndicators[i] = lv_obj_create(container);
        lv_obj_set_size(statusIndicators[i], 25, 25);
        lv_obj_align(statusIndicators[i], LV_ALIGN_TOP_LEFT, 180, y_pos);
        lv_obj_set_style_radius(statusIndicators[i], LV_RADIUS_CIRCLE, LV_PART_MAIN);
        lv_obj_set_style_bg_color(statusIndicators[i], 
                                relayStates[i] ? lv_color_hex(COLOR_SUCCESS) : lv_color_hex(COLOR_INDICATOR_OFF), 
                                LV_PART_MAIN);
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
