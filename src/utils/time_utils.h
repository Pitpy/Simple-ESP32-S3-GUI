#ifndef TIME_UTILS_H
#define TIME_UTILS_H

#include "lvgl.h"
#include "time.h"

// Global variables
extern struct tm timeinfo;
extern char timeStr[64];
extern lv_obj_t *clockLabel;

// Time utility functions
void updateClock(lv_timer_t *timer);

#endif // TIME_UTILS_H
