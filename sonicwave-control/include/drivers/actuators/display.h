/* --- Display.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>
#include <rgb_lcd.h>

#include "core/config.h"
#include "drivers/actuators/actuator.h"

class Display : public Actuator
{
public:
    Display();
    ~Display();

    void init(uint8_t cols = Config::LCD_COLS, uint8_t rows = Config::LCD_ROWS);
    void clear();
    void off();

    void drawDrumStep(uint8_t col, uint8_t mask, uint8_t row = 0);
    void drawDrumPattern(const uint8_t *pattern, uint8_t length, uint8_t row = 0);
    void printText(uint8_t col, uint8_t row, const char *text);

private:
    rgb_lcd lcd_;
    uint8_t cols_;
    uint8_t rows_;
    uint8_t glyphs_[Config::LCD_COLS][8]; // 16 glyphs, each with 8 bytes (5x8 dots)

    void createDrumGlyphs();
    void loadDrumGlyphs();
};

#endif // DISPLAY_H
