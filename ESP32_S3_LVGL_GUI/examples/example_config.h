/*
 * Example Configuration for ESP32-S3 LVGL GUI
 * 
 * This is an example configuration file showing typical settings
 * for common hardware combinations.
 * 
 * Copy this file to your sketch folder as 'config.h' and modify as needed.
 */

#ifndef CONFIG_H
#define CONFIG_H

// =============================================================================
// EXAMPLE 1: ESP32-S3 with ILI9341 Display and XPT2046 Touch
// =============================================================================

// WiFi Configuration
#define WIFI_SSID "MyHomeWiFi"
#define WIFI_PASSWORD "MySecurePassword123"
#define WIFI_TIMEOUT_MS 15000

// Blynk Configuration
#define BLYNK_TEMPLATE_ID "TMPL1a2b3c4d"
#define BLYNK_TEMPLATE_NAME "ESP32_Light_Control"
#define BLYNK_AUTH_TOKEN "abcd1234efgh5678ijkl9012mnop3456"

// Hardware Configuration - ILI9341 320x240 Display
#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240

// Relay pins (modify based on your board layout)
#define RELAY_PIN_1 12
#define RELAY_PIN_2 13
#define RELAY_PIN_3 14
#define RELAY_PIN_4 15

// Display pins for ILI9341 (SPI)
#define TFT_CS    5   // Chip select control pin
#define TFT_DC    2   // Data Command control pin
#define TFT_RST   4   // Reset pin (could connect to RST pin)
#define TFT_MOSI  23  // SPI MOSI
#define TFT_SCLK  18  // SPI SCLK
#define TFT_MISO  19  // SPI MISO (optional for display)

// Touch pins for XPT2046 (SPI)
#define TOUCH_CS_PIN 21
#define TOUCH_IRQ_PIN 22

// Time Configuration (UTC+7 for Bangkok/Jakarta)
#define NTP_SERVER "pool.ntp.org"
#define GMT_OFFSET_SEC (7 * 3600)     // UTC+7
#define DAYLIGHT_OFFSET_SEC 0         // No daylight saving

// UI Configuration
#define INACTIVITY_TIMEOUT_MS 30000   // 30 seconds
#define DISPLAY_BUFFER_LINES 8        // Conservative for 320x240

// Enable features
#define ENABLE_BLYNK true
#define ENABLE_WIFI true
#define ENABLE_NTP true
#define ENABLE_INACTIVITY_TIMEOUT true

// Driver selection
#define USE_TFT_ESPI
#define USE_XPT2046

// Debug
#define SERIAL_BAUD_RATE 115200
#define DEBUG_ENABLED true

// =============================================================================
// EXAMPLE 2: ESP32-S3 with larger 480x320 Display
// =============================================================================

/*
// Uncomment this section for larger displays

// Hardware Configuration - 480x320 Display
#undef SCREEN_WIDTH
#undef SCREEN_HEIGHT
#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 320

// Larger buffer for better performance
#undef DISPLAY_BUFFER_LINES
#define DISPLAY_BUFFER_LINES 16

// Different pin configuration if needed
#undef TFT_CS
#undef TFT_DC
#define TFT_CS    15
#define TFT_DC    2
*/

// =============================================================================
// EXAMPLE 3: Custom Pin Configuration
// =============================================================================

/*
// Uncomment and modify for custom hardware

// Custom relay pins
#undef RELAY_PIN_1
#undef RELAY_PIN_2
#undef RELAY_PIN_3
#undef RELAY_PIN_4
#define RELAY_PIN_1 16
#define RELAY_PIN_2 17
#define RELAY_PIN_3 25
#define RELAY_PIN_4 26

// Custom display pins
#undef TFT_CS
#undef TFT_DC
#undef TFT_RST
#define TFT_CS    33
#define TFT_DC    27
#define TFT_RST   32

// Custom touch pins
#undef TOUCH_CS_PIN
#undef TOUCH_IRQ_PIN
#define TOUCH_CS_PIN 14
#define TOUCH_IRQ_PIN 35
*/

// =============================================================================
// TIMEZONE EXAMPLES
// =============================================================================

/*
// Common timezone configurations:

// Pacific Standard Time (PST) - UTC-8
#define GMT_OFFSET_SEC (-8 * 3600)
#define DAYLIGHT_OFFSET_SEC (1 * 3600)

// Eastern Standard Time (EST) - UTC-5
#define GMT_OFFSET_SEC (-5 * 3600)
#define DAYLIGHT_OFFSET_SEC (1 * 3600)

// Central European Time (CET) - UTC+1
#define GMT_OFFSET_SEC (1 * 3600)
#define DAYLIGHT_OFFSET_SEC (1 * 3600)

// Japan Standard Time (JST) - UTC+9
#define GMT_OFFSET_SEC (9 * 3600)
#define DAYLIGHT_OFFSET_SEC 0

// Australian Eastern Standard Time (AEST) - UTC+10
#define GMT_OFFSET_SEC (10 * 3600)
#define DAYLIGHT_OFFSET_SEC (1 * 3600)
*/

#endif // CONFIG_H
