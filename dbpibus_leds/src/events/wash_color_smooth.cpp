#include <Adafruit_NeoPixel.h>
#include <cmath>
#include "wash_color_smooth.h"
#include "../globals.h"
#include "../colors.h"

void WashColorSmooth::draw(Adafruit_NeoPixel* strip, unsigned int elapsed_millis) {
  // Progress float time!
  float progress = (float)elapsed_millis / (float)duration_millis;

  if(direction == WashDirection::BACK_TO_FRONT || direction == WashDirection::FRONT_TO_BACK) {
    // Now, this is similar to plain WashColor, except we're trying to "smooth"
    // the wash point's motion.  That is, instead of one point that's fully the
    // wash color and two blended points, all moving with integer granularity,
    // we want to blend based on the progress with float granularity.  Hence how
    // wash_point is a float this time around.
    //
    // What this means is that what we really have is four main possibilities
    // for each light:
    //
    // 1. Ahead of the wash (int part is ahead of wash_point's int part): Use
    //    color2.
    // 2. Behind the wash (int part is behind wash_point's int part minus one):
    //    Use color1.
    // 3. Fractionally ahead of the wash (int part matches wash_point's int
    //    part, and some fraction remains): Blend that fraction of the wash
    //    color and color2.
    // 4. Fractionally behind the wash (int part is exactly one less than
    //    wash_point's int part): Blend (1 - fraction_part) of the wash color
    //    and color1.
    float wash_point = (progress * ((CABIN_LIGHT_COUNT / 2) + 3)) - 2;

    if(direction == WashDirection::FRONT_TO_BACK) {
      wash_point = ((CABIN_LIGHT_COUNT / 2) + 1) - wash_point - 2;
    }
 
    // Yes, this will ultimately result in comparing a float to an int for
    // equivalency, but that should be good for any reasonable amount of lights
    // in this silly project.  If CABIN_LIGHT_COUNT is high enough to cause
    // issues (meaning you have a strand of NeoPixels with like five billion or
    // more lights), then I feel you have a project with needs that exceed this
    // Pico program.
    float wash_point_ipart;
    float wash_point_fpart = std::modf(wash_point, &wash_point_ipart);

    // Once again:
    // Index 0 is the rear driver-side center light.
    // Index CABIN_LIGHT_COUNT - 1 is the rear passenger-side center light.
    // Index (CABIN_LIGHT_COUNT / 2) - 1 is the front driver-side center light.
    // Index CABIN_LIGHT_COUNT / 2 is the front passenger-side center light.
    for(int i = 0; i < CABIN_LIGHT_COUNT / 2; i++) {
      if(direction == WashDirection::FRONT_TO_BACK) {
        if(i < wash_point_ipart - 1) {
          strip->setPixelColor(i, color1);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color1);
        } else if(i > wash_point_ipart) {
          strip->setPixelColor(i, color2);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color2);
        } else if(i == wash_point_ipart) {
          float blended = blend_colors(color2, color_point, wash_point_fpart);
          strip->setPixelColor(i, blended);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, blended);
        } else {
          float blended = blend_colors(color1, color_point, 1.0 - wash_point_fpart);
          strip->setPixelColor(i, blended);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, blended);
        }
      } else {
        if(i < wash_point_ipart - 1) {
          strip->setPixelColor(i, color2);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color2);
        } else if(i > wash_point_ipart) {
          strip->setPixelColor(i, color1);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color1);
        } else if(i == wash_point_ipart) {
          float blended = blend_colors(color1, color_point, wash_point_fpart);
          strip->setPixelColor(i, blended);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, blended);
        } else {
          float blended = blend_colors(color2, color_point, 1.0 - wash_point_fpart);
          strip->setPixelColor(i, blended);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, blended);
        }
      }
    }
  } else {
    // Same deal as WashColor's counterpart to this, only it's a float now.
    float wash_point = (progress * ((CABIN_LIGHT_COUNT / 4) + 3)) - 2;

    if(direction == WashDirection::OUT_FROM_MIDDLE) {
      wash_point = ((CABIN_LIGHT_COUNT / 4) + 1) - wash_point - 2;
    }

    float wash_point_ipart;
    float wash_point_fpart = std::modf(wash_point, &wash_point_ipart);

    for(int i = 0; i < CABIN_LIGHT_COUNT / 4; i++) {
      if(direction == WashDirection::OUT_FROM_MIDDLE) {
        if(i < wash_point_ipart - 1) {
          strip->setPixelColor(i, color1);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color1);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, color1);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, color1);
        } else if(i > wash_point_ipart) {
          strip->setPixelColor(i, color2);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color2);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, color2);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, color2);
        } else if(i == wash_point_ipart) {
          float blended = blend_colors(color2, color_point, wash_point_fpart);
          strip->setPixelColor(i, blended);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, blended);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, blended);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, blended);
        } else {
          float blended = blend_colors(color1, color_point, 1.0 - wash_point_fpart);
          strip->setPixelColor(i, blended);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, blended);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, blended);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, blended);
        }
      } else {
        if(i < wash_point_ipart - 1) {
          strip->setPixelColor(i, color2);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color2);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, color2);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, color2);
        } else if(i > wash_point_ipart) {
          strip->setPixelColor(i, color1);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color1);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, color1);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, color1);
        } else if(i == wash_point_ipart) {
          float blended = blend_colors(color1, color_point, wash_point_fpart);
          strip->setPixelColor(i, blended);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, blended);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, blended);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, blended);
        } else {
          float blended = blend_colors(color2, color_point, 1.0 - wash_point_fpart);
          strip->setPixelColor(i, blended);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, blended);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, blended);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, blended);
        }
      }
    }
  }
}
