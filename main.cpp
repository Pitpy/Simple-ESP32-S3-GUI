#include <lvgl.h>
#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>

// Include all the modular components
#include "src/screens/startup_screen.h"
#include "src/screens/home_screen.h"
#include "src/screens/relay_screen.h"
#include "src/components/blynk_integration.h"
#include "src/components/ui_theme.h"
#include "src/utils/relay_control.h"
#include "src/utils/wifi_utils.h"
#include "src/utils/activity_manager.h"
#include "src/utils/time_utils.h"
#include "src/fonts/noto_sans_lao_20.h"

// Global screen tracking
lv_obj_t *currentScreen = NULL;

void setup() {
    // Initialize serial communication
    Serial.begin(115200);
    Serial.println("Starting ESP32-S3 LVGL GUI with modular structure...");
    
    // Initialize relay pins
    initializeRelayPins();
    
    // Connect to WiFi
    WiFi.begin(ssid, pass);
    Serial.print("Connecting to WiFi");
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nConnected to WiFi");
        Serial.print("IP address: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println("\nFailed to connect to WiFi");
    }
    
    // Initialize Blynk
    initializeBlynk();
    
    // Initialize LVGL (this part depends on your display setup)
    // lv_init();
    // display_init(); // You need to implement this based on your display
    
    // Initialize time (configure your timezone and NTP)
    configTime(0, 0, "pool.ntp.org"); // Adjust for your timezone
    
    // Create startup screen
    createStartupScreen();
    
    // Create timer to update clock (1 second interval)
    lv_timer_create(updateClock, 1000, NULL);
    
    // Create timer to update WiFi status and run Blynk (1 second interval)
    lv_timer_create(updateWiFiStatusTimer, 1000, NULL);
    
    // Create timer to check for inactivity (1 second interval)
    inactivityTimer = lv_timer_create(checkInactivity, 1000, NULL);
    
    // Initialize inactivity timer
    resetInactivityTimer();
    
    Serial.println("ESP32-S3 LVGL GUI initialized successfully!");
    Serial.println("Features:");
    Serial.println("- Noto Sans Lao font support added");
    Serial.println("- Modular code structure with separate screens and components");
    Serial.println("- Utility functions organized in dedicated files");
    Serial.println("- Dark theme with consistent styling");
    Serial.println("- Blynk integration for remote control");
    Serial.println("- WiFi status monitoring");
    Serial.println("- Inactivity timeout management");
}

void loop() {
    // Handle LVGL tasks
    lv_timer_handler();
    
    // Run Blynk
    Blynk.run();
    
    // Small delay to prevent watchdog issues
    delay(5);
}
