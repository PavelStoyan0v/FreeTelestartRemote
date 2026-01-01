#pragma once

#include <U8g2lib.h>
#include <Config.h>
#include <Vehicle.h>
#include <Heater.h>
#include <Images.h>

class DisplayManager {
public:
    enum class Screen {
        VEHICLE,
        HEATER
    };

    explicit DisplayManager(U8G2& u8g2) : m_u8g2(u8g2) {}

    /**
     * Shows the boot screen with logo and branding.
     */
    void showBoot(const Bitmap& logo) {
        m_u8g2.clearBuffer();
        
        const uint8_t logoX = (SCREEN_WIDTH - logo.width) / 2;
        const uint8_t logoY = (SCREEN_HEIGHT - logo.height) / 2 - 10;
        
        if (logo.isValid()) {
            m_u8g2.drawXBMP(logoX, logoY, logo.width, logo.height, logo.data);
        }
        
        m_u8g2.setFont(BOOT_FONT);
        const char* text = "FreeTelestart";
        const uint8_t textX = (SCREEN_WIDTH - m_u8g2.getStrWidth(text)) / 2;
        m_u8g2.drawStr(textX, SCREEN_HEIGHT - 2, text);
        
        m_u8g2.sendBuffer();
        delay(BOOT_SCREEN_DELAY);
    }

    /**
     * Renders the active screen including the status bar.
     */
    void render(Screen screen, const Vehicle& vehicle, const Heater& heater) {
        m_u8g2.clearBuffer();
        
        drawStatusBar(heater);
        
        if (screen == Screen::VEHICLE) {
            drawVehicleContent(vehicle);
        } else {
            drawHeaterContent(heater);
        }
        
        m_u8g2.sendBuffer();
    }

private:
    U8G2& m_u8g2;

    void drawStatusBar(const Heater& heater) {
        m_u8g2.drawHLine(0, STATUS_BAR_HEIGHT - 1, SCREEN_WIDTH);
        
        // Forced ON for now as requested
        m_u8g2.drawXBMP(ICON_RADIO_X, 2, 10, 10, kRadioWaveIcon);
        m_u8g2.drawXBMP(ICON_FLAME_X, 2, 10, 10, kFlameIcon);
        m_u8g2.drawXBMP(ICON_VENT_X, 2, 10, 10, kVentilationIcon);
    }

    void drawVehicleContent(const Vehicle& vehicle) {
        uint8_t textOffset = 0;
        Bitmap logo = vehicle.getLogo();
        
        if (logo.isValid()) {
            m_u8g2.drawXBMP(0, STATUS_BAR_HEIGHT + 2, logo.width, logo.height, logo.data);
            textOffset = logo.width + VEHICLE_PADDING;
        }

        m_u8g2.setFont(STATUS_FONT);
        m_u8g2.drawStr(textOffset, STATUS_BAR_HEIGHT + VEHICLE_LINE_HEIGHT, vehicle.getMake().c_str());
        m_u8g2.drawStr(textOffset, STATUS_BAR_HEIGHT + VEHICLE_LINE_HEIGHT * 2, vehicle.getModel().c_str());

        char voltStr[16];
        snprintf(voltStr, sizeof(voltStr), "Batt: %.1fV", vehicle.getBatteryVoltage());
        m_u8g2.drawStr(0, VEHICLE_BATTERY_Y, voltStr);
    }

    void drawHeaterContent(const Heater& heater) {
        m_u8g2.setFont(STATUS_FONT);
        m_u8g2.drawStr(0, STATUS_BAR_HEIGHT + 10, "Heater System");

        char tempStr[16];
        snprintf(tempStr, sizeof(tempStr), "Coolant: %dC", heater.getTemp());
        m_u8g2.drawStr(HEATER_TEMP_X, HEATER_TEMP_Y, tempStr);

        const char* statusText = "OFF";
        Heater::State state = heater.getState();
        if (state == Heater::State::HEATING) statusText = "HEATING";
        else if (state == Heater::State::VENTILATING) statusText = "VENTILATING";

        m_u8g2.drawStr(HEATER_STATUS_X, HEATER_STATUS_Y, "Status:");
        m_u8g2.drawStr(HEATER_STATUS_X + 50, HEATER_STATUS_Y, statusText);
    }
};
