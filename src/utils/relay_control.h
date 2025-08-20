#ifndef RELAY_CONTROL_H
#define RELAY_CONTROL_H

#include <Arduino.h>
#include "lvgl.h"

// Define relay control pins
#define RELAY1_PIN 12
#define RELAY2_PIN 13
#define RELAY3_PIN 14
#define RELAY4_PIN 15

// Global variables for relay states
extern bool relayStates[4];
extern lv_obj_t *relaySwitches[4];
extern lv_obj_t *statusIndicators[4];
extern lv_obj_t *masterSwitch;

// Relay control functions
void initializeRelayPins();
void setRelayState(int relayNum, bool state);
void setAllRelays(bool state);

#endif // RELAY_CONTROL_H
