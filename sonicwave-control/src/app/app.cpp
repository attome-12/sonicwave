/* --- App.cpp --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#include "app.h"

App::App()
    : _linkPC(),
      _outputManager(),
      _inputManager(),
      _running(false)
{
}

App::~App()
{
    stop();
}

bool App::init()
{
    // Initialiser LinkPC
    if (!_linkPC.begin())
    {
        return false;
    }

    // Attendre la synchronisation avec le PC
    if (!_linkPC.waitForSync())
    {
        return false;
    }

    // Initialiser OutputManager
    if (!_outputManager.begin())
    {
        return false;
    }

    // // Initialiser InputManager
    // if (!_inputManager.begin())
    // {
    //     return false;
    // }

    // // Configurer les callbacks InputManager -> LinkPC pour envoyer les événements au PC
    // _inputManager.onButtonChange([this](uint8_t index, bool pressed)
    //                              {
    //     String msg = "BTN:" + String(index) + ":" + (pressed ? "1" : "0");
    //     _linkPC.send(msg); });

    // _inputManager.onPotChange([this](uint8_t index, int value)
    //                           {
    //     String msg = "POT:" + String(index) + ":" + String(value);
    //     _linkPC.send(msg); });

    // Exemple: ajouter quelques périphériques (à adapter selon le hardware)
    // _outputManager.addLed(LED_BUILTIN);
    // _inputManager.addButton("BTN1", D1);
    // _inputManager.addPot("POT1", A0);

    _running = true;
    return true;
}

void App::run()
{
    if (!_running)
        return;

    // Boucle principale non-bloquante
    _linkPC.update();
    // _outputManager.update();
    _inputManager.update();

    // Petit délai pour ne pas saturer le CPU
    delay(1);
}

void App::stop()
{
    _running = false;

    _linkPC.stop();
    _outputManager.stop();
    _inputManager.stop();
}