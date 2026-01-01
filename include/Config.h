#pragma once

// Fonts
#define BOOT_FONT u8g2_font_9x15_tf
#define STATUS_FONT u8g2_font_6x13_tf

// Hardware Pins
#define OLED_SCL 10
#define OLED_SDA 2

// Display Dimensions
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Timings (ms)
#define BOOT_SCREEN_DELAY 2000
#define VOLTAGE_UPDATE_INTERVAL 5000

// Vehicle Display Layout
#define VEHICLE_LINE_HEIGHT 15
#define VEHICLE_PADDING 10
#define VEHICLE_BATTERY_Y 55

// Logo Dimensions
#define LOGO_WIDTH 40
#define LOGO_HEIGHT 40

// Heater Display Layout
#define HEATER_TEMP_X 10
#define HEATER_TEMP_Y 30
#define HEATER_STATUS_X 10
#define HEATER_STATUS_Y 55
#define HEATER_ICON_X 90
#define HEATER_ICON_Y 20
