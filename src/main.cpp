#include <Arduino.h>
#include <Vehicle.h>
#include <Heater.h>
#include <DisplayManager.h>
#include <Images.h>
#include <Config.h>
#include <U8g2lib.h>
#include <Wire.h>
#include <AceButton.h>

using namespace ace_button;

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, OLED_SCL, OLED_SDA);

// Initializing the objects
Vehicle myCar("Volkswagen", "Touareg", {kVehicleLogo, LOGO_WIDTH, LOGO_HEIGHT}, 12.6f);
Heater myHeater;
DisplayManager displayManager(u8g2);

// Button configuration based on measured ADC values
static const uint16_t LEVELS[] = {
  BTN_LEVEL_1,    // Button 0 (idx 0)
  BTN_LEVEL_2,    // Button 1 (idx 1)
  BTN_LEVEL_OPEN  // No button (idx 2)
};

static const uint8_t NUM_LEVELS = sizeof(LEVELS) / sizeof(LEVELS[0]);
static const uint8_t NUM_BUTTONS = 2;

AceButton b1(nullptr, 0);
AceButton b2(nullptr, 1);
AceButton* const BUTTONS[NUM_BUTTONS] = { &b1, &b2 };

LadderButtonConfig buttonConfig(BUTTON_PIN, NUM_LEVELS, LEVELS, NUM_BUTTONS, BUTTONS);

DisplayManager::Screen currentScreen = DisplayManager::Screen::HEATER;
bool needsRefresh = true; // Start true to draw initial state

void handleButtonEvent(AceButton* button, uint8_t eventType, uint8_t buttonState) {
    uint8_t id = button->getPin();
    
    // Switch screens when the button is RELEASED (as long as it wasn't a long press)
    if (eventType == AceButton::kEventReleased) {
        if (id == 0 && currentScreen != DisplayManager::Screen::VEHICLE) {
            currentScreen = DisplayManager::Screen::VEHICLE;
            needsRefresh = true;
        } else if (id == 1 && currentScreen != DisplayManager::Screen::HEATER) {
            currentScreen = DisplayManager::Screen::HEATER;
            needsRefresh = true;
        }
    } 
    else if (eventType == AceButton::kEventLongPressed) {
        if (id == 0) {
            if (myHeater.turnOn()) needsRefresh = true;
        } else if (id == 1) {
            if (myHeater.turnOff()) needsRefresh = true;
        }
    }
}

void setup() {
    Serial.begin(115200);
    
    if (!u8g2.begin()) {
        Serial.println("CRITICAL: OLED initialization failed! Rebooting in 5s...");
        delay(5000);
        ESP.restart();
    }

    // Configure buttons
    ButtonConfig* config = &buttonConfig;
    config->setEventHandler(handleButtonEvent);
    config->setFeature(ButtonConfig::kFeatureLongPress);
    config->setFeature(ButtonConfig::kFeatureSuppressAfterLongPress);
    
    // Tuning the timing
    config->setLongPressDelay(BTN_LONG_PRESS_MS);
    config->setClickDelay(BTN_CLICK_MS);
    
    displayManager.showBoot({kVehicleLogo, LOGO_WIDTH, LOGO_HEIGHT});
    
    // Initial setup for heater
    myHeater.setTemp(22);
    myHeater.setRadio(true);
    myHeater.setState(Heater::State::HEATING); 
    needsRefresh = true;
}

void loop() {
    // Always poll buttons
    b1.check();
    b2.check();

    // Only update display if something actually changed
    if (needsRefresh) {
        displayManager.render(currentScreen, myCar, myHeater);
        needsRefresh = false;
    }
}
