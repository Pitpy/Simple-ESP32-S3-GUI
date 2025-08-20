#ifndef ACTIVITY_MANAGER_H
#define ACTIVITY_MANAGER_H

#include "lvgl.h"

// Inactivity timeout (30 seconds)
#define INACTIVITY_TIMEOUT 30000

// Global variables
extern unsigned long lastActivityTime;
extern bool isStartupScreen;
extern lv_timer_t *inactivityTimer;

// Activity management functions
void resetInactivityTimer();
void checkInactivity(lv_timer_t *timer);

#endif // ACTIVITY_MANAGER_H
