#include <Adafruit_NeoPixel.h>
#include "solid_color.h"
#include "../globals.h"

void SolidColor::draw(Adafruit_NeoPixel* strip, unsigned int elapsed_millis) {
  // This one's simple: Just flood the whole cabin with one color.
  for(int i = 0; i < NEOPIXEL_STRAND_LENGTH; i++) {
    strip->setPixelColor(i, color);
  }
}