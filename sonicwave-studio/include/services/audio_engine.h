/* --- AudioEngine.h --- */

/* ------------------------------------------
Author: Matt
Date: 25/11/2026
------------------------------------------ */

#ifndef AUDIOENGINE_H
#define AUDIOENGINE_H

#include "miniaudio.h"

#include "config.h"
#include "services/drum_kit.h"
#include "services/event_queue.h"
#include "services/sequencer.h"

#include <atomic>
#include <thread>

class AudioEngine
{
public:
  AudioEngine();
  AudioEngine(const AudioEngine &) = delete;
  AudioEngine &operator=(const AudioEngine &) = delete;
  ~AudioEngine();

  bool start();
  void stop();
  void setBpm(double bpm);

private:
  static void dataCallback(ma_device *device, void *output, const void *input, ma_uint32 frameCount);
  void process(float *out, ma_uint32 frameCount);
  void loggerLoop();

  ma_device device_{};
  bool deviceReady_ = false;
  double sampleRate_ = DEFAULT_SAMPLE_RATE;
  double framePosition_ = 0.0; // horloge audio, en frames

  DrumKit drumKit_;
  Sequencer sequencer_;
  EventQueue logQueue_;

  std::thread logger_;
  std::atomic<bool> running_{false};
};

#endif // AUDIOENGINE_H