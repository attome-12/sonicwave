/* --- DrumKit.cpp --- */

/* ------------------------------------------
author: Matt
date: 25/11/2026
------------------------------------------ */

#include "types.h"
#include "services/drum_kit.h"


DrumKit::DrumKit()
{
    samples_[DrumSound::Kick] = new Sample(DRUM_KIT_PATH + DRUM_KIT_NAME + "/" + KICK_FILE);
    samples_[DrumSound::Snare] = new Sample(DRUM_KIT_PATH + DRUM_KIT_NAME + "/" + SNARE_FILE);
    samples_[DrumSound::HiHat] = new Sample(DRUM_KIT_PATH + DRUM_KIT_NAME + "/" + HIHAT_FILE);

    for (Voice &v : voices_)
    {
        v.pcm = nullptr;
        v.frames = 0;
        v.position = 0;
        v.gain = 0.0f;
        v.active = false;
    }
}

DrumKit::~DrumKit()
{
    delete samples_[DrumSound::Kick];
    delete samples_[DrumSound::Snare];
    delete samples_[DrumSound::HiHat];
}

DrumPattern DrumKit::makeEmptyPattern()
{
    return DrumPattern{};
}

DrumPattern DrumKit::makeBasicPattern()
{
    DrumPattern p{};
    p.kick[0] = true;
    p.kick[8] = true;
    p.snare[4] = true;
    p.snare[12] = true;
    for (int i = 2; i < STEPS_PER_BAR; i += 4)
        p.hihat[i] = true;
    return p;
}

void DrumKit::trigger(DrumSound drum, float gain)
{
    if (!samples_.count(drum))
        return;

    const Sample &s = *samples_.at(drum);

    if (!s.getPCM() || s.getFrames() == 0)
        return; // Si le sample n'est pas chargé, on ne fait rien

    Voice &v = voices_[nextVoice_]; // vol de voix : on écrase la plus ancienne
    nextVoice_ = (nextVoice_ + 1) % MAX_VOICE_COUNT;

    // Jeu du son
    v.pcm = s.getPCM();
    v.frames = s.getFrames();
    v.position = 0;
    v.gain = gain;
    v.active = true;
}

void DrumKit::renderFrame(float &left, float &right)
{
    for (Voice &v : voices_)
    {
        if (!v.active)
            continue;

        if (v.position >= v.frames)
        {
            v.active = false;
            continue;
        }

        const ma_uint64 index = v.position * 2;
        left += v.pcm[index] * v.gain;
        right += v.pcm[index + 1] * v.gain;
        ++v.position;
    }
}