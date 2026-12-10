/* --- Sensor.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef SENSOR_H
#define SENSOR_H
#include "drivers/peripheral.h"

class Sensor : public Peripheral
{
public:
    Sensor(const char *sensorName, int pinNumber);
    ~Sensor();
    int getValue();

protected:
    int value;
    int pin;
};

#endif // SENSOR_H
