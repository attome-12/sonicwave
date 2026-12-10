/* --- AudioEngine.cpp --- */

/* ------------------------------------------
author: Matt
date: 25/11/2026
------------------------------------------ */

#include "services/audio_engine.h"

#include <chrono>
#include <cstdio>
#include <iostream>

namespace
{
  void printEvent(const BeatEvent &e, double sampleRate)
  {
    std::cout << "[" << e.frame / sampleRate
              << "s] mesure " << e.bar
              << ", beat " << (e.step - 1) / 4 + 1
              << ", pas " << e.step << "/16"
              << ", " << e.bpm << " BPM" << std::endl;
  }
} // namespace

AudioEngine::AudioEngine()
{
}

AudioEngine::~AudioEngine()
{
  stop();
}

void AudioEngine::setDrumKit(DrumKit &kit)
{
  drumKit_ = &kit;
}

void AudioEngine::setSequencer(Sequencer &seq)
{
  sequencer_ = &seq;
}

void AudioEngine::setEventQueue(EventQueue &queue)
{
  logQueue_ = &queue;
}

DrumKit &AudioEngine::getDrumKit()
{
  return *drumKit_;
}

Sequencer &AudioEngine::getSequencer()
{
  return *sequencer_;
}

EventQueue &AudioEngine::getEventQueue()
{
  return *logQueue_;
}

bool AudioEngine::start()
{
  // Stop any already-running device to ensure a clean start
  stop();
  std::cout << "1\n";
  ma_device_config config = ma_device_config_init(ma_device_type_playback);
  config.playback.format = ma_format_f32;
  config.playback.channels = 2;
  config.sampleRate = DEFAULT_SAMPLE_RATE;
  config.dataCallback = &AudioEngine::dataCallback;
  config.pUserData = this;
  std::cout << "2\n";
  if (ma_device_init(NULL, &config, &device_) != MA_SUCCESS)
  {
    std::cout << " [AUDIO] Impossible d'initialiser le périphérique audio" << std::endl;
    return false;
  }
  deviceReady_ = true;
  sampleRate_ = static_cast<double>(device_.sampleRate);
  std::cout << "3\n";
  if (ma_device_start(&device_) != MA_SUCCESS)
  {
    std::cout << " [AUDIO] Impossible de démarrer le périphérique audio" << std::endl;
    stop();
    return false;
  }
  std::cout << "4\n";
  running_ = true;

  return true;
}

void AudioEngine::stop()
{
  if (deviceReady_)
  {
    ma_device_uninit(&device_); // arrête le callback avant de quitter le logger
    deviceReady_ = false;
  }
  running_ = false;
  // if (logger_.joinable())
  //   logger_.join();
}

void AudioEngine::dataCallback(ma_device *device, void *output,
                               const void * /*input*/, ma_uint32 frameCount)
{
  auto *self = static_cast<AudioEngine *>(device->pUserData);
  self->process(static_cast<float *>(output), frameCount);
}

// Exécuté dans le thread audio : aucune allocation, aucun print, aucun verrou
void AudioEngine::process(float *out, ma_uint32 frameCount)
{
  for (ma_uint32 i = 0; i < frameCount; ++i)
  {
    if (sequencer_->isStepDue(framePosition_))
    {
      sequencer_->fireStep(sampleRate_);
    }

    float left = 0.0f;
    float right = 0.0f;
    drumKit_->renderFrame(left, right);
    out[i * 2] = left;
    out[i * 2 + 1] = right;

    framePosition_ += 1.0;
  }
}

// Thread de log : lit la file et affiche, hors du thread audio
// void AudioEngine::loggerLoop()
// {
//   BeatEvent e;
//   while (running_.load())
//   {
//     while (logQueue_->pop(e))
//       printEvent(e, sampleRate_);
//     std::this_thread::sleep_for(std::chrono::milliseconds(5));
//   }

//   while (logQueue_->pop(e))
//     std::cout << "[AUDIO] " << e.bar << ":" << e.step << " - " << e.bpm << " BPM" << std::endl; // vider le reste
// }