/* --- Led.cpp --- */

/* ------------------------------------------
author: Matt
date: 20/11/2026
------------------------------------------ */

#include "drivers/actuators/led.h"

void Led::init(uint8_t pin, bool onLevel)
{
    onLevel_ = onLevel;
    pin_ = pin;
    pinMode(pin, OUTPUT);
    off();
};

void Led::on()
{
    digitalWrite(pin_, onLevel_);
    status_ = true;
};

void Led::off()
{
    digitalWrite(pin_, !onLevel_);
    status_ = false;
};

void Led::toggle()
{
    if (status_)
    {
        on();
    }
    else
    {
        off();
    }
};

void Led::blink(int d)
{
    on();
    delay(d);
    off();
    delay(d);
};

void Led::test()
{
// OK in morse code : _ _ _ | _ . _

    int dot = 100;
    int dash = 300;
    
    // OK in morse code
    on();
    delay(dash);
    off();
    delay(dot);

    on();
    delay(dash);
    off();
    delay(dot);

    on();
    delay(dash);
    off();


    delay(dash);


    on();
    delay(dash);
    off();
    delay(dot);

    on();
    delay(dot);
    off();
    delay(dot);

    on();
    delay(dash);
    off();
};