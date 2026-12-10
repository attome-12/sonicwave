#include <Arduino.h>
#include "drivers/led.h"
#include "drivers/display.h"

Display display;

void setup()
{
  display.init();
  display.AfficherStep(0, Display::HIHATS);
  delay(1000);
  display.AfficherStep(1, Display::SNARE);
  delay(1000);
  display.AfficherStep(2, Display::BASS);
}

void loop()
{
}