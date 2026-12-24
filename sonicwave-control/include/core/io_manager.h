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

    bool isInitialized() const;

protected:
    bool initialized_;
};

#endif // IO_MANAGER_H