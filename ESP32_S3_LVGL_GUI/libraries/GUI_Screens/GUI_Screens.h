#ifndef GUI_SCREENS_H
#define GUI_SCREENS_H

#include <Arduino.h>
#include "lvgl.h"

// Global screen variables
extern lv_obj_t *currentScreen;
extern lv_obj_t *clockLabel;
extern lv_obj_t *zoneLabels[3];

// Screen creation functions
void createStartupScreen();
void createHomeScreen();
void createRelayScreen(int zone);

#endif // GUI_SCREENS_H
