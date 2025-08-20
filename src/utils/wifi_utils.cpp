#include "wifi_utils.h"
#include <BlynkSimpleEsp32.h>

// Global variable
lv_obj_t *wifiStatusIcon = NULL;

// Update WiFi status indicator
void updateWiFiStatus() {
    if (wifiStatusIcon) {
        if (WiFi.status() == WL_CONNECTED) {
            lv_label_set_text(wifiStatusIcon, LV_SYMBOL_WIFI);
            lv_obj_set_style_text_color(wifiStatusIcon, lv_color_hex(0x00FF00), LV_PART_MAIN);
        } else {
            lv_label_set_text(wifiStatusIcon, LV_SYMBOL_WARNING);
            lv_obj_set_style_text_color(wifiStatusIcon, lv_color_hex(0xFF0000), LV_PART_MAIN);
        }
    }
}

// Timer callback to update WiFi status and run Blynk
void updateWiFiStatusTimer(lv_timer_t *timer) {
    updateWiFiStatus();
    Blynk.run();
}
