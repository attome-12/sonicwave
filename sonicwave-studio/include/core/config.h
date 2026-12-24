#ifndef CONFIG_H
#define CONFIG_H

#include <string>

// Serial comm
const std::string DEFAULT_SERIAL_PORT = "/dev/ttyUSB0";
const int DEFAULT_BAUDRATE = 115200;

// Rythme
constexpr int BEATS_PER_BAR = 4;
constexpr int STEPS_PER_BEAT = 4;
constexpr int STEPS_PER_BAR = BEATS_PER_BAR * STEPS_PER_BEAT;

// Audio
constexpr double DEFAULT_SAMPLE_RATE = 44100.0;
constexpr double DEFAULT_BPM = 120.0;

// Limite du nombre max de voix simultanée
constexpr int MAX_VOICE_COUNT = 16;

// Fichiers de samples (chemin relatif à la racine du projet)
const std::string DRUM_KIT_PATH = "/home/matt/Bureau/INSA/BE_POO/sonicwave-studio/assets/drum_kits/";
const std::string DRUM_KIT_NAME = "tsuna";
const std::string KICK_FILE = "kick.wav";
const std::string SNARE_FILE = "snare.wav";
const std::string HIHAT_FILE = "hihat.wav";

#endif // CONFIG_H