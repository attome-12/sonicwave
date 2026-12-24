/* --- main.cpp --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#include "app/app.h"
#include "core/config.h"

App app;

void setup()
{
    delay(Config::STARTUP_DELAY_MS);
    
    if (!app.init()) {
        // Erreur d'initialisation - clignotement rapide LED_BUILTIN
        pinMode(Config::PIN_STATUS_LED, OUTPUT);
        while (true) {
            digitalWrite(Config::PIN_STATUS_LED, Config::STATUS_LED_ON_LEVEL);
            delay(Config::ERROR_BLINK_MS);
            digitalWrite(Config::PIN_STATUS_LED, !Config::STATUS_LED_ON_LEVEL);
            delay(Config::ERROR_BLINK_MS);
        }
    }
}

void loop()
{
    app.run();
}