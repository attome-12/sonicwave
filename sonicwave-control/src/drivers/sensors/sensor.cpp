/* --- Sensor.cpp --- */

/* ------------------------------------------
author: Matt
date: 20/11/2026
------------------------------------------ */

#include "drivers/sensors/sensor.h"
#include "drivers/peripheral.h"

Sensor::Sensor(const char *sensorName, int pinNumber)
    : Peripheral(sensorName), pin(pinNumber)
{
    // Constructor
}

int Sensor::getValue()
{
    return value;
}