/* --- App.h --- */

/* ------------------------------------------
Author: Matt
Date: 02/12/2026
------------------------------------------ */

#ifndef APP_H
#define APP_H

#include "services/audio_engine.h"
#include "services/drum_kit.h"
#include "services/sequencer.h"
#include "services/event_queue.h"
#include "drivers/link_esp.h"

class App {
public:
    App();
    ~App();

    int run();

private:
    DrumKit drumKit_;
    Sequencer sequencer_;
    EventQueue logQueue_;
    LinkESP linkEsp_;
    AudioEngine audioEngine_;
};

#endif // APP_H
