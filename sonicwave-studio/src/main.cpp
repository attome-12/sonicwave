#include "services/audio_engine.h"

#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <string>

int main()
{
  AudioEngine engine;
  if (!engine.start())
  {
    return 1;
  }

  engine.setBpm(155.0);
  std::puts("Tapez un BPM (20 à 300) puis Entrée. Tapez q pour quitter.");

  std::string line;
  while (std::getline(std::cin, line) && line != "q")
  {
    try
    {
      const double bpm = std::stod(line);
      if (bpm >= 20.0 && bpm <= 300.0)
      {
        engine.setBpm(bpm);
        std::printf("BPM réglé à %.1f\n", bpm);
      }
      else
      {
        std::puts("BPM hors limites (20 à 300)");
      }
    }
    catch (const std::exception &)
    {
      std::puts("Entrée invalide");
    }
  }

  engine.stop();
  return 0;
}