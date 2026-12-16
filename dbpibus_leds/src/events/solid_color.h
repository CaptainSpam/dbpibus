#include <Adafruit_NeoPixel.h>
#include "base_animation.h"

#ifndef SOLID_COLOR_H
#define SOLID_COLOR_H

/**
 * Displays a single color across all cabin lights and holds it for the
 * duration.
 */
class SolidColor : public BaseAnimation {
  public:
    /**
     * Constructs a SolidColor.
     *
     * @param duration_millis duration to hold this color, in millis
     * @param color color to display on all cabin lights
     */
    SolidColor(unsigned long duration_millis, uint32_t color) : BaseAnimation(duration_millis) {
      this->color = color;
    }

    virtual void draw(Adafruit_NeoPixel* strip, unsigned int elapsed_millis);
  private:
    uint32_t color;
};

#endif