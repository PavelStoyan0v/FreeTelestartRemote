#pragma once

// Fonts
#define BOOT_FONT u8g2_font_9x15_tf
#define STATUS_FONT u8g2_font_6x13_tf

// Hardware Pins
#define OLED_SCL 10
#define OLED_SDA 2
#define BUTTON_PIN 1

// Button Voltage Levels (Precisely measured)
#define BTN_LEVEL_1 463
#define BTN_LEVEL_2 1400
#define BTN_LEVEL_OPEN 4095

// Button Timings
#define BTN_LONG_PRESS_MS 700   // Time to trigger long press (faster)
#define BTN_CLICK_MS 300        // Max time for a double-click (not used yet, but good for stability)

// Display Dimensions
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Timings (ms)
#define BOOT_SCREEN_DELAY 2000
#define VOLTAGE_UPDATE_INTERVAL 5000

// Status Bar Layout (Icons 10x10)
#define STATUS_BAR_HEIGHT 14
#define ICON_PADDING 4
#define ICON_RADIO_X (SCREEN_WIDTH - 10)
#define ICON_FLAME_X (ICON_RADIO_X - 10 - ICON_PADDING)
#define ICON_VENT_X  (ICON_FLAME_X - 10 - ICON_PADDING)

// Vehicle Display Layout
#define VEHICLE_LINE_HEIGHT 20
#define VEHICLE_PADDING 10
#define VEHICLE_BATTERY_Y 60

// Logo Dimensions
#define LOGO_WIDTH 40
#define LOGO_HEIGHT 40

// Heater Display Layout
#define HEATER_TEMP_X 5
#define HEATER_TEMP_Y 35
#define HEATER_STATUS_X 5
#define HEATER_STATUS_Y 58
#define HEATER_ICON_X 90
#define HEATER_ICON_Y 25
