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

    Heater() : m_temp(0), m_state(State::OFF), m_radioOn(true) {}

    bool setTemp(int temp) { 
        if (m_temp != temp) {
            m_temp = temp; 
            return true;
        }
        return false;
    }

    bool setState(State state) { 
        if (m_state != state) {
            m_state = state; 
            return true;
        }
        return false;
    }

    bool setRadio(bool on) { 
        if (m_radioOn != on) {
            m_radioOn = on; 
            return true;
        }
        return false;
    }

    bool turnOn() { 
        return setState(State::HEATING);
    }
    
    bool turnOff() { 
        return setState(State::OFF);
    }

    int getTemp() const { return m_temp; }
    State getState() const { return m_state; }
    bool isRadioOn() const { return m_radioOn; }

private:
    int m_temp;
    State m_state;
    bool m_radioOn;
};
