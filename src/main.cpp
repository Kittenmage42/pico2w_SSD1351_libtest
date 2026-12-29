#include "pico/stdlib.h"
#include "ssd1351.hpp"
#include "map.hpp"
#include <cmath>
#include <cstdio> // snprintf
#include "hardware/structs/rosc.h"
#include "strolch.h"
#include "strolch_small.h"
#include "joystick.hpp"

int main() {
    stdio_init_all();
    
    int counter = 0;

    sleep_ms(100);

    SSD1351::Pins pins{18,  19,   17, 20, 21};
                    // sck, mosi, cs, dc, rst
                    /*  
                        SSD1351:        PICO
                        VCC         ->  3V3
                        GND         ->  GND
                        SCK  (CLK)  ->  GP18
                        MOSI (DIN)  ->  GP19
                        CS          ->  GP17
                        DC          ->  GP20
                        RST         ->  GP21
                    */  
    SSD1351 disp(spi0, pins);
    disp.begin();

    Joystick joystick(26, 27, 22); // xPin, yPin, buttonPin

//    Snake snake({64, 64}, 4); // Startposition (x,y) + Startlaenge

    disp.clear(SSD1351::rgb565(0, 0, 0));
    disp.drawImageAlpha(0, 0, 128, 128, Strolch);
    disp.drawString(4, 4, "SNAKE", SSD1351::rgb565(40, 200, 40), 3);
    disp.drawString(16, 100, "GAME", SSD1351::rgb565(40, 200, 40), 3);
    disp.show();
    
    // --- Warten auf Button-Druck ---
    while (!joystick.isButtonPressed()) {
        sleep_ms(20); // CPU schläft, kein Busy-Wait
    }

    // Entprellung + warten bis losgelassen, damit der Startklick
    // nicht sofort als erste Spielaktion durchschlägt
    sleep_ms(50);
    while (joystick.isButtonPressed()) {
        sleep_ms(20);
    }

    while(true) {
        disp.clear(SSD1351::rgb565(0, 0, 0));
        
        disp.drawLine(64, 64, map(joystick.readX(), 0, 4096, 0, 128), map(joystick.readY(), 0, 4096, 0, 128), SSD1351::rgb565(255, 255, 255));

        if (joystick.isButtonPressed()) {
            printf("Button pressed! \n");
            disp.fillRect(map(joystick.readX(), 0, 4096, 0, 128) - 4,
                          map(joystick.readY(), 0, 4096, 0, 128) - 4,
                          8,
                          8,
                          SSD1351::rgb565(255, 255, 255));
        }

        disp.show();
        sleep_ms(20);
    };
    
    return 0;
}
