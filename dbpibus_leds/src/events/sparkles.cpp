#include <Adafruit_NeoPixel.h>
#include <algorithm>
#include <cmath>

#include "sparkles.h"
#include "../globals.h"
#include "../colors.h"

Sparkles::Sparkles(
      unsigned long duration_millis,
      unsigned long interval_millis,
      unsigned long lifetime_millis,
      uint32_t color,
      uint32_t color_flash
) : BaseAnimation(duration_millis) {
  this->interval_millis = interval_millis;
  this->lifetime_millis = lifetime_millis;
  this->color = color;
  this->color_flash = color_flash;

  // One cycle is once through all the cabin lights.
  this->cycle_time_millis = interval_millis * CABIN_LIGHT_COUNT;

  // Ideally, there's enough durations for at least a couple cycles.
  this->total_cycles = std::ceil((double)duration_millis / (double)this->cycle_time_millis);
}

void Sparkles::init() {
  if(light_order.empty()) {
    // First time through!  Populate it with the cabin lights.
    for(int i = 0; i < CABIN_LIGHT_COUNT; i++) {
      light_order.push_back(i);
    }
  }

  // Shuffle up a new random order of lights on EACH init (not just the
  // first time through).
  std::shuffle(light_order.begin(), light_order.end(), gen);
}

void Sparkles::draw(Adafruit_NeoPixel* strip, unsigned int elapsed_millis) {
  // We're this far through the current cycle.
  unsigned long normalized_cycle_millis = elapsed_millis % cycle_time_millis;

  for(int i = 0; i < CABIN_LIGHT_COUNT; i++) {
    if((interval_millis * i) + lifetime_millis < normalized_cycle_millis) {
      // If we're here, this means the current cycle has passed this light by.
      // We do it this way (as opposed to checking subtraction later) because
      // these are unsigned longs, so, y'know, no negatives.
      strip->setPixelColor(light_order[i], COLOR_OFF);
      continue;
    }

    // We're this far into this particular index's place in the cycle.
    unsigned long normalized_interval_millis = normalized_cycle_millis - (interval_millis * i);
    if(normalized_interval_millis > lifetime_millis) {
      // At this point, we're past this sparkle's lifetime.
      strip->setPixelColor(light_order[i], COLOR_OFF);
    } else if(lifetime_millis - normalized_interval_millis <= FLASH_THRESHOLD_MILLIS) {
      // The flash at the end.
      strip->setPixelColor(light_order[i], color_flash);
    } else {
      // Otherwise, we're somewhere in the fade.
      strip->setPixelColor(light_order[i], blend_colors(COLOR_OFF, color, (float)normalized_interval_millis / (float)lifetime_millis));
    }
  }
}
