/* --- Peripheral.cpp --- */

/* ------------------------------------------
author: Matt
date: 20/11/2026
------------------------------------------ */

#include "Peripheral.h"

Peripheral::Peripheral(const char* peripheralName)
    : name(peripheralName), ready(false) {}

Peripheral::~Peripheral() {
    // Destructor
}

const char* Peripheral::getName() {
    return name;
}

bool Peripheral::isReady() {
    return ready;
}

