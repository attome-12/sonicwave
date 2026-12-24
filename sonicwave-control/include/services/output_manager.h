/* --- OutputManager.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef OUTPUT_MANAGER_H
#define OUTPUT_MANAGER_H

#include "core/config.h"
#include "drivers/actuators/display.h"
#include "drivers/actuators/led.h"

class OutputManager
{
public:
    static const uint8_t BASS   = 0b0001;
    static const uint8_t SNARE  = 0b0010;
    static const uint8_t HIHATS = 0b0100;
    static const uint8_t ACTIVE = 0b1000;

    OutputManager();
    ~OutputManager();

    bool begin();
    void stop();

    void handleMessage(const String &msg);

    void testLEDs();
    void testDisplay();

    void setDrumPattern(const uint8_t *pattern, uint8_t length = Config::TOTAL_STEPS);
    void setStep(uint8_t step, uint8_t mask);
    void addInstrument(uint8_t step, uint8_t instrument);
    void removeInstrument(uint8_t step, uint8_t instrument);
    void toggleInstrument(uint8_t step, uint8_t instrument);
    uint8_t getStep(uint8_t step) const;
    void clearDrumPattern();

private:
    Led statusLED_;
    Led bpmLED_;
    Display display_;
    uint8_t drumPattern_[Config::TOTAL_STEPS];
    bool initialized_;

    void renderDrumStep(uint8_t step);
    void renderDrumPattern();
};

#endif // OUTPUT_MANAGER_H
