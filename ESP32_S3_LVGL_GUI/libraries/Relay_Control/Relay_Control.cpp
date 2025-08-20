#include "Relay_Control.h"
#include "UI_Theme.h"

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
    
    Serial.println("Relay pins initialized:");
    Serial.print("  Relay 1: GPIO ");
    Serial.println(RELAY1_PIN);
    Serial.print("  Relay 2: GPIO ");
    Serial.println(RELAY2_PIN);
    Serial.print("  Relay 3: GPIO ");
    Serial.println(RELAY3_PIN);
    Serial.print("  Relay 4: GPIO ");
    Serial.println(RELAY4_PIN);
}

// Function to update relay state
void setRelayState(int relayNum, bool state) {
    if (relayNum < 1 || relayNum > 4) {
        Serial.print("Error: Invalid relay number: ");
        Serial.println(relayNum);
        return;
    }
    
    relayStates[relayNum-1] = state;
    digitalWrite(RELAY1_PIN + (relayNum-1), state ? HIGH : LOW);
    
    Serial.print("Relay ");
    Serial.print(relayNum);
    Serial.print(" set to ");
    Serial.println(state ? "ON" : "OFF");
    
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
                                state ? lv_color_hex(COLOR_SUCCESS) : lv_color_hex(COLOR_INDICATOR_OFF), 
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
    Serial.print("Setting all relays to ");
    Serial.println(state ? "ON" : "OFF");
    
    for (int i = 0; i < 4; i++) {
        setRelayState(i + 1, state);
    }
}
