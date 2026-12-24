/* --- OutputManager.cpp --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#include "services/output_manager.h"

OutputManager::OutputManager()
    : drumPattern_{0}, initialized_(false)
{
}

OutputManager::~OutputManager()
{
    stop();
}

bool OutputManager::begin()
{
    statusLED_.init(Config::PIN_STATUS_LED, Config::STATUS_LED_ON_LEVEL);
    bpmLED_.init(Config::PIN_BPM_LED, Config::BPM_LED_ON_LEVEL);
    display_.init(Config::LCD_COLS, Config::LCD_ROWS);

    initialized_ = true;

    testLEDs();
    testDisplay();

    return true;
}

void OutputManager::stop()
{
    if (initialized_)
    {
        display_.off();
        statusLED_.off();
        bpmLED_.off();
    }
    initialized_ = false;
}

void OutputManager::handleMessage(const String &msg)
{
    if (!initialized_)
        return;

    bpmLED_.blink(Config::MSG_BLINK_MS);
    (void)msg;
}

void OutputManager::testLEDs()
{
    if (!initialized_)
        return;

    statusLED_.test();
    bpmLED_.test();
}

void OutputManager::testDisplay()
{
    if (!initialized_)
        return;

    display_.clear();
    display_.printText(0, 0, "Test Display");
    delay(1000);
    display_.clear();

    uint8_t patternTest[Config::TOTAL_STEPS] = {
        0b0101,
        0b0100,
        0b0100,
        0b0100,
        0b0110,
        0b0100,
        0b0100,
        0b0100,
        0b0101,
        0b0100,
        0b0100,
        0b0100,
        0b0110,
        0b0100,
        0b0100,
        0b0100};

    display_.drawDrumPattern(patternTest, Config::TOTAL_STEPS);

    delay(3000);

    for (int k = 0; k < 4; k++)
    {
        for (uint8_t step = 0; step < 16; step++)
        {
            uint8_t prevStep = (step == 0) ? (Config::TOTAL_STEPS - 1) : ((step - 1) % Config::TOTAL_STEPS);

            display_.drawDrumStep(prevStep, patternTest[prevStep]);
            display_.drawDrumStep(step, patternTest[step] | 0b1000);

            float temp = (float) Config::DEFAULT_BPM / 60.0f;   // Convert BPM to beats per second
            temp = 1.0f / temp;                                 // Convert beats per second to seconds per beat
            temp = temp / 4.0f;                                 // Divide by 4 to get the duration of a sixteenth note (1/4 of a beat)
            temp = temp * 1000.0f;                              // Convert seconds to milliseconds  
            delay(temp);
        }
    }
}

//================================================================================ DRUM PATTERN DISPLAY

void OutputManager::setDrumPattern(const uint8_t *pattern, uint8_t length)
{
    if (pattern == nullptr)
        return;

    uint8_t count = (length < Config::TOTAL_STEPS) ? length : Config::TOTAL_STEPS;
    for (uint8_t step = 0; step < Config::TOTAL_STEPS; step++)
    {
        drumPattern_[step] = (step < count) ? (pattern[step] & 0x07) : 0;
    }
    renderDrumPattern();
}

void OutputManager::setStep(uint8_t step, uint8_t mask)
{
    if (step >= Config::TOTAL_STEPS)
        return;

    drumPattern_[step] = mask & 0x07;
    renderDrumStep(step);
}

void OutputManager::addInstrument(uint8_t step, uint8_t instrument)
{
    if (step >= Config::TOTAL_STEPS)
        return;

    setStep(step, drumPattern_[step] | instrument);
}

void OutputManager::removeInstrument(uint8_t step, uint8_t instrument)
{
    if (step >= Config::TOTAL_STEPS)
        return;

    setStep(step, drumPattern_[step] & ~instrument);
}

void OutputManager::toggleInstrument(uint8_t step, uint8_t instrument)
{
    if (step >= Config::TOTAL_STEPS)
        return;

    setStep(step, drumPattern_[step] ^ instrument);
}

uint8_t OutputManager::getStep(uint8_t step) const
{
    if (step >= Config::TOTAL_STEPS)
        return 0;

    return drumPattern_[step];
}

void OutputManager::clearDrumPattern()
{
    for (uint8_t step = 0; step < Config::TOTAL_STEPS; step++)
    {
        drumPattern_[step] = 0;
    }
    renderDrumPattern();
}

void OutputManager::renderDrumStep(uint8_t step)
{
    if (!initialized_ || step >= Config::TOTAL_STEPS)
        return;

    display_.drawDrumStep(step, drumPattern_[step]);
}

void OutputManager::renderDrumPattern()
{
    if (!initialized_)
        return;

    display_.drawDrumPattern(drumPattern_, Config::TOTAL_STEPS);
}
