/* --- Button.cpp --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#include "drivers/sensors/button.h"

Button::Button(const char* name, int pinNumber)
    : Sensor(name, pinNumber),
      _currentState(false),
      _lastState(false),
      _lastChangeTime(0)
{
    pinMode(pin, INPUT_PULLUP);
    // Lecture initiale
    _currentState = (digitalRead(pin) == LOW); // LOW = appuyé avec PULLUP
    _lastState = _currentState;
}

Button::~Button()
{
}

bool Button::read()
{
    // Lecture directe sans debounce
    return (digitalRead(pin) == LOW);
}

bool Button::isPressed() const
{
    return _currentState;
}

bool Button::wasPressed() const
{
    return _currentState && !_lastState;
}

bool Button::wasReleased() const
{
    return !_currentState && _lastState;
}

void Button::update()
{
    bool reading = (digitalRead(pin) == LOW);
    uint32_t now = millis();

    // Debounce
    if (reading != _lastState) {
        _lastChangeTime = now;
    }

    if ((now - _lastChangeTime) > DEBOUNCE_MS) {
        if (reading != _currentState) {
            _currentState = reading;
        }
    }

    _lastState = reading;
}