/* --- Display.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef DISPLAY_H
#define DISPLAY_H
#include <Arduino.h>
#include <rgb_lcd.h>

#include "drivers/actuators/actuator.h"

class Display : public Actuator
{
public:
    Display();
    ~Display();
    static const uint8_t COL = 16;
    static const uint8_t ROW = 2;

    static const uint8_t HIHATS = 0b001;
    static const uint8_t SNARE = 0b010;
    static const uint8_t BASS = 0b100;

    void init();
    void CreerCaractere();
    void addInstrument(uint8_t col, uint8_t instrument);
    void removeInstrument(uint8_t col, uint8_t instrument);
    void toggleInstrument(uint8_t col, uint8_t instrument);
    void AfficherStep(uint8_t col, uint8_t step);
    uint8_t getStep(uint8_t col) const;

private:
    rgb_lcd _lcd;
    uint8_t _steps[COL]; // Tableau pour stocker l'état des instruments pour chaque colonne
};

#endif // DISPLAY_H
