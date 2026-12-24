#ifndef TYPES_H
#define TYPES_H

#include "config.h"
#include "miniaudio.h"

struct BeatEvent
{
  unsigned long long frame; // position exacte du pas, en frames
  int bar;                  // numéro de mesure (à partir de 1)
  int step;                 // pas dans la mesure
  double bpm;               // tempo appliqué à ce pas
};

enum class DrumSound
{
  Kick,
  Snare,
  HiHat
};

struct DrumPattern
{
  bool kick[STEPS_PER_BAR];
  bool snare[STEPS_PER_BAR];
  bool hihat[STEPS_PER_BAR];
};

// Une voix = une lecture d'un sample
struct Voice
{
  const float *pcm = nullptr;
  ma_uint64 frames = 0;
  ma_uint64 position = 0;
  float gain = 1.0f;
  bool active = false;
};

#endif // TYPES_H
