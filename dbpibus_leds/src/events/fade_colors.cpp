 #include <Adafruit_NeoPixel.h>
#include "fade_colors.h"
#include "../globals.h"
#include "../colors.h"

void FadeColors::draw(Adafruit_NeoPixel* strip, unsigned int elapsed_millis) {
  // Similar to SolidColor, this one just dumps the same color to the entire
  // cabin.  It differs in that it blends colors based on time.
  uint32_t blended_color = blend_colors(
    color1,
    color2,
    (float)elapsed_millis / (float)duration_millis
  );

  for(int i = 0; i < NEOPIXEL_STRAND_LENGTH; i++) {
    strip->setPixelColor(i, blended_color);
  }
}