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
    [[nodiscard]] Bitmap getLogo() const { return m_logo; }

    // Setters
    bool setBatteryVoltage(float voltage) {
        if (voltage >= 0.0f && m_batteryVoltage != voltage) {
            m_batteryVoltage = voltage;
            return true;
        }
        return false;
    }

private:
    String m_make;
    String m_model;
    Bitmap m_logo;
    float m_batteryVoltage;
};
