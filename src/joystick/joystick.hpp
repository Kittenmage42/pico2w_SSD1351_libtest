#pragma once

#include <cstdint>
#include "hardware/gpio.h"
#include "hardware/adc.h"

class Joystick {
public:
    // xPin/yPin muessen GPIO26, GPIO27 oder GPIO28 sein (ADC0-ADC2)
    Joystick(uint8_t xPin, uint8_t yPin, uint8_t buttonPin);

    // Liefert den Rohwert (0-4095, 12-bit ADC) der jeweiligen Achse
    uint16_t readX();
    uint16_t readY();

    bool isButtonPressed();

private:
    uint8_t xPin;
    uint8_t yPin;
    uint8_t buttonPin;

    uint8_t xChannel;
    uint8_t yChannel;

    // Hilfsfunktion: GPIO-Nummer (26-28) -> ADC-Kanal (0-2)
    static uint8_t pinToAdcChannel(uint8_t pin);
};