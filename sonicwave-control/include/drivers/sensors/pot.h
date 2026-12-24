/* --- Pot.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef POT_H
#define POT_H

#include <Arduino.h>
#include "drivers/sensors/sensor.h"

class Pot : public Sensor
{
public:
    Pot(const char *name, int pinNumber);
    ~Pot();

    int read();                                // Lit la valeur brute (0-1023)
    int readMapped(int minVal, int maxVal);    // Lit et mappe vers [minVal, maxVal]
    int getValue() const;                      // Dernière valeur lue
    bool hasChanged(int threshold = 5) const;  // Vérifie si valeur a changé significativement
    void update();                             // Met à jour la valeur interne

private:
    int lastValue_;
    int currentValue_;
};

#endif // POT_H
