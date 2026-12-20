/* --- Led.cpp --- */

/* ------------------------------------------
author: Matt
date: 20/11/2026
------------------------------------------ */

#include "drivers/actuators/led.h"

Led::Led(uint8_t pin) : Actuator("LED"), _pin(pin)
{
    // Constructor
}

Led::~Led()
{
    // Destructor
}

void Led::begin()
{
    pinMode(_pin, OUTPUT);
    _status = false;
};

void Led::allumeLed()
{
    digitalWrite(_pin, HIGH);
    _status = true;
};

void Led::eteintLed()
{
    digitalWrite(_pin, LOW);
    _status = false;
};

void Led::toggleLed()
{
    if (_status)
    {
        eteintLed();
    }
    else
    {
        allumeLed();
    }
};

void Led::clignoterLed(int d)
{
    allumeLed();
    delay(d);
    eteintLed();
};