#include "joystick.hpp"

uint8_t Joystick::pinToAdcChannel(uint8_t pin) {
    // GP26 -> 0, GP27 -> 1, GP28 -> 2
    return pin - 26;
}

Joystick::Joystick(uint8_t xPin, uint8_t yPin, uint8_t buttonPin)
    : xPin(xPin), yPin(yPin), buttonPin(buttonPin) {

    adc_init(); // einmalig noetig, mehrfacher Aufruf ist unproblematisch

    adc_gpio_init(xPin);
    adc_gpio_init(yPin);
    xChannel = pinToAdcChannel(xPin);
    yChannel = pinToAdcChannel(yPin);

    gpio_init(buttonPin);
    gpio_set_dir(buttonPin, GPIO_IN);
    gpio_pull_up(buttonPin); // typisch fuer aktiv-low Button ohne externen Pull-up
}

uint16_t Joystick::readX() {
    adc_select_input(xChannel);
    return adc_read();
}

uint16_t Joystick::readY() {
    adc_select_input(yChannel);
    return adc_read();
}

bool Joystick::isButtonPressed() {
    return !gpio_get(buttonPin); // aktiv-low
}