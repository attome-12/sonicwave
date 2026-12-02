/* --- Sequencer.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef SEQUENCER_H
#define SEQUENCER_H

#include "config.h"
#include "types.h"
#include "services/drum_kit.h"
#include "services/event_queue.h"

#include <atomic>

class Sequencer
{
public:
  std::atomic<double> bpm{120.0}; // écrit par le thread principal

  // Initialisation des instruments
  DrumPattern pattern = DrumKit::makeBasicPattern(); // écrit par le thread principal

  // Utilisé uniquement dans le callback audio
  double nextStepFrame = 0.0; // position du prochain pas (en frame absolue)
  int stepsFromOrigin = 0;    // pas absolu depuis le démarrage

  // Vérifie si il est temps de déclencher le pas courant
  // (et donc potentiellement jouer un son)
  bool isStepDue(double framePosition) const;

  // Déclenche les sons du pas courant, planifie le suivant
  // et enregistre l'événement de log
  void fireStep(double sampleRate, DrumKit &drums, EventQueue &logQueue);
};

#endif // SEQUENCER_H
