#include "WiFi_Utils.h"
#include "UI_Theme.h"
#include <BlynkSimpleEsp32.h>

// Global variable
lv_obj_t *wifiStatusIcon = NULL;

// Update WiFi status indicator
void updateWiFiStatus() {
    if (wifiStatusIcon) {
        if (WiFi.status() == WL_CONNECTED) {
            lv_label_set_text(wifiStatusIcon, LV_SYMBOL_WIFI);
            lv_obj_set_style_text_color(wifiStatusIcon, lv_color_hex(COLOR_SUCCESS), LV_PART_MAIN);
        } else {
            lv_label_set_text(wifiStatusIcon, LV_SYMBOL_WARNING);
            lv_obj_set_style_text_color(wifiStatusIcon, lv_color_hex(COLOR_ERROR), LV_PART_MAIN);
        }
    }
}

// Timer callback to update WiFi status and run Blynk
void updateWiFiStatusTimer(lv_timer_t *timer) {
    updateWiFiStatus();
    if (WiFi.status() == WL_CONNECTED) {
        Blynk.run();
    }
}
