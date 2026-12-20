/* --- IOManager.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef IO_MANAGER_H
#define IO_MANAGER_H

#include "drivers/peripheral.h"

class IOManager : public Peripheral
{
public:
    IOManager(const char *managerName);
    virtual ~IOManager();

    virtual bool begin() = 0;
    virtual void update() = 0;
    virtual void stop() = 0;

    bool isInitialized() const;

protected:
    bool _initialized;
};

#endif // IO_MANAGER_H