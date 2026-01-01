#pragma once

#include <Arduino.h>
#include <U8g2lib.h>
#include <Config.h>

// Grouping bitmap data with its dimensions for cleaner code
struct Bitmap {
    const uint8_t* data;
    uint8_t width;
    uint8_t height;

    // Helper to check if the bitmap is valid
    [[nodiscard]] bool isValid() const { return data != nullptr && width > 0 && height > 0; }
};

class Vehicle {
public:
    explicit Vehicle(const String& make, const String& model, Bitmap logo, float initialBatteryVoltage)
        : m_make(make), m_model(model), m_logo(logo), m_batteryVoltage(initialBatteryVoltage) {}

    // Getters
    [[nodiscard]] String getMake() const { return m_make; }
    [[nodiscard]] String getModel() const { return m_model; }
    [[nodiscard]] float getBatteryVoltage() const { return m_batteryVoltage; }

    // Setters
    void setBatteryVoltage(float voltage) {
        if (voltage >= 0.0f) {
            m_batteryVoltage = voltage;
        }
    }

    void display(U8G2& u8g2) const {
        u8g2.clearBuffer();
        
        uint8_t textOffset = 0;
        if (m_logo.isValid()) {
            u8g2.drawXBMP(0, 0, m_logo.width, m_logo.height, m_logo.data);
            textOffset = m_logo.width + VEHICLE_PADDING;
        }

        u8g2.setFont(STATUS_FONT);
        u8g2.drawStr(textOffset, VEHICLE_LINE_HEIGHT, m_make.c_str());
        u8g2.drawStr(textOffset, VEHICLE_LINE_HEIGHT * 2, m_model.c_str());

        char voltStr[10];
        snprintf(voltStr, sizeof(voltStr), "%.1fV", m_batteryVoltage);
        u8g2.drawStr(0, VEHICLE_BATTERY_Y, "Batt:");
        u8g2.drawStr(40, VEHICLE_BATTERY_Y, voltStr);

        u8g2.sendBuffer();
    }

private:
    String m_make;
    String m_model;
    Bitmap m_logo;
    float m_batteryVoltage;
};
