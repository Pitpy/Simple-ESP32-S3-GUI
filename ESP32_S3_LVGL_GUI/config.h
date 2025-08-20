/*
 * Configuration file for ESP32-S3 LVGL GUI
 * Copy this to your sketch folder and modify the values as needed
 */

#ifndef CONFIG_H
#define CONFIG_H

// =============================================================================
// WIFI CONFIGURATION
// =============================================================================
#define WIFI_SSID "Your_WiFi_Network"
#define WIFI_PASSWORD "Your_WiFi_Password"
#define WIFI_TIMEOUT_MS 10000  // WiFi connection timeout in milliseconds

// =============================================================================
// BLYNK CONFIGURATION
// =============================================================================
#define BLYNK_TEMPLATE_ID "TMPLXXXXXX"
#define BLYNK_TEMPLATE_NAME "ESP32_Light_Control"
#define BLYNK_AUTH_TOKEN "Your_Blynk_Auth_Token_Here"

// Blynk Virtual Pin Mapping
#define BLYNK_VPIN_MASTER V0    // Master switch (all relays)
#define BLYNK_VPIN_RELAY1 V1    // Individual relay 1
#define BLYNK_VPIN_RELAY2 V2    // Individual relay 2
#define BLYNK_VPIN_RELAY3 V3    // Individual relay 3
#define BLYNK_VPIN_RELAY4 V4    // Individual relay 4

// =============================================================================
// HARDWARE CONFIGURATION
// =============================================================================
// Relay Control Pins (modify based on your wiring)
#define RELAY_PIN_1 12
#define RELAY_PIN_2 13
#define RELAY_PIN_3 14
#define RELAY_PIN_4 15

// Display Configuration
#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 320

// Touch Configuration
#define TOUCH_CS_PIN 21      // Touch controller CS pin
#define TOUCH_IRQ_PIN 22     // Touch controller IRQ pin

// =============================================================================
// TIME CONFIGURATION
// =============================================================================
#define NTP_SERVER "pool.ntp.org"
#define GMT_OFFSET_SEC 0         // GMT offset in seconds (e.g., -8*3600 for PST)
#define DAYLIGHT_OFFSET_SEC 3600 // Daylight saving offset in seconds

// =============================================================================
// UI CONFIGURATION
// =============================================================================
#define INACTIVITY_TIMEOUT_MS 30000  // Return to clock screen after 30 seconds
#define CLOCK_UPDATE_INTERVAL_MS 1000 // Update clock every second
#define WIFI_CHECK_INTERVAL_MS 1000   // Check WiFi status every second

// Display Buffer Size (adjust based on available RAM)
#define DISPLAY_BUFFER_LINES 10  // Buffer for 10 lines of display

// =============================================================================
// DEBUG CONFIGURATION
// =============================================================================
#define SERIAL_BAUD_RATE 115200
#define DEBUG_ENABLED true

// Debug macros
#if DEBUG_ENABLED
  #define DEBUG_PRINT(x) Serial.print(x)
  #define DEBUG_PRINTLN(x) Serial.println(x)
  #define DEBUG_PRINTF(x, ...) Serial.printf(x, __VA_ARGS__)
#else
  #define DEBUG_PRINT(x)
  #define DEBUG_PRINTLN(x)
  #define DEBUG_PRINTF(x, ...)
#endif

// =============================================================================
// FEATURE TOGGLES
// =============================================================================
#define ENABLE_BLYNK true        // Enable/disable Blynk integration
#define ENABLE_WIFI true         // Enable/disable WiFi functionality
#define ENABLE_NTP true          // Enable/disable NTP time synchronization
#define ENABLE_INACTIVITY_TIMEOUT true  // Enable/disable auto-return to clock

// =============================================================================
// DISPLAY DRIVER SELECTION
// =============================================================================
// Uncomment the display driver you're using
// #define USE_TFT_ESPI
// #define USE_ARDUINO_GFX
// #define USE_CUSTOM_DRIVER

// =============================================================================
// TOUCH DRIVER SELECTION
// =============================================================================
// Uncomment the touch controller you're using
// #define USE_XPT2046    // Resistive touch
// #define USE_FT6236     // Capacitive touch
// #define USE_GT911      // Capacitive touch
// #define USE_CUSTOM_TOUCH

#endif // CONFIG_H
