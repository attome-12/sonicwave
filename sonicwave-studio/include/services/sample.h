/* --- Sample.h --- */

/* ------------------------------------------
Author: Matt
Date: 02/12/2026
------------------------------------------ */

#ifndef SAMPLE_H
#define SAMPLE_H

#include "miniaudio.h"
#include <string>

#include "config.h"


class Sample {
public:
    // Constructeur, charge un sample depuis un fichier WAV
    Sample(std::string audioFilePath);

    // Interdiction de copier ou d'assigner un SampleFile
    // On évite d'allouer de la mémoire pour rien
    // et les problèmes de double libération de mémoire
    Sample(const Sample &) = delete;
    Sample &operator=(const Sample &) = delete;

    // Libère les ressources du sample
    ~Sample();

    //Getters
    const float *getPCM() const;
    const ma_uint64 getFrames() const;

private:
    float *pcm_ = nullptr; // buffer PCM du sample
    ma_uint64 frames_ = 0; // nombre de frames dans le sample
};

#endif // SAMPLE_H
