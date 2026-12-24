/* --- App.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef APP_H
#define APP_H

#include "drivers/link_pc.h"
#include "services/output_manager.h"
// #include "services/input_manager.h"

class App
{
public:
    App();
    ~App();

    bool init();
    void run();
    void stop();

private:
    LinkPC linkPC_;
    OutputManager outputManager_;
    // InputManager inputManager_;
    bool running_;
};

#endif // APP_H