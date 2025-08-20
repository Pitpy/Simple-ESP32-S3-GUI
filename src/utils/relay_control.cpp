#include "relay_control.h"

// Global variables for relay states
bool relayStates[4] = {false, false, false, false};
lv_obj_t *relaySwitches[4] = {NULL, NULL, NULL, NULL};
lv_obj_t *statusIndicators[4] = {NULL, NULL, NULL, NULL};
lv_obj_t *masterSwitch = NULL;

// Initialize relay pins
void initializeRelayPins() {
    pinMode(RELAY1_PIN, OUTPUT);
    pinMode(RELAY2_PIN, OUTPUT);
    pinMode(RELAY3_PIN, OUTPUT);
    pinMode(RELAY4_PIN, OUTPUT);
    
    // Initialize all relays to OFF
    digitalWrite(RELAY1_PIN, LOW);
    digitalWrite(RELAY2_PIN, LOW);
    digitalWrite(RELAY3_PIN, LOW);
    digitalWrite(RELAY4_PIN, LOW);
}

// Function to update relay state
void setRelayState(int relayNum, bool state) {
    if (relayNum < 1 || relayNum > 4) return;
    
    relayStates[relayNum-1] = state;
    digitalWrite(RELAY1_PIN + (relayNum-1), state ? HIGH : LOW);
    
    // Update the switch visually if it exists
    if (relaySwitches[relayNum-1]) {
        if (state) {
            lv_obj_add_state(relaySwitches[relayNum-1], LV_STATE_CHECKED);
        } else {
            lv_obj_clear_state(relaySwitches[relayNum-1], LV_STATE_CHECKED);
        }
    }
    
    // Update status indicator if it exists
    if (statusIndicators[relayNum-1]) {
        lv_obj_set_style_bg_color(statusIndicators[relayNum-1], 
                                state ? lv_color_hex(0x00FF00) : lv_color_hex(0x505050), 
                                LV_PART_MAIN);
    }
    
    // Update master switch state
    if (masterSwitch) {
        bool allOn = true;
        bool allOff = true;
        
        for (int i = 0; i < 4; i++) {
            if (relayStates[i]) allOff = false;
            else allOn = false;
        }
        
        if (allOn) {
            lv_obj_add_state(masterSwitch, LV_STATE_CHECKED);
        } else if (allOff) {
            lv_obj_clear_state(masterSwitch, LV_STATE_CHECKED);
        } else {
            // Intermediate state - don't change master switch
        }
    }
}

// Function to update all relay states
void setAllRelays(bool state) {
    for (int i = 0; i < 4; i++) {
        setRelayState(i + 1, state);
    }
}
