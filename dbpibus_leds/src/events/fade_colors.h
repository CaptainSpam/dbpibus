#include <Adafruit_NeoPixel.h>
#include "base_animation.h"

#ifndef FADE_COLORS_H
#define FADE_COLORS_H

/**
 * Fades between two colors across all cabin lights over the duration of the
 * animation.  At t=0ms, the first color will be fully displayed.  At
 * t=duration_millis, the second color will be fully displayed.
 */
class FadeColors : public BaseAnimation {
  public:
    /**
     * Constructs a FadeColors.
     *
     * @param duration_millis duration of the fade, in millis
     * @param color1 color at the start of the fade
     * @param color2 color at the end of the fade
     */
    FadeColors(unsigned long duration_millis, uint32_t color1, uint32_t color2) : BaseAnimation(duration_millis) {
      this->color1 = color1;
      this->color2 = color2;
    }

    virtual void draw(Adafruit_NeoPixel* strip, unsigned int elapsed_millis);
  private:
    uint32_t color1;
    uint32_t color2;
};

#endif 
