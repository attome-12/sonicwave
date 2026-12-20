/* --- OutputManager.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef OUTPUT_MANAGER_H
#define OUTPUT_MANAGER_H

#include "core/io_manager.h"
#include "drivers/actuators/display.h"
#include "drivers/actuators/led.h"

class OutputManager : public IOManager
{
public:
    OutputManager();
    ~OutputManager();

    bool begin() override;
    // void update() override;
    void stop() override;

    void handleMessage(const String &msg);

private:
    Display _display;
    Led _bpmLed;
};

#endif // OUTPUT_MANAGER_H