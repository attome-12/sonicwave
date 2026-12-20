/* --- Pot.cpp --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#include "drivers/sensors/pot.h"

Pot::Pot(const char* name, int pinNumber)
    : Sensor(name, pinNumber),
      _lastValue(0),
      _currentValue(0)
{
    pinMode(pin, INPUT);
    // Lecture initiale
    _currentValue = analogRead(pin);
    _lastValue = _currentValue;
    value = _currentValue; // Hérité de Sensor
}

Pot::~Pot()
{
}

int Pot::read()
{
    _currentValue = analogRead(pin);
    value = _currentValue;
    return _currentValue;
}

int Pot::readMapped(int minVal, int maxVal)
{
    read();
    // Map 0-1023 vers [minVal, maxVal]
    return map(_currentValue, 0, 1023, minVal, maxVal);
}

int Pot::getValue() const
{
    return _currentValue;
}

bool Pot::hasChanged(int threshold) const
{
    return abs(_currentValue - _lastValue) > threshold;
}

void Pot::update()
{
    _lastValue = _currentValue;
    _currentValue = analogRead(pin);
    value = _currentValue;
}