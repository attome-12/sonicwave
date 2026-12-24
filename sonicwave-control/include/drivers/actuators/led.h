/* --- Led.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef LED_H
#define LED_H
#include <Arduino.h>
#include "drivers/actuators/actuator.h"

class Led
{
public:
    Led() = default;
    ~Led() = default;

    void init(uint8_t pin, bool inv);
    void on();
    void off();
    void toggle();
    void blink(int del);
    void test();

private:
    uint8_t pin_;
    bool status_;

    // LED behavior
    // false    : ON at 1
    // true     : ON at 0
    uint8_t onLevel_;
};

#endif // LED_H
