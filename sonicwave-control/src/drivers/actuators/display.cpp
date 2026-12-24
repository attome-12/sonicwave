/* --- Display.cpp --- */

/* ------------------------------------------
author: Matt
date: 20/11/2026
------------------------------------------ */

#include "drivers/actuators/display.h"

Display::Display()
    : Actuator("Display"), cols_(16), rows_(2)
{
}

Display::~Display()
{
    off();
}

void Display::init(uint8_t cols, uint8_t rows)
{
    cols_ = cols;
    rows_ = rows;
    lcd_.begin(cols_, rows_);

    lcd_.setRGB(255, 0, 0);

    createDrumGlyphs();
    loadDrumGlyphs();

    clear();
    ready_ = true;
}

void Display::clear()
{
    lcd_.clear();
}

void Display::off()
{
    if (!ready_)
        return;

    lcd_.clear();
}

void Display::drawDrumStep(uint8_t col, uint8_t mask, uint8_t row)
{
    if (!ready_ || col >= cols_ || row >= rows_ || mask > 0x0F)
        return;

    if (mask & 0b1000)
    {
        lcd_.createChar(0, glyphs_[mask]);
        lcd_.setCursor(col, row);
        lcd_.write(0);
    }
    else if (mask & 0b0111)
    {
        lcd_.setCursor(col, row);
        lcd_.write(mask);
    }
    else
    {
        lcd_.setCursor(col, row);
        lcd_.write(' ');
    }
}

void Display::drawDrumPattern(const uint8_t *pattern, uint8_t length, uint8_t row)
{
    if (!ready_ || pattern == nullptr || row >= rows_)
        return;

    uint8_t count = (length < cols_) ? length : cols_;
    for (uint8_t col = 0; col < count; col++)
    {
        drawDrumStep(col, pattern[col], row);
        delay(Config::DRAW_DELAY_MS);
    }
}

void Display::printText(uint8_t col, uint8_t row, const char *text)
{
    if (!ready_ || text == nullptr || col >= cols_ || row >= rows_)
        return;

    lcd_.setCursor(col, row);
    lcd_.print(text);
}

void Display::createDrumGlyphs()
{
    // Bit 0 (0b001) = barre basse
    // Bit 1 (0b010) = barre centrale
    // Bit 2 (0b100) = barre haute
    // Bit 3 (0b1000) = inversion (barres blanches sur fond noir)
    for (uint8_t mask = 0; mask < 16; mask++)
    {
        uint8_t top = (mask & 0b100) ? 0b11111 : 0b00000;
        uint8_t mid = (mask & 0b010) ? 0b11111 : 0b00000;
        uint8_t bot = (mask & 0b001) ? 0b11111 : 0b00000;
        uint8_t invMask = (mask & 0b1000) ? 0b11111 : 0b00000;

        uint8_t glyph[8] = {
            static_cast<uint8_t>(top ^ invMask),
            static_cast<uint8_t>(top ^ invMask),
            static_cast<uint8_t>(0b00000 ^ invMask),
            static_cast<uint8_t>(mid ^ invMask),
            static_cast<uint8_t>(mid ^ invMask),
            static_cast<uint8_t>(0b00000 ^ invMask),
            static_cast<uint8_t>(bot ^ invMask),
            static_cast<uint8_t>(bot ^ invMask)};

        for (int i = 0; i < 8; i++)
        {
            glyphs_[mask][i] = glyph[i];
        }
    }
}

void Display::loadDrumGlyphs()
{
    for (uint8_t mask = 1; mask < 8; mask++)
    {
        lcd_.createChar(mask, glyphs_[mask]);
        delay(10);
    }
}
