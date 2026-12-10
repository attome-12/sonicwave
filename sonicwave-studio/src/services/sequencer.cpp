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

void Sequencer::setDrumKit(DrumKit &drums)
{
  drumKit_ = &drums;
}

void Sequencer::setEventQueue(EventQueue &queue)
{
  logQueue_ = &queue;
}

void Sequencer::setLinkESP(LinkESP &link)
{
  linkEsp_ = &link;
}

void Sequencer::fireStep(double sampleRate)
{
  if (!drumKit_)
    return;

  const double currentBpm = bpm_.load();
  const double framesPerBeat = sampleRate * 60.0 / currentBpm;
  const double framesPerStep = framesPerBeat / STEPS_PER_BEAT;

  const double stepFrame = nextStepFrame;
  nextStepFrame += framesPerStep; // on ajoute à la cible : pas de dérive

  const int stepInBar = stepsFromOrigin % STEPS_PER_BAR;
  const int bar = stepsFromOrigin / STEPS_PER_BAR + 1;
  ++stepsFromOrigin;

  if (pattern_.kick[stepInBar])
    drumKit_->trigger(DrumSound::Kick);
  if (pattern_.snare[stepInBar])
    drumKit_->trigger(DrumSound::Snare);
  if (pattern_.hihat[stepInBar])
    drumKit_->trigger(DrumSound::HiHat);

  // if (logQueue_)
  // {
  //   logQueue_->push(
  //       BeatEvent{
  //           static_cast<unsigned long long>(stepFrame),
  //           bar,
  //           stepInBar + 1,
  //           currentBpm});
  // }

  if (linkEsp_)
  {
    linkEsp_->notifyStep(stepInBar);
  }
}

int Sequencer::getBPM() const
{
  return bpm_.load();
}

void Sequencer::setBPM(int newBpm)
{
  bpm_.store(newBpm);
}

DrumPattern Sequencer::getDrumPattern() const
{
  return pattern_;
}

void Sequencer::setDrumPattern(const DrumPattern &newPattern)
{
  pattern_ = newPattern;
}