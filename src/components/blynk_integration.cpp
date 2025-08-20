#include "blynk_integration.h"
#include "../utils/relay_control.h"
#include "../utils/activity_manager.h"

// Blynk and WiFi credentials
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "YOUR_WIFI_SSID";      // Replace with your WiFi SSID
char pass[] = "YOUR_WIFI_PASSWORD";  // Replace with your WiFi password

// Blynk virtual pin handlers
BLYNK_WRITE(V0) { // Master control
    int state = param.asInt();
    resetInactivityTimer();
    setAllRelays(state);
}

BLYNK_WRITE(V1) { // Relay 1
    int state = param.asInt();
    resetInactivityTimer();
    setRelayState(1, state);
}

BLYNK_WRITE(V2) { // Relay 2
    int state = param.asInt();
    resetInactivityTimer();
    setRelayState(2, state);
}

BLYNK_WRITE(V3) { // Relay 3
    int state = param.asInt();
    resetInactivityTimer();
    setRelayState(3, state);
}

BLYNK_WRITE(V4) { // Relay 4
    int state = param.asInt();
    resetInactivityTimer();
    setRelayState(4, state);
}

// Update Blynk with current states
void updateBlynk() {
    Blynk.virtualWrite(V0, relayStates[0] && relayStates[1] && relayStates[2] && relayStates[3]);
    Blynk.virtualWrite(V1, relayStates[0]);
    Blynk.virtualWrite(V2, relayStates[1]);
    Blynk.virtualWrite(V3, relayStates[2]);
    Blynk.virtualWrite(V4, relayStates[3]);
}

// Initialize Blynk connection
void initializeBlynk() {
    Blynk.config(auth);
    if (Blynk.connect()) {
        Serial.println("Connected to Blynk");
    } else {
        Serial.println("Failed to connect to Blynk");
    }
}
