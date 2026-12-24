/* --- Pot.cpp --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#include "drivers/sensors/pot.h"

Pot::Pot(const char *name, int pinNumber)
    : Sensor(name, pinNumber),
      lastValue_(0),
      currentValue_(0)
{
    pinMode(pin_, INPUT);
    // Lecture initiale
    currentValue_ = analogRead(pin_);
    lastValue_ = currentValue_;
    value_ = currentValue_; // Hérité de Sensor
}

Pot::~Pot()
{
}

int Pot::read()
{
    currentValue_ = analogRead(pin_);
    value_ = currentValue_;
    return currentValue_;
}

int Pot::readMapped(int minVal, int maxVal)
{
    read();
    // Map 0-1023 vers [minVal, maxVal]
    return map(currentValue_, 0, 1023, minVal, maxVal);
}

int Pot::getValue() const
{
    return currentValue_;
}

bool Pot::hasChanged(int threshold) const
{
    return abs(currentValue_ - lastValue_) > threshold;
}

void Pot::update()
{
    lastValue_ = currentValue_;
    currentValue_ = analogRead(pin_);
    value_ = currentValue_;
}
