#include "activity_manager.h"
#include <Arduino.h>

// Forward declaration - will be resolved by including startup_screen.h in main
extern void createStartupScreen();

// Global variables
unsigned long lastActivityTime = 0;
bool isStartupScreen = true;
lv_timer_t *inactivityTimer = NULL;

// Reset inactivity timer
void resetInactivityTimer() {
    lastActivityTime = millis();
}

// Check for inactivity and return to startup screen if needed
void checkInactivity(lv_timer_t *timer) {
    if (isStartupScreen) return; // Don't timeout on startup screen
    
    unsigned long currentTime = millis();
    if (currentTime - lastActivityTime > INACTIVITY_TIMEOUT) {
        createStartupScreen();
    }
}
