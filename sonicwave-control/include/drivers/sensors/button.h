/* --- Button.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>
#include "drivers/sensors/sensor.h"

class Button : public Sensor
{
public:
    Button(const char *name, int pinNumber, uint32_t debounceMs = 50);
    ~Button();

    bool read();              // Lit l'état (true = appuyé)
    bool isPressed() const;
    bool wasPressed() const;  // Front montant
    bool wasReleased() const; // Front descendant
    void update();            // Met à jour l'état interne (debounce)

private:
    bool currentState_;
    bool lastState_;
    uint32_t lastChangeTime_;
    uint32_t debounceMs_;
};

#endif // BUTTON_H
