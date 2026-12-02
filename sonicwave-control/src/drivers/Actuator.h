/* --- Actuator.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef ACTUATOR_H
#define ACTUATOR_H
#include "Peripheral.h"

class Actuator : public Peripheral {
public:
    Actuator(const char* actuatorName) : Peripheral(actuatorName) {};
    ~Actuator();
    void off(); //Revenir au repos
private:

};

#endif // ACTUATOR_H

