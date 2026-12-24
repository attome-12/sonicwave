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

class LinkPC
{
public:
    LinkPC();
    ~LinkPC();

    bool begin(const OutputManager &outputManager, uint32_t baud = Config::DEFAULT_BAUD);
    void update();
    void stop();

    // Envoi
    bool send(const String &message);
    bool send(const char *message);

    // Protocole sync
    bool waitForSync(uint32_t timeout = Config::SYNC_TIMEOUT_MS);

    bool isLinked() const;
    void setSync(bool synced);

private:
    OutputManager outputManager_;
    uint32_t baud_;
    bool synced_;
};

#endif // LINKPC_H