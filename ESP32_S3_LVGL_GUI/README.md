# ESP32-S3 LVGL GUI - Arduino Sketch

A professional Arduino sketch for ESP32-S3 featuring a modular LVGL-based GUI for light control with Blynk integration.

## 🚀 Features

- **Modern LVGL GUI** with dark theme and smooth navigation
- **4-channel relay control** with individual and master switches
- **Blynk IoT integration** for remote control via smartphone
- **WiFi connectivity** with status monitoring
- **Real-time clock** display with NTP synchronization
- **Inactivity timeout** with automatic return to clock screen
- **Noto Sans Lao font support** for multilingual interfaces
- **Modular architecture** with organized libraries
- **Touch-based navigation** between screens

## 📁 Project Structure

```
ESP32_S3_LVGL_GUI/
├── ESP32_S3_LVGL_GUI.ino    # Main Arduino sketch
├── config.h                 # Configuration file
├── README.md               # This documentation
└── libraries/              # Modular libraries
    ├── GUI_Screens/        # Screen management
    ├── Relay_Control/      # Hardware relay control
    ├── WiFi_Utils/         # WiFi status management
    ├── Blynk_Integration/  # Blynk IoT platform
    ├── Activity_Manager/   # Inactivity handling
    ├── Time_Utils/         # Clock functionality
    └── UI_Theme/          # Consistent styling
```

## 🛠 Hardware Requirements

### ESP32-S3 Development Board

- ESP32-S3 with at least 4MB Flash and 2MB PSRAM
- WiFi capability for Blynk integration

### Display

- LVGL-compatible display (320x480 or 480x320 recommended)
- Common options: ILI9341, ILI9488, ST7789, etc.
- SPI or parallel interface

### Touch Controller

- Resistive (XPT2046) or capacitive (FT6236, GT911) touch
- Connected via SPI or I2C

### Relays

- 4x relay modules (5V or 3.3V compatible)
- Connected to GPIO pins 12, 13, 14, 15 (configurable)

## ⚙ Setup Instructions

### 1. Install Required Libraries

Install these libraries through Arduino Library Manager:

```
- LVGL (version 8.3+)
- Blynk (version 1.0+)
- TFT_eSPI or Arduino_GFX (for display)
- XPT2046_Touchscreen or similar (for touch)
```

### 2. Configure Hardware

1. **Edit `config.h`** with your specific settings:

   - WiFi credentials
   - Blynk auth token
   - GPIO pin assignments
   - Display dimensions
   - Touch controller settings

2. **Wiring Example**:
   ```
   ESP32-S3    Display     Touch       Relays
   --------    -------     -----       ------
   GPIO 18  -> SCLK       SCLK
   GPIO 23  -> MOSI       MOSI
   GPIO 19  -> MISO       MISO
   GPIO 5   -> CS
   GPIO 21  ->            CS
   GPIO 22  ->            IRQ
   GPIO 2   -> DC
   GPIO 4   -> RST
   GPIO 12  ->                        Relay 1
   GPIO 13  ->                        Relay 2
   GPIO 14  ->                        Relay 3
   GPIO 15  ->                        Relay 4
   ```

### 3. Configure Display Driver

Customize the display driver functions in the main sketch:

```cpp
void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
    // Add your display driver code here
    // Example for TFT_eSPI:
    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1,
                     (area->x2 - area->x1 + 1),
                     (area->y2 - area->y1 + 1));
    tft.pushColors((uint16_t*)&color_p->full,
                  (area->x2 - area->x1 + 1) * (area->y2 - area->y1 + 1),
                  true);
    tft.endWrite();
    lv_disp_flush_ready(disp);
}
```

### 4. Configure Touch Input

Implement touch reading in the main sketch:

```cpp
void my_touchpad_read(lv_indev_drv_t *indev_driver, lv_indev_data_t *data) {
    // Add your touch controller code here
    // Example for XPT2046:
    if (ts.tirqTouched() && ts.touched()) {
        TS_Point p = ts.getPoint();
        data->state = LV_INDEV_STATE_PR;
        data->point.x = p.x;
        data->point.y = p.y;
    } else {
        data->state = LV_INDEV_STATE_REL;
    }
}
```

### 5. Setup Blynk App

1. **Install Blynk IoT app** on your smartphone
2. **Create new template** with these virtual pins:
   - V0: Switch widget (Master control)
   - V1: Switch widget (Relay 1)
   - V2: Switch widget (Relay 2)
   - V3: Switch widget (Relay 3)
   - V4: Switch widget (Relay 4)
3. **Get auth token** and update `config.h`

## 🎛 User Interface

### Startup Screen

- **Large clock display** with current time
- **Date information** below clock
- **WiFi status indicator** in top-right corner
- **Tap anywhere** to continue to main menu

### Home Screen

- **Zone selection buttons** for different areas
- **WiFi status** in header
- **Touch navigation** to relay control screens

### Relay Control Screen

- **Master switch** to control all relays at once
- **Individual switches** for each relay (Light 1-4)
- **Status indicators** showing current relay states
- **Back button** to return to home screen

## 🔧 Customization

### Adding More Relays

1. Update `RELAY_PIN_X` definitions in `config.h`
2. Modify relay arrays in `Relay_Control` library
3. Add new virtual pins in Blynk integration

### Changing UI Theme

- Modify color definitions in `UI_Theme/UI_Theme.h`
- Colors are defined as hex values (e.g., `0xFFFFFF` for white)

### Adding New Screens

1. Create new functions in `GUI_Screens` library
2. Add navigation logic in event handlers
3. Update main sketch if needed

### Font Customization

- Use [LVGL Font Converter](https://lvgl.io/tools/fontconverter)
- Convert TTF fonts to C arrays
- Replace font references in screen files

## 🐛 Troubleshooting

### Display Issues

- Check SPI connections and pin definitions
- Verify display driver initialization
- Ensure adequate power supply

### Touch Not Working

- Verify touch controller wiring
- Check touch calibration values
- Test touch controller separately

### WiFi Connection Problems

- Verify SSID and password in `config.h`
- Check signal strength
- Try different WiFi channels

### Blynk Connection Issues

- Verify auth token is correct
- Check internet connectivity
- Ensure Blynk server is accessible

### Memory Issues

- Reduce `DISPLAY_BUFFER_LINES` in `config.h`
- Enable PSRAM if available
- Optimize graphics and fonts

## 📊 Performance Tips

- **Use PSRAM** for better performance with complex graphics
- **Optimize buffer size** based on available memory
- **Reduce animation complexity** if experiencing lag
- **Use appropriate font sizes** to minimize memory usage

## 🔒 Security Notes

- Change default WiFi credentials
- Use strong Blynk auth tokens
- Consider implementing OTA password protection
- Regularly update firmware for security patches

## 📝 License

This project is open source and available under the MIT License.

## 🤝 Contributing

Contributions are welcome! Please feel free to submit pull requests or open issues for bugs and feature requests.

## 📞 Support

For technical support and questions:

- Check the troubleshooting section above
- Review LVGL documentation
- Consult ESP32-S3 datasheet
- Join Arduino and LVGL community forums
