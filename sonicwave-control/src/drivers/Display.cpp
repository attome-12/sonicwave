/* --- Display.cpp --- */

/* ------------------------------------------
author: Matt
date: 20/11/2026
------------------------------------------ */

#include "Display.h"

Display::Display() 
: Actuator("Display") {
    // Constructor
}

Display::~Display() {
    // Destructor
}

void Display::CreerCaractere() {
    //Cas 1 : rien
    uint8_t vide[8]={
        0b00000,
        0b00000,
        0b00000,
        0b00000,
        0b00000,
        0b00000,
        0b00000,
        0b00000
    };

    //Cas 2 : hi-hats
    uint8_t hihat[8]={
        0b11111,
        0b11111,
        0b00000,
        0b00000,
        0b00000,
        0b00000,
        0b00000,
        0b00000        
   };

   //Cas 3 : snare
    uint8_t snare[8]={
        0b00000,
        0b00000,
        0b00000,
        0b11111,
        0b11111,
        0b00000,
        0b00000,
        0b00000
   };

   //Cas 4 : Basses
    uint8_t bass[8]={
        0b00000,
        0b00000,
        0b00000,
        0b00000,
        0b00000,
        0b00000,
        0b11111,
        0b11111
    };

    
    uint8_t snarebass[8];
    uint8_t hihatbass[8];
    uint8_t hihatsnare[8];
    uint8_t tous[8];

    for (uint8_t i = 0; i < 8; i++) {
        snarebass[i]  = snare[i] | bass[i];             //Cas 5 : snare + bass
        hihatbass[i]  = hihat[i] | bass[i];             //Cas 6 : hihat + bass
        hihatsnare[i] = hihat[i] | snare[i];            //Cas 7 : hihat + snare
        tous[i] = hihat[i] | snare[i] | bass[i];  //Cas 8 : tous
    }

    // Enregistrement : le numéro = la combinaison
    _lcd.createChar(0, vide);        // 000
    _lcd.createChar(1, bass);        // 001
    _lcd.createChar(2, snare);       // 010
    _lcd.createChar(3, snarebass);   // 011
    _lcd.createChar(4, hihat);       // 100
    _lcd.createChar(5, hihatbass);   // 101
    _lcd.createChar(6, hihatsnare   );  // 110
    _lcd.createChar(7, tous);        // 111



}

void Display::addInstrument(uint8_t col, uint8_t instrument) {
    if (col >= COL) return;
    AfficherStep(col, _steps[col] | instrument);      // OU : ajoute le bit
}

void Display::removeInstrument(uint8_t col, uint8_t instrument) {
    if (col >= COL) return;
    AfficherStep(col, _steps[col] & ~instrument);     // ET NON : retire le bit
}

void Display::toggleInstrument(uint8_t col, uint8_t instrument) {
    if (col >= COL) return;
    AfficherStep(col, _steps[col] ^ instrument);      // OU exclusif : inverse le bit
}

void Display::AfficherStep(uint8_t col, uint8_t instrument) {
    if (col >= COL) return;
    _lcd.setCursor(col, 0);
    _lcd.write(instrument); 
}

uint8_t Display::getStep(uint8_t col) const {
    if (col >= COL) return 0;
    return _steps[col];
}

void Display::init() {
    _lcd.begin(COL, ROW);
    CreerCaractere(); // Crée les caractères personnalisés pour les instruments
    _lcd.clear();
    for (uint8_t col = 0; col < COL; col++) {
        Display::AfficherStep(col, 0); // Initialise toutes les étapes à 0 (aucun instrument)
        }
    };

