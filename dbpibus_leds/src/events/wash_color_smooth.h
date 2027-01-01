#include <Adafruit_NeoPixel.h>
#include "base_animation.h"
#include "wash_color.h"

#ifndef WASH_COLOR_SMOOTH_H
#define WASH_COLOR_SMOOTH_H

/**
 * Washes from one color to another over the duration, in the given direction,
 * but with smoother blending over time than with WashColor.  That is, this
 * moves with float precision, blending as such along the way, as opposed to
 * WashColor moving with int granularity, only using precooked blends.
 */
class WashColorSmooth : public BaseAnimation {
  public:
    /**
     * Constructs a WashColorSmooth.
     *
     * @param duration_millis duration of the wash, in millis
     * @param color1 initial color of the cabin lights
     * @param color2 color of the cabin lights after the wash comes over them
     * @param color_point color of the wash point as it travels over the lights
     * @param direction direction of the wash
     */
    WashColorSmooth(
      unsigned long duration_millis,
      uint32_t color1,
      uint32_t color2,
      uint32_t color_point,
      WashDirection direction
    ) : BaseAnimation(duration_millis) {
      this->color1 = color1;
      this->color2 = color2;
      this->color_point = color_point;
      this->direction = direction;
    }

    virtual void draw(Adafruit_NeoPixel* strip, unsigned int elapsed_millis);
  private:
    uint32_t color1;
    uint32_t color2;
    uint32_t color_point;
    WashDirection direction;
};

#endif
