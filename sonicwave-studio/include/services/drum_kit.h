/* --- DrumKit.h --- */

/* ------------------------------------------
Author: Matt
Date: 25/11/2026
------------------------------------------ */

#ifndef DRUMKIT_H
#define DRUMKIT_H

#include "types.h"
#include "config.h"
#include "services/sample.h"

#include <map>

class DrumKit
{
public:
    // Constructeur
    DrumKit();

    // Interdiction de copier ou d'assigner un DrumKit
    // On évite d'allouer de la mémoire pour rien
    // et les problèmes de double libération de mémoire
    DrumKit(const DrumKit &) = delete;
    DrumKit &operator=(const DrumKit &) = delete;

    ~DrumKit();

    static DrumPattern makeEmptyPattern();
    static DrumPattern makeBasicPattern();

    // Appelé uniquement dans le callback audio
    void trigger(DrumSound drum, float gain = 1.0f);

    // Ajoute la contribution de toutes les voix actives à la frame courante
    // Une frame = ensemble des echantillons joués à un instant t
    // En stéréo, une frame = 2 échantillons (gauche et droite)
    // Ne pas confondre échantillon (valeur numérique) et sample (fichier audio d'un instrument)
    void renderFrame(float &left, float &right);

private:
    std::map<DrumSound, Sample*> samples_;
    Voice voices_[MAX_VOICE_COUNT];
    int nextVoice_ = 0;
};

#endif // DRUMKIT_H