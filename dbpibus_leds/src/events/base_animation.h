#include <Adafruit_NeoPixel.h>

#ifndef BASE_ANIMATION_H
#define BASE_ANIMATION_H

/**
 * Base class for animation segments.
 */
class BaseAnimation {
  public:
    /**
     * Base constructor.
     *
     * @param duration_millis duration of this animation, in millis
     */
    BaseAnimation(unsigned long duration_millis) {
      this->duration_millis = duration_millis;
    }

    /**
     * Draw out whatever is necessary for this animation at the given time.
     *
     * @param strip the NeoPixel object
     * @param elapsed_millis amount of time elapsed since this segment began, in millis
     */
    virtual void draw(Adafruit_NeoPixel* strip, unsigned int elapsed_millis) = 0;

    /**
     * Gets how long this animation should last.
     *
     * @return the duration, in millis
     */
    unsigned long getDuration() {
      return duration_millis;
    }
  protected:
    unsigned long duration_millis;
};

#endif