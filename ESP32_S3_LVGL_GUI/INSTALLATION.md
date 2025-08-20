# Installation Guide - ESP32-S3 LVGL GUI

This guide will help you set up and run the ESP32-S3 LVGL GUI project on your hardware.

## 📋 Prerequisites

### Hardware Required

- ESP32-S3 development board (with PSRAM recommended)
- LVGL-compatible display (320x240 or 480x320)
- Touch controller (resistive or capacitive)
- 4x relay modules
- Breadboard and jumper wires
- 5V power supply (for relays)

### Software Required

- Arduino IDE 2.0+ or PlatformIO
- USB cable for programming
- Blynk IoT mobile app

## 🔧 Step-by-Step Installation

### Step 1: Install Arduino IDE and Board Support

1. **Download Arduino IDE 2.0+** from [arduino.cc](https://www.arduino.cc/en/software)

2. **Install ESP32 Board Package**:

   - Open Arduino IDE
   - Go to `File > Preferences`
   - Add this URL to "Additional Board Manager URLs":
     ```
     https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
     ```
   - Go to `Tools > Board > Boards Manager`
   - Search for "ESP32" and install "esp32 by Espressif Systems"

3. **Select Your Board**:
   - Go to `Tools > Board > ESP32 Arduino`
   - Select "ESP32S3 Dev Module" or your specific board

### Step 2: Install Required Libraries

Install these libraries through `Tools > Manage Libraries`:

```
1. LVGL by kisvegabor (version 8.3+)
2. Blynk by Volodymyr Shymanskyy (version 1.0+)
3. TFT_eSPI by Bodmer (for SPI displays)
4. XPT2046_Touchscreen by Paul Stoffregen (for resistive touch)
```

**Alternative libraries for different hardware**:

- `Arduino_GFX` instead of TFT_eSPI
- `FT6236` or `GT911` libraries for capacitive touch

### Step 3: Hardware Wiring

#### Basic Wiring Example (ESP32-S3 + ILI9341 + XPT2046)

```
ESP32-S3 Pin    →    Component
─────────────────────────────────
GPIO 18         →    Display SCLK & Touch SCLK
GPIO 23         →    Display MOSI & Touch MOSI
GPIO 19         →    Display MISO & Touch MISO
GPIO 5          →    Display CS
GPIO 21         →    Touch CS
GPIO 22         →    Touch IRQ
GPIO 2          →    Display DC
GPIO 4          →    Display RST
GPIO 12         →    Relay 1 IN
GPIO 13         →    Relay 2 IN
GPIO 14         →    Relay 3 IN
GPIO 15         →    Relay 4 IN
3.3V            →    Display VCC & Touch VCC
5V              →    Relay VCC
GND             →    All GND pins
```

#### Power Considerations

- ESP32-S3 and display: 3.3V
- Relays: Usually 5V (check your relay specifications)
- Use external 5V supply for relays if controlling high-power devices

### Step 4: Configure the Project

1. **Download the Project**:

   - Copy the entire `ESP32_S3_LVGL_GUI` folder to your Arduino sketches directory

2. **Configure Hardware Settings**:

   - Copy `examples/example_config.h` to `config.h`
   - Edit `config.h` with your specific settings:

     ```cpp
     // WiFi credentials
     #define WIFI_SSID "YourWiFiName"
     #define WIFI_PASSWORD "YourWiFiPassword"

     // Blynk auth token (get from Blynk app)
     #define BLYNK_AUTH_TOKEN "YourBlynkAuthToken"

     // Adjust pins if different from example
     #define RELAY_PIN_1 12
     #define RELAY_PIN_2 13
     // ... etc
     ```

3. **Configure Display Driver** (if using TFT_eSPI):
   - Find your TFT_eSPI library folder (usually in `Documents/Arduino/libraries/TFT_eSPI/`)
   - Edit `User_Setup.h` or create a custom setup file
   - Example for ILI9341:
     ```cpp
     #define ILI9341_DRIVER
     #define TFT_CS   5
     #define TFT_DC   2
     #define TFT_RST  4
     #define TFT_MOSI 23
     #define TFT_SCLK 18
     #define TFT_MISO 19
     #define TOUCH_CS 21
     #define SPI_FREQUENCY  27000000
     ```

### Step 5: Set Up Blynk App

1. **Install Blynk IoT App**:

   - Download from App Store (iOS) or Google Play (Android)
   - Create a free account

2. **Create New Template**:

   - Tap "New Template"
   - Name: "ESP32 Light Control"
   - Hardware: "ESP32"
   - Connection Type: "WiFi"

3. **Add Virtual Pins**:

   - V0: Switch widget labeled "Master Switch"
   - V1: Switch widget labeled "Light 1"
   - V2: Switch widget labeled "Light 2"
   - V3: Switch widget labeled "Light 3"
   - V4: Switch widget labeled "Light 4"

4. **Get Auth Token**:
   - Copy the auth token from template settings
   - Paste it into your `config.h` file

### Step 6: Upload and Test

1. **Connect ESP32-S3** to your computer via USB

2. **Select Correct Port**:

   - Go to `Tools > Port` and select your ESP32-S3 port

3. **Upload the Sketch**:

   - Click the upload button in Arduino IDE
   - Wait for compilation and upload to complete

4. **Monitor Serial Output**:
   - Open `Tools > Serial Monitor`
   - Set baud rate to 115200
   - You should see initialization messages

### Step 7: Test Functionality

1. **Display Test**:

   - You should see the startup screen with clock
   - Touch the screen to navigate to the home screen

2. **WiFi Test**:

   - Check the WiFi icon in the corner
   - Green = connected, Red = disconnected

3. **Relay Test**:

   - Navigate to a zone control screen
   - Toggle switches and verify relay LEDs/clicking sounds
   - **⚠ WARNING**: Don't connect AC loads until you've verified safe operation

4. **Blynk Test**:
   - Open your Blynk app
   - Control switches remotely
   - Verify they sync with the display

## 🐛 Common Issues and Solutions

### Display Issues

**Blank/White Screen**:

- Check wiring connections
- Verify display driver configuration
- Ensure adequate power supply

**Garbled Display**:

- Wrong display driver selected
- Incorrect SPI pins
- SPI frequency too high

### Touch Issues

**Touch Not Responding**:

- Check touch controller wiring
- Verify touch library installation
- Calibrate touch if needed

**Inaccurate Touch**:

- Touch calibration required
- Check for electrical interference
- Verify touch controller type

### WiFi Issues

**Won't Connect**:

- Double-check SSID and password
- Ensure 2.4GHz network (ESP32 doesn't support 5GHz)
- Try moving closer to router

**Frequent Disconnections**:

- Check power supply stability
- Reduce WiFi power saving
- Check for interference

### Blynk Issues

**Can't Connect to Blynk**:

- Verify auth token is correct
- Check internet connectivity
- Ensure Blynk app is properly configured

**Controls Don't Sync**:

- Check virtual pin assignments
- Verify Blynk template configuration
- Monitor serial output for errors

### Compilation Errors

**Library Not Found**:

- Install missing libraries through Library Manager
- Check library versions (some may be incompatible)

**Memory Issues**:

- Enable PSRAM in board settings
- Reduce display buffer size in config.h
- Use smaller fonts or images

## 📚 Additional Resources

- [ESP32-S3 Datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf)
- [LVGL Documentation](https://docs.lvgl.io/)
- [TFT_eSPI Library](https://github.com/Bodmer/TFT_eSPI)
- [Blynk Documentation](https://docs.blynk.io/)
- [Arduino ESP32 Guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/)

## 🆘 Getting Help

If you encounter issues:

1. **Check Serial Monitor** for error messages
2. **Verify Wiring** against the diagrams
3. **Test Components Individually** (display, touch, relays separately)
4. **Check Library Versions** for compatibility
5. **Search Forums** for similar issues
6. **Create Minimal Test** to isolate the problem

## ⚡ Safety Warning

**⚠ IMPORTANT**: When connecting relays to AC mains power:

- Use proper electrical safety practices
- Install appropriate fuses/breakers
- Use proper gauge wire for the load
- Consider hiring a qualified electrician
- Test thoroughly with low-voltage loads first
- Never work on live circuits

This project is for educational purposes. The authors are not responsible for any damage or injury resulting from improper use.
