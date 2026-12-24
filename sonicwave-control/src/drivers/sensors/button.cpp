/* --- Button.cpp --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#include "drivers/sensors/button.h"

Button::Button(const char *name, int pinNumber, uint32_t debounceMs)
    : Sensor(name, pinNumber),
      currentState_(false),
      lastState_(false),
      lastChangeTime_(0),
      debounceMs_(debounceMs)
{
    pinMode(pin_, INPUT_PULLUP);
    // Lecture initiale
    currentState_ = (digitalRead(pin_) == LOW); // LOW = appuyé avec PULLUP
    lastState_ = currentState_;
}

Button::~Button()
{
}

bool Button::read()
{
    // Lecture directe sans debounce
    return (digitalRead(pin_) == LOW);
}

bool Button::isPressed() const
{
    return currentState_;
}

bool Button::wasPressed() const
{
    return currentState_ && !lastState_;
}

bool Button::wasReleased() const
{
    return !currentState_ && lastState_;
}

void Button::update()
{
    bool reading = (digitalRead(pin_) == LOW);
    uint32_t now = millis();

    // Debounce
    if (reading != lastState_)
    {
        lastChangeTime_ = now;
    }

    if ((now - lastChangeTime_) > debounceMs_)
    {
        if (reading != currentState_)
        {
            currentState_ = reading;
        }
    }

    lastState_ = reading;
}
