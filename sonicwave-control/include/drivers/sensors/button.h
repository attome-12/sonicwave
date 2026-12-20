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
    Button(const char* name, int pinNumber);
    ~Button();

    bool read();        // Lit l'état (true = appuyé)
    bool isPressed() const;
    bool wasPressed() const;  // Front montant
    bool wasReleased() const; // Front descendant
    void update();      // Met à jour l'état interne (debounce)

private:
    bool _currentState;
    bool _lastState;
    uint32_t _lastChangeTime;
    static const uint32_t DEBOUNCE_MS = 50;
};

#endif // BUTTON_H