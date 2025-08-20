#include "time_utils.h"

// Global variables
struct tm timeinfo;
char timeStr[64];
lv_obj_t *clockLabel = NULL;

// Timer callback to update the clock
void updateClock(lv_timer_t *timer) {
    if (!getLocalTime(&timeinfo)) {
        if (clockLabel) {
            lv_label_set_text(clockLabel, "00:00:00");
        }
        return;
    }
    
    // Format time
    strftime(timeStr, sizeof(timeStr), "%H:%M:%S", &timeinfo);
    if (clockLabel) {
        lv_label_set_text(clockLabel, timeStr);
    }
}
