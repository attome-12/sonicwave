/* --- IOManager.cpp --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#include "core/io_manager.h"

IOManager::IOManager(const char *managerName)
    : Peripheral(managerName), initialized_(false)
{
}

IOManager::~IOManager()
{
    // Base destructor
}

bool IOManager::isInitialized() const
{
    return initialized_;
}