#include "Blynk_Integration.h"
#include "Relay_Control.h"
#include "Activity_Manager.h"

// Blynk virtual pin handlers
BLYNK_WRITE(V0) { // Master control
    int state = param.asInt();
    resetInactivityTimer();
    setAllRelays(state);
    Serial.print("Blynk: Master switch set to ");
    Serial.println(state ? "ON" : "OFF");
}

BLYNK_WRITE(V1) { // Relay 1
    int state = param.asInt();
    resetInactivityTimer();
    setRelayState(1, state);
    Serial.print("Blynk: Relay 1 set to ");
    Serial.println(state ? "ON" : "OFF");
}

BLYNK_WRITE(V2) { // Relay 2
    int state = param.asInt();
    resetInactivityTimer();
    setRelayState(2, state);
    Serial.print("Blynk: Relay 2 set to ");
    Serial.println(state ? "ON" : "OFF");
}

BLYNK_WRITE(V3) { // Relay 3
    int state = param.asInt();
    resetInactivityTimer();
    setRelayState(3, state);
    Serial.print("Blynk: Relay 3 set to ");
    Serial.println(state ? "ON" : "OFF");
}

BLYNK_WRITE(V4) { // Relay 4
    int state = param.asInt();
    resetInactivityTimer();
    setRelayState(4, state);
    Serial.print("Blynk: Relay 4 set to ");
    Serial.println(state ? "ON" : "OFF");
}

// Update Blynk with current states
void updateBlynk() {
    if (WiFi.status() != WL_CONNECTED) return;
    
    bool masterState = relayStates[0] && relayStates[1] && relayStates[2] && relayStates[3];
    Blynk.virtualWrite(V0, masterState);
    Blynk.virtualWrite(V1, relayStates[0]);
    Blynk.virtualWrite(V2, relayStates[1]);
    Blynk.virtualWrite(V3, relayStates[2]);
    Blynk.virtualWrite(V4, relayStates[3]);
}

// Initialize Blynk connection
void initializeBlynk(const char* auth_token) {
    Blynk.config(auth_token);
    if (Blynk.connect()) {
        Serial.println("✓ Connected to Blynk server");
        Serial.println("Virtual Pin Mapping:");
        Serial.println("  V0: Master Switch (all relays)");
        Serial.println("  V1: Relay 1");
        Serial.println("  V2: Relay 2");
        Serial.println("  V3: Relay 3");
        Serial.println("  V4: Relay 4");
    } else {
        Serial.println("✗ Failed to connect to Blynk server");
        Serial.println("Remote control will not be available");
    }
}
