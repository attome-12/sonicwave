/* --- LinkPC.cpp --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#include "drivers/link_pc.h"

LinkPC::LinkPC()
    : Peripheral("LinkPC"),
      _baud(DEFAULT_BAUD),
      _messageCallback(nullptr),
      _callbackContext(nullptr),
      _synced(false),
      _lastActivity(0),
      _rxBuffer("")
{
}

LinkPC::~LinkPC()
{
    stop();
}

bool LinkPC::begin(uint32_t baud, OutputManager outputMgr)
{
    _baud = baud;
    _outputMgr = outputMgr;
    Serial.begin(_baud);

    // Attendre que le port série soit prêt (timeout 2s)
    uint32_t start = millis();
    while (!Serial && (millis() - start < 2000)) {
        delay(10);
    }

    return true;
}

void LinkPC::update()
{
    // Lire les données série disponibles
    while (Serial.available() > 0) {
        char c = Serial.read();

        // TODO : GIVE MESSAGE TO OUTPUTMGR
    }
}

void LinkPC::stop()
{
    _synced = false;
}

bool LinkPC::send(const String& message)
{
    if (!_synced) return false;

    Serial.println(message);
    return true;
}

bool LinkPC::send(const char* message)
{
    if (!_synced) return false;

    Serial.println(message);
    return true;
}

bool LinkPC::waitForSync(uint32_t timeout)
{
    uint32_t start = millis();
    while (!_synced && (millis() - start < timeout)) {

        // TODO : INIT HANDSHAKES

        delay(10);
    }
    return _synced;
}

bool LinkPC::isSynced() const
{
    return _synced;
}