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
    : drumKit_(), sequencer_(), logQueue_(), linkEsp_(), audioEngine_()
{
    // Connexion des références aux singletons possédés par App,
    // établie une seule fois au démarrage.
    audioEngine_.setDrumKit(drumKit_);
    audioEngine_.setSequencer(sequencer_);
    // audioEngine_.setEventQueue(logQueue_);

    sequencer_.setDrumKit(drumKit_);
    sequencer_.setLinkESP(linkEsp_);
    // sequencer_.setEventQueue(logQueue_);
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
    std::cout << "[STUDIO] Démarrage de l'application ..." << std::endl;
    
    // Connexion au périphérique ESP
    std::cout << "[STUDIO] Connexion au périphérique ESP ..." << std::endl;
    if (!linkEsp_.begin())
    {
        std::cout << "[STUDIO] Impossible de se connecter au périphérique ESP" << std::endl;
        return 1;
    }
    std::cout << "[STUDIO] Connexion au périphérique ESP réussie" << std::endl;
    
    // Initialisation du moteur audio avec les références aux singletons
    std::cout << "[STUDIO] Démarrage du moteur audio ..." << std::endl;
    if (!audioEngine_.start())
    {
        std::cout << "[STUDIO] Impossible de démarrer le moteur audio" << std::endl;
        return 1;
    }
    std::cout << "[STUDIO] Moteur audio démarré." << std::endl;
    
    std::cout << "[STUDIO] Application démarrée. Appuyez sur Ctrl+C pour quitter." << std::endl;

    // logger_ = std::thread(&loggerLoop, this);

    while (true)
    {
        linkEsp_.poll(); // Vérifie les messages du périphérique ESP
    }

    audioEngine_.stop();
    return 0;
}