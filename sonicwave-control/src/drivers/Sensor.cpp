/* --- Sensor.cpp --- */

/* ------------------------------------------
author: Matt
date: 20/11/2026
------------------------------------------ */

#include "Sensor.h"
#include "Peripheral.h"

Sensor::Sensor(const char* sensorName, int pinNumber) 
: Peripheral(sensorName), pin(pinNumber) {
        // Constructor
    }

int Sensor::getValue() {
    return value;
}