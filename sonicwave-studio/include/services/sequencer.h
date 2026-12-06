/* --- Sequencer.h --- */

/* ------------------------------------------
Author: Matt
Date: 20/11/2026
------------------------------------------ */

#ifndef SEQUENCER_H
#define SEQUENCER_H

#include "core/config.h"
#include "core/types.h"
#include "drivers/link_esp.h"
#include "services/drum_kit.h"
#include "services/event_queue.h"

#include <atomic>

class Sequencer
{
public:
  // Utilisé uniquement dans le callback audio
  double nextStepFrame = 0.0; // position du prochain pas (en frame absolue)
  int stepsFromOrigin = 0;    // pas absolu depuis le démarrage

  // Définit les références vers les singletons possédés par App
  // Sequencer à besoin de :
  // - DrumKit pour déclencher les sons
  // - LinkESP pour notifier le pas déclenché
  // - EventQueue pour enregistrer les événements de log
  void setDrumKit(DrumKit &drums);
  void setLinkESP(LinkESP &link);
  void setEventQueue(EventQueue &queue);

  // Vérifie si il est temps de déclencher le pas courant
  // (et donc potentiellement jouer un son)
  bool isStepDue(double framePosition) const;

  // Déclenche les sons du pas courant, planifie le suivant
  // et enregistre l'événement de log
  void fireStep(double sampleRate);

  // Getter/setter pour le BPM
  int getBPM() const;
  void setBPM(int newBpm);

  // Getter/setter pour le pattern batterie
  DrumPattern getDrumPattern() const;
  void setDrumPattern(const DrumPattern &newPattern);

private:
  std::atomic<int> bpm_ = DEFAULT_BPM; // écrit par le thread principal
  
  // Initialisation du pattern batterie, par défaut un pattern simple
  DrumPattern pattern_ = DrumKit::makeBasicPattern();

  DrumKit *drumKit_ = nullptr;      // référence vers le singleton DrumKit
  LinkESP *linkEsp_ = nullptr;      // référence vers le singleton LinkESP
  EventQueue *logQueue_ = nullptr;  // référence vers le singleton EventQueue
};

#endif // SEQUENCER_H
