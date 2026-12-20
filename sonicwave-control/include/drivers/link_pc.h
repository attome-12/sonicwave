/* --- LinkPC.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef LINKPC_H
#define LINKPC_H

#include <Arduino.h>

#include "core/config.h"
#include "services/output_manager.h"
#include "drivers/peripheral.h"

class LinkPC : public Peripheral
{
public:
    LinkPC();
    ~LinkPC();

    bool begin(uint32_t baud = DEFAULT_BAUD, OutputManager outputMgr);
    void update();
    void stop();

    // Callbacks pour messages reçus (avec contexte pour supporter lambdas)
    using MessageCallback = void (*)(const String &, void *context);
    void onMessage(MessageCallback cb, void *context = nullptr);

    // Envoi
    bool send(const String &message);
    bool send(const char *message);

    // Protocole sync
    bool waitForSync(uint32_t timeout = 5000);
    bool isSynced() const;

private:
    OutputManager _outputMgr;
    uint32_t _baud;
    MessageCallback _messageCallback;
    void *_callbackContext;
    bool _synced;
    uint32_t _lastActivity;
    String _rxBuffer;
};

#endif // LINKPC_H