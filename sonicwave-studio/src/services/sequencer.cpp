/* --- Sequencer.cpp --- */

/* ------------------------------------------
author: Matt
date: 20/11/2026
------------------------------------------ */

#include "config.h"
#include "services/sequencer.h"

bool Sequencer::isStepDue(double framePosition) const
{
  return framePosition >= nextStepFrame;
}

void Sequencer::fireStep(double sampleRate, DrumKit &drums, EventQueue &logQueue)
{
  const double currentBpm = bpm.load();
  const double framesPerBeat = sampleRate * 60.0 / currentBpm;
  const double framesPerStep = framesPerBeat / STEPS_PER_BEAT;

  const double stepFrame = nextStepFrame;
  nextStepFrame += framesPerStep; // on ajoute à la cible : pas de dérive

  const int stepInBar = stepsFromOrigin % STEPS_PER_BAR;
  const int bar = stepsFromOrigin / STEPS_PER_BAR + 1;
  ++stepsFromOrigin;

  if (pattern.kick[stepInBar])
    drums.trigger(DrumSound::Kick);
  if (pattern.snare[stepInBar])
    drums.trigger(DrumSound::Snare);
  if (pattern.hihat[stepInBar])
    drums.trigger(DrumSound::HiHat);

  logQueue.push(
      BeatEvent{
          static_cast<unsigned long long>(stepFrame),
          bar,
          stepInBar + 1,
          currentBpm});
}