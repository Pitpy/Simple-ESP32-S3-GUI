#ifndef WIFI_UTILS_H
#define WIFI_UTILS_H

#include <WiFi.h>
#include "lvgl.h"

// Global variables
extern lv_obj_t *wifiStatusIcon;

// WiFi utility functions
void updateWiFiStatus();
void updateWiFiStatusTimer(lv_timer_t *timer);

#endif // WIFI_UTILS_H
