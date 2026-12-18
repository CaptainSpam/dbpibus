#include <Adafruit_NeoPixel.h>
#include <vector>
#include <random>

#include "base_animation.h"

/**
 * Fires off the lights as pseudorandomly-distributed "sparkles".  Each sparkle
 * will fade in from zero using the given color, suddenly terminating with
 * color_flash at the end of its lifetime_millis.  Sparkles are fired off every
 * interval_millis; the final sparkle will conclude at or before duration_millis
 * (that is, duration_millis will not cut off the final sparkles).
 */
class Sparkles : public BaseAnimation {
  public:
    /**
     * Constructs a Sparkles.
     *
     * @param duration_millis duration of the sparkles sequence, in millis
     * @param interval_millis interval between sparkles, in millis
     * @param lifetime_millis lifetime of each sparkle, in millis
     * @param color color of each "base" sparkle
     * @param color_flash of the last-moment "flash" of each sparkle
     */
    Sparkles(
      unsigned long duration_millis,
      unsigned long interval_millis,
      unsigned long lifetime_millis,
      uint32_t color,
      uint32_t color_flash
    );

    virtual void init();
    virtual void draw(Adafruit_NeoPixel* strip, unsigned int elapsed_millis);

  private:
    unsigned long interval_millis;
    unsigned long lifetime_millis;
    uint32_t color;
    uint32_t color_flash;
    int total_cycles;
    unsigned long cycle_time_millis;

    std::vector<int> light_order = {};

    // Make the random number generator static.  All Sparkles can share it; it's
    // not really cryptographically vital that it be really super duper random.
    // That said, chances are I don't need to go full Mersenne Twister on this,
    // but still.
    //
    // TODO: Initialize this better; this produces the same sequence every time.
    inline static std::mt19937 gen;

    // For the last this many millis of a sparkle, it goes to the flash color.
    const static unsigned long FLASH_THRESHOLD_MILLIS = 50;
};