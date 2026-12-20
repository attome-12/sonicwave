/* --- OutputManager.cpp --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#include "services/output_manager.h"

OutputManager::OutputManager() : IOManager("OutputManager")
{

}

OutputManager::~OutputManager()
{
    stop();
}

bool OutputManager::begin()
{
    // Initialiser le display
    _display.init();
    _bpmLed.begin();

    _initialized = true;
    return true;
}

void OutputManager::stop()
{
    _initialized = false;
}

void OutputManager::setDrumPattern()
{
    // TODO : Set drum pattern on display
}

void OutputManager::handleMessage(const String &msg)
{
    // TODO : Handle messages from LinkPC
}

