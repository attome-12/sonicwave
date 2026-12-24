/* --- LinkPC.cpp --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#include "drivers/link_pc.h"

LinkPC::LinkPC()
{
    baud_ = Config::DEFAULT_BAUD;
    synced_ = false;
}

LinkPC::~LinkPC()
{
    stop();
}

bool LinkPC::begin(const OutputManager &outputManager, uint32_t baud)
{
    baud_ = baud;
    outputManager_ = outputManager;
    Serial.begin(baud_);

    // Attendre que le port série soit prêt (timeout 2s)
    uint32_t start = millis();
    while (!Serial && (millis() - start < Config::SERIAL_READY_TIMEOUT_MS))
    {
        delay(10);
    }

    return waitForSync();
}

void LinkPC::update()
{
    // Lire les données série disponibles
    if (Serial.available() > 0)
    {
        // Lit la chaîne de caractères jusqu'à un retour à la ligne
        String receivedString = Serial.readStringUntil('\n');
        receivedString.trim(); // Nettoie les espaces/retours chariot

        if (receivedString.length() == 0)
            return;

        if (receivedString == "SYN")
        {
            Serial.println("SYNACK");
            outputManager_.handleMessage(receivedString);
        }
        else if (receivedString == "ACK")
        {
            synced_ = true;
            outputManager_.handleMessage(receivedString);
        }
        else
        {
            outputManager_.handleMessage(receivedString);
        }
    }
}

void LinkPC::stop()
{
    synced_ = false;
}

bool LinkPC::send(const String &message)
{
    if (!synced_)
        return false;

    Serial.println(message);
    return true;
}

bool LinkPC::send(const char *message)
{
    if (!synced_)
        return false;

    Serial.println(message);
    return true;
}

bool LinkPC::waitForSync(uint32_t timeout)
{
    uint32_t start = millis();
    while (!synced_ && (millis() - start < timeout))
    {
        update();
        delay(10);
    }
    return synced_;
}

bool LinkPC::isLinked() const
{
    return synced_;
}

void LinkPC::setSync(bool linked)
{
    synced_ = linked;
}