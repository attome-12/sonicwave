/* --- Peripheral.cpp --- */

/* ------------------------------------------
author: Matt
date: 20/11/2026
------------------------------------------ */

#include "drivers/peripheral.h"

Peripheral::Peripheral(const char *peripheralName)
    : name_(peripheralName), ready_(false) {}

Peripheral::~Peripheral()
{
    // Destructor
}

const char *Peripheral::getName()
{
    return name_;
}

bool Peripheral::isReady()
{
    return ready_;
}
