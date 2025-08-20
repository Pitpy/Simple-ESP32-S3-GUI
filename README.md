# ESP32-S3 LVGL GUI - Modular Structure

This project has been refactored to use a clean, modular structure with organized folders and components.

## Project Structure

```
ESP32-S3-GUI/
├── esp32-s3.cpp                    # Original monolithic code (preserved)
├── esp32-s3-refactored.cpp         # New main file using modular structure
├── README.md                       # This documentation
└── src/
    ├── screens/                     # Screen implementations
    │   ├── startup_screen.h/cpp     # Startup/clock screen
    │   ├── home_screen.h/cpp        # Main navigation screen
    │   └── relay_screen.h/cpp       # Relay control screen
    ├── components/                  # Reusable components
    │   ├── blynk_integration.h/cpp  # Blynk IoT integration
    │   └── ui_theme.h/cpp          # UI theming and styling
    ├── utils/                       # Utility functions
    │   ├── relay_control.h/cpp      # Relay hardware control
    │   ├── wifi_utils.h/cpp         # WiFi status management
    │   ├── activity_manager.h/cpp   # Inactivity timeout handling
    │   └── time_utils.h/cpp         # Clock and time functions
    └── fonts/
        └── noto_sans_lao_20.h       # Noto Sans Lao font support
```

## Key Improvements

### 1. Noto Sans Lao Font Integration

- Added support for Google's Noto Sans Lao font
- Font header created with fallback to Montserrat
- To use actual font data, convert TTF using [LVGL Font Converter](https://lvgl.io/tools/fontconverter)

### 2. Modular Architecture

- **Screens**: Each screen (startup, home, relay control) in separate files
- **Components**: Reusable components like Blynk integration and UI theming
- **Utils**: Utility functions organized by purpose (relay control, WiFi, time, etc.)

### 3. Clean Separation of Concerns

- Hardware control isolated in `relay_control.cpp`
- Network functionality in `wifi_utils.cpp` and `blynk_integration.cpp`
- UI styling centralized in `ui_theme.cpp`
- Activity management in `activity_manager.cpp`

## Configuration

### WiFi and Blynk Setup

Edit the credentials in `src/components/blynk_integration.h`:

```cpp
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"
```

And in `blynk_integration.cpp`:

```cpp
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";
```

### Font Configuration

To use actual Noto Sans Lao font:

1. Download from [Google Fonts](https://fonts.google.com/noto/specimen/Noto+Sans+Lao)
2. Convert using [LVGL Font Converter](https://lvgl.io/tools/fontconverter)
3. Replace placeholder in `src/fonts/noto_sans_lao_20.h`

## Hardware Requirements

- ESP32-S3 development board
- LVGL-compatible display
- 4 relay modules connected to pins 12-15
- WiFi connection for Blynk integration

## Usage

### Compilation

Use the new modular main file:

```cpp
// Use esp32-s3-refactored.cpp instead of esp32-s3.cpp
```

### Features

- **Dark Theme**: Consistent styling across all screens
- **Touch Navigation**: Tap to navigate between screens
- **Inactivity Timeout**: Returns to startup screen after 30 seconds
- **WiFi Status**: Visual indicator of connection status
- **Blynk Control**: Remote relay control via Blynk app
- **Real-time Clock**: Displays current time on startup screen

## Virtual Pins (Blynk)

- V0: Master switch (all relays)
- V1: Relay 1 control
- V2: Relay 2 control
- V3: Relay 3 control
- V4: Relay 4 control

## Development Notes

- Original `esp32-s3.cpp` preserved for reference
- All global variables properly declared in headers
- Event handlers organized by screen/component
- Consistent error handling and logging
- Memory management for LVGL objects

## Future Enhancements

- Add more language support with proper Noto Sans Lao font data
- Implement settings screen for WiFi configuration
- Add OTA update capability
- Implement data logging and analytics
- Add more UI animations and transitions
