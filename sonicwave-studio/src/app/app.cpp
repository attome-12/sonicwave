/* --- App.cpp --- */

/* ------------------------------------------
author: Matt
date: 02/12/2026
------------------------------------------ */

#include "app/app.h"

#include <cstdio>
#include <string>
#include <iostream>

App::App()
    : drumKit_()
    , sequencer_()
    , logQueue_()
    , linkEsp_()
    , audioEngine_()
{
    // Connexion des références aux singletons possédés par App,
    // établie une seule fois au démarrage.
    audioEngine_.setDrumKit(drumKit_);
    audioEngine_.setSequencer(sequencer_);
    audioEngine_.setEventQueue(logQueue_);

    sequencer_.setDrumKit(drumKit_);
    sequencer_.setEventQueue(logQueue_);
}

App::~App()
{
    // Destruction dans l'ordre inverse de la déclaration :
    // audioEngine_ est détruit en premier (dernier déclaré),
    // ce qui stoppe le device audio et rejoint le thread logger
    // avant que drumKit_, sequencer_, logQueue_, linkEsp_ ne le soient.
}

int App::run()
{
    // Initialisation du moteur audio avec les références aux singletons
    if (!audioEngine_.start())
    {
        std::fprintf(stderr, "Impossible de démarrer le moteur audio\n");
        return 1;
    }

    std::string line;
    while (std::getline(std::cin, line) && line != "q") {}

    audioEngine_.stop();
    return 0;
}