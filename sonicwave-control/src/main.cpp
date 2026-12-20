/* --- main.cpp --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#include "app/app.h"

App app;

void setup()
{
    if (!app.init()) {
        // Erreur d'initialisation - clignotement rapide LED_BUILTIN
        pinMode(LED_BUILTIN, OUTPUT);
        while (true) {
            digitalWrite(LED_BUILTIN, LOW);
            delay(100);
            digitalWrite(LED_BUILTIN, HIGH);
            delay(100);
        }
    }
}

void loop()
{
    app.run();
}