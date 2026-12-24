/* --- Sample.cpp --- */

/* ------------------------------------------
author: Matt
date: 02/12/2026
------------------------------------------ */

#include <iostream>

#include "config.h"
#include "services/sample.h"

Sample::Sample(std::string audioFilePath)
{
    ma_decoder_config config =
        ma_decoder_config_init(ma_format_f32, 2, DEFAULT_SAMPLE_RATE);
    void *pcm = nullptr;
    ma_uint64 frames = 0;

    if (ma_decode_file(audioFilePath.c_str(), &config, &frames, &pcm) != MA_SUCCESS)
    {
        std::cout << "Impossible de charger " << audioFilePath.c_str() << std::endl;
    }

    pcm_ = static_cast<float *>(pcm);
    frames_ = frames;
}

Sample::~Sample()
{
    if (pcm_)
        ma_free(pcm_, NULL);
    pcm_ = nullptr;
    frames_ = 0;
}

const float *Sample::getPCM() const
{
    return pcm_;
}

const ma_uint64 Sample::getFrames() const
{
    return frames_;
}