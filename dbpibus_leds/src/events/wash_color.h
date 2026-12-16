#include <Adafruit_NeoPixel.h>
#include "base_animation.h"
#include "../colors.h"

#ifndef WASH_COLOR_H
#define WASH_COLOR_H

/**
 * Direction in which the wash should occur.
 */
enum class WashDirection {
  /** From the front of the bus to the back. */
  FRONT_TO_BACK,
  /** From the back of the bus to the front. */
  BACK_TO_FRONT,
  /** From the middle of the bus outward to the front and back. */
  OUT_FROM_MIDDLE,
  /** From the front and back of the bus inward to the middle. */
  IN_TO_MIDDLE
};

/**
 * Washes from one color to another over the duration, in the given direction.
 */
class WashColor : public BaseAnimation {
  public:
    /**
     * Constructs a WashColor.
     *
     * @param duration_millis duration of the wash, in millis
     * @param color1 initial color of the cabin lights
     * @param color2 color of the cabin lights after the wash comes over them
     * @param color_point color of the wash point as it travels over the lights
     * @param direction direction of the wash
     */
    WashColor(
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

      // Also, precompute the blends for convenience.
      this->color_blend_1 = blend_colors(color1, color_point, .5);
      this->color_blend_2 = blend_colors(color2, color_point, .5);
    }

    virtual void draw(Adafruit_NeoPixel* strip, unsigned int elapsed_millis);
  private:
    uint32_t color1;
    uint32_t color2;
    uint32_t color_point;
    uint32_t color_blend_1;
    uint32_t color_blend_2;
    WashDirection direction;
};

#endif
