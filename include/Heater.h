#pragma once

#include <Arduino.h>
#include <U8g2lib.h>
#include <Config.h>
#include <Vehicle.h> // For Bitmap struct
#include <Images.h>

class Heater {
public:
    enum class State {
        OFF,
        HEATING,
        VENTILATING
    };

    Heater() : m_temp(0), m_state(State::OFF) {}

    void setTemp(int temp) { m_temp = temp; }
    void setState(State state) { m_state = state; }

    int getTemp() const { return m_temp; }
    State getState() const { return m_state; }

    void display(U8G2& u8g2) const {
        u8g2.clearBuffer();
        
        // Draw Header
        u8g2.setFont(STATUS_FONT);
        u8g2.drawStr(0, 10, "Heater Status");
        u8g2.drawHLine(0, 12, SCREEN_WIDTH);

        // Draw Temperature
        char tempStr[16];
        snprintf(tempStr, sizeof(tempStr), "Coolant: %dC", m_temp);
        u8g2.drawStr(HEATER_TEMP_X, HEATER_TEMP_Y, tempStr);

        // Draw Status Text
        const char* statusText = "OFF";
        if (m_state == State::HEATING) statusText = "HEATING";
        else if (m_state == State::VENTILATING) statusText = "VENTILATING";

        u8g2.drawStr(HEATER_STATUS_X, HEATER_STATUS_Y, "Status:");
        u8g2.drawStr(HEATER_STATUS_X + 50, HEATER_STATUS_Y, statusText);

        // Draw Icon
        if (m_state == State::HEATING) {
            u8g2.drawXBMP(HEATER_ICON_X, HEATER_ICON_Y, 16, 16, kFlameIcon);
        } else if (m_state == State::VENTILATING) {
            u8g2.drawXBMP(HEATER_ICON_X, HEATER_ICON_Y, 16, 16, kVentilationIcon);
        }

        u8g2.sendBuffer();
    }

private:
    int m_temp;
    State m_state;
};
