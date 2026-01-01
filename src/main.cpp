#include <Arduino.h>
#include <Vehicle.h>
#include <Heater.h>
#include <Images.h>
#include <Config.h>
#include <U8g2lib.h>
#include <Wire.h>

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, OLED_SCL, OLED_SDA);

// Initializing the objects
Vehicle myCar("Volkswagen", "Touareg", {kVehicleLogo, LOGO_WIDTH, LOGO_HEIGHT}, 12.6f);
Heater myHeater;

/**
 * Displays a centered logo and branding text for the duration specified in Config.h.
 */
void showBootScreen(U8G2& u8g2, const Bitmap& logo) {
    u8g2.clearBuffer();
    
    const uint8_t logoX = (SCREEN_WIDTH - logo.width) / 2;
    const uint8_t logoY = (SCREEN_HEIGHT - logo.height) / 2 - 10; // Shift up slightly
    
    if (logo.isValid()) {
        u8g2.drawXBMP(logoX, logoY, logo.width, logo.height, logo.data);
    }
    
    // Bottom centered branding
    u8g2.setFont(BOOT_FONT);
    const char* kBootText = "FreeTelestart";
    const uint8_t textWidth = u8g2.getStrWidth(kBootText);
    const uint8_t textX = (SCREEN_WIDTH - textWidth) / 2;
    
    u8g2.drawStr(textX, SCREEN_HEIGHT - 2, kBootText);
    u8g2.sendBuffer();
    
    delay(BOOT_SCREEN_DELAY);
}

void setup() {
    Serial.begin(115200);
    
    if (!u8g2.begin()) {
        Serial.println("OLED allocation failed");
        for(;;); 
    }
    
    showBootScreen(u8g2, {kVehicleLogo, LOGO_WIDTH, LOGO_HEIGHT});
    
    // Initial setup for heater
    myHeater.setTemp(22);
    myHeater.setState(Heater::State::OFF);
    myHeater.display(u8g2);
}

void loop() {
    // Non-blocking timing loop using interval from Config.h
    static unsigned long lastUpdate = 0;

    if (millis() - lastUpdate >= VOLTAGE_UPDATE_INTERVAL) {
        // Simulate some state changes for demonstration
        static int step = 0;
        step++;

        if (step % 3 == 0) {
            myHeater.setState(Heater::State::HEATING);
            myHeater.setTemp(myHeater.getTemp() + 5);
        } else if (step % 3 == 1) {
            myHeater.setState(Heater::State::VENTILATING);
            myHeater.setTemp(myHeater.getTemp() - 2);
        } else {
            myHeater.setState(Heater::State::OFF);
        }

        if (myHeater.getTemp() > 90) myHeater.setTemp(20);
        if (myHeater.getTemp() < 0) myHeater.setTemp(20);

        myHeater.display(u8g2);
        
        lastUpdate = millis();
    }
}
