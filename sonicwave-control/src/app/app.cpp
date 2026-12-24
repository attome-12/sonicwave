/* --- App.cpp --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#include "app/app.h"
#include "core/config.h"

App::App()
{
    running_ = false;
    linkPC_ = LinkPC();
    outputManager_ = OutputManager();
    // inputManager_ = InputManager();
}

App::~App()
{
    stop();
}

bool App::init()
{
    // Initialiser OutputManager
    if (!outputManager_.begin())
    {
        return false;
    }

    // Initialiser LinkPC
    if (!linkPC_.begin(outputManager_))
    {
        return false;
    }

    // // Initialiser InputManager
    // if (!inputManager_.begin())
    // {
    //     return false;
    // }

    // // Configurer les callbacks InputManager -> LinkPC pour envoyer les événements au PC
    // inputManager_.onButtonChange([this](uint8_t index, bool pressed)
    //                              {
    //     String msg = "BTN:" + String(index) + ":" + (pressed ? "1" : "0");
    //     linkPC_.send(msg); });

    // inputManager_.onPotChange([this](uint8_t index, int value)
    //                           {
    //     String msg = "POT:" + String(index) + ":" + String(value);
    //     linkPC_.send(msg); });

    // Exemple: ajouter quelques périphériques (à adapter selon le hardware)
    // outputManager_.addLed(LED_BUILTIN);
    // inputManager_.addButton("BTN1", D1);
    // inputManager_.addPot("POT1", A0);

    running_ = true;
    return true;
}

void App::run()
{
    if (!running_)
        return;

    // Boucle principale non-bloquante
    linkPC_.update();

    // Petit délai pour ne pas saturer le CPU
    delay(Config::LOOP_DELAY_MS);
}

void App::stop()
{
    running_ = false;

    linkPC_.stop();
    outputManager_.stop();
    // inputManager_.stop();
}