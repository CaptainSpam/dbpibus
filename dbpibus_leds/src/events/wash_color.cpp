#include <Adafruit_NeoPixel.h>
#include <cmath>
#include "wash_color.h"
#include "../globals.h"

void WashColor::draw(Adafruit_NeoPixel* strip, unsigned int elapsed_millis) {
  // WashColor has four different modes of operation, though each pair is
  // pretty similar.
  float progress = (float)elapsed_millis / (float)duration_millis;

  if(direction == WashDirection::BACK_TO_FRONT || direction == WashDirection::FRONT_TO_BACK) {
    // These modes have two wash points (one for each side of the bus).  We'll
    // thus want half of the cabin lights (I really hope CABIN_LIGHT_COUNT is
    // even), *plus two in either direction*.  That'll allow the blended color
    // to come in before the wash point does.
    int wash_point = std::round((progress * ((CABIN_LIGHT_COUNT / 2) + 3))) - 2;

    // That math works for back-to-front; reverse it for front-to-back.
    if(direction == WashDirection::FRONT_TO_BACK) {
      wash_point = ((CABIN_LIGHT_COUNT / 2) + 1) - wash_point - 2;
    }

    // Index 0 is the rear driver-side center light.
    // Index CABIN_LIGHT_COUNT - 1 is the rear passenger-side center light.
    // Index (CABIN_LIGHT_COUNT / 2) - 1 is the front driver-side center light.
    // Index CABIN_LIGHT_COUNT / 2 is the front passenger-side center light.

    // Draw out the points.  Each step in the loop covers both sides of the bus.
    for(int i = 0; i < CABIN_LIGHT_COUNT / 2; i++) {
      if(direction == WashDirection::FRONT_TO_BACK) {
        if(i == wash_point - 1) {
          strip->setPixelColor(i, color_blend_1);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color_blend_1);
        } else if(i == wash_point + 1) {
          strip->setPixelColor(i, color_blend_2);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color_blend_2);
        } else if(i < wash_point) {
          strip->setPixelColor(i, color1);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color1);
        } else if(i > wash_point) {
          strip->setPixelColor(i, color2);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color2);
        } else {
          strip->setPixelColor(i, color_point);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color_point);
        }
      } else {
        if(i == wash_point - 1) {
          strip->setPixelColor(i, color_blend_2);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color_blend_2);
        } else if(i == wash_point + 1) {
          strip->setPixelColor(i, color_blend_1);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color_blend_1);
        } else if(i < wash_point) {
          strip->setPixelColor(i, color2);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color2);
        } else if(i > wash_point) {
          strip->setPixelColor(i, color1);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color1);
        } else {
          strip->setPixelColor(i, color_point);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color_point);
        }
      }
    }
  } else {
    // The other modes have four wash points (two per side of the bus), so I
    // really hope CABIN_LIGHT_COUNT is ALSO divisible by 4.
    int wash_point = std::round((progress * ((CABIN_LIGHT_COUNT / 4) + 3))) - 2;

    if(direction == WashDirection::OUT_FROM_MIDDLE) {
      wash_point = ((CABIN_LIGHT_COUNT / 4) + 1) - wash_point - 2;
    }

    // There's probably a more efficient way to do this?  Either algorithmic
    // complexity, code cleanliness, or both.  But, this works.
    for(int i = 0; i < CABIN_LIGHT_COUNT / 4; i++) {
      if(direction == WashDirection::OUT_FROM_MIDDLE) {
        if(i == wash_point - 1) {
          strip->setPixelColor(i, color_blend_1);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color_blend_1);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, color_blend_1);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, color_blend_1);
        } else if(i == wash_point + 1) {
          strip->setPixelColor(i, color_blend_2);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color_blend_2);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, color_blend_2);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, color_blend_2);
        } else if(i < wash_point) {
          strip->setPixelColor(i, color1);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color1);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, color1);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, color1);
        } else if(i > wash_point) {
          strip->setPixelColor(i, color2);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color2);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, color2);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, color2);
        } else {
          strip->setPixelColor(i, color_point);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color_point);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, color_point);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, color_point);
        }
      } else {
        if(i == wash_point - 1) {
          strip->setPixelColor(i, color_blend_2);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color_blend_2);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, color_blend_2);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, color_blend_2);
        } else if(i == wash_point + 1) {
          strip->setPixelColor(i, color_blend_1);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color_blend_1);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, color_blend_1);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, color_blend_1);
        } else if(i < wash_point) {
          strip->setPixelColor(i, color2);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color2);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, color2);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, color2);
        } else if(i > wash_point) {
          strip->setPixelColor(i, color1);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color1);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, color1);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, color1);
        } else {
          strip->setPixelColor(i, color_point);
          strip->setPixelColor(CABIN_LIGHT_COUNT - 1 - i, color_point);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) - 1 - i, color_point);
          strip->setPixelColor((CABIN_LIGHT_COUNT / 2) + i, color_point);
        }
      }
    }
  }
}
