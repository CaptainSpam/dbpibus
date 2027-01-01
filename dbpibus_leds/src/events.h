/*!
  @file
    Header for the events functions.
*/

#ifndef EVENTS_H
#define EVENTS_H

#include <Adafruit_NeoPixel.h>
#include <vector>

#include "events/base_animation.h"
#include "events/fade_colors.h"
#include "events/solid_color.h"
#include "events/wash_color.h"
#include "events/wash_color_smooth.h"
#include "events/sparkles.h"
#include "enum_constants.h"
#include "colors.h"

// TODO: This one will be removed later when I'm not, y'know, explicitly testing
// new event animations as I'm making them.
const std::vector<BaseAnimation*> DEBUG_ANIMATION = {
  new WashColor(500, COLOR_OFF, COLOR_RED, COLOR_WHITE, WashDirection::FRONT_TO_BACK),
  new WashColor(500, COLOR_RED, COLOR_OFF, COLOR_WHITE, WashDirection::BACK_TO_FRONT),
  new WashColor(500, COLOR_OFF, COLOR_RED, COLOR_WHITE, WashDirection::IN_TO_MIDDLE),
  new WashColor(500, COLOR_RED, COLOR_OFF, COLOR_WHITE, WashDirection::OUT_FROM_MIDDLE),
  new WashColorSmooth(500, COLOR_OFF, COLOR_RED, COLOR_WHITE, WashDirection::FRONT_TO_BACK),
  new WashColorSmooth(500, COLOR_RED, COLOR_OFF, COLOR_WHITE, WashDirection::BACK_TO_FRONT),
  new WashColorSmooth(500, COLOR_OFF, COLOR_RED, COLOR_WHITE, WashDirection::IN_TO_MIDDLE),
  new WashColorSmooth(500, COLOR_RED, COLOR_OFF, COLOR_WHITE, WashDirection::OUT_FROM_MIDDLE),
  new Sparkles(5000, 50, 150, COLOR_RED, COLOR_WHITE),
  new FadeColors(1000, COLOR_OFF, COLOR_RED),
  new SolidColor(1000, COLOR_RED),
  new FadeColors(1000, COLOR_RED, COLOR_GREEN),
  new SolidColor(1000, COLOR_GREEN),
  new FadeColors(1000, COLOR_GREEN, COLOR_BLUE),
  new SolidColor(1000, COLOR_BLUE),
  new FadeColors(1000, COLOR_BLUE, COLOR_MAGENTA),
  new SolidColor(1000, COLOR_MAGENTA),
  new FadeColors(1000, COLOR_MAGENTA, COLOR_YELLOW),
  new SolidColor(1000, COLOR_YELLOW),
  new FadeColors(1000, COLOR_YELLOW, COLOR_CYAN),
  new SolidColor(1000, COLOR_CYAN),
  new FadeColors(1000, COLOR_CYAN, COLOR_WHITE),
  new SolidColor(1000, COLOR_WHITE),
  new FadeColors(1000, COLOR_WHITE, COLOR_OFF),
  new SolidColor(1000, COLOR_OFF)
};

// This shouldn't happen, but is convenient as a default in the switch.
const std::vector<BaseAnimation*> ANIMATION_EMPTY = {};

const std::vector<BaseAnimation*> ANIMATION_POINT = {
  new WashColor(1000, COLOR_OFF, COLOR_YELLOW, COLOR_WHITE, WashDirection::FRONT_TO_BACK),
  new FadeColors(800, COLOR_YELLOW, COLOR_OFF),
  new SolidColor(500, COLOR_OFF),
  new Sparkles(1600, 50, 100, COLOR_YELLOW, COLOR_WHITE),
  new SolidColor(3000, COLOR_OFF)
};

const std::vector<BaseAnimation*> ANIMATION_BUS_STOP = {
  new WashColor(1300, COLOR_OFF, Adafruit_NeoPixel::Color(128, 128, 128), COLOR_WHITE, WashDirection::OUT_FROM_MIDDLE),
  new SolidColor(3000, Adafruit_NeoPixel::Color(128, 128, 128)),
  new WashColor(1400, Adafruit_NeoPixel::Color(128, 128, 128), COLOR_OFF, COLOR_WHITE, WashDirection::IN_TO_MIDDLE)
};

const std::vector<BaseAnimation*> ANIMATION_CRASH = {
  new WashColor(800, COLOR_OFF, Adafruit_NeoPixel::Color(128, 0, 0), COLOR_RED, WashDirection::BACK_TO_FRONT),
  new FadeColors(1200, Adafruit_NeoPixel::Color(128, 0, 0), COLOR_RED),
  new FadeColors(2500, COLOR_RED, COLOR_OFF),
  new SolidColor(500, COLOR_OFF)
};

const std::vector<BaseAnimation*> ANIMATION_BUG_SPLAT = {
  new WashColor(1000, COLOR_OFF, Adafruit_NeoPixel::Color(0, 128, 0), COLOR_GREEN, WashDirection::FRONT_TO_BACK),
  new SolidColor(2300, Adafruit_NeoPixel::Color(0, 128, 0)),
  new FadeColors(2600, Adafruit_NeoPixel::Color(0, 128, 0), COLOR_OFF)
};

const std::vector<BaseAnimation*> ANIMATION_OMEGA_SHIFT = {
  new WashColor(1000, COLOR_OFF, COLOR_OFF, COLOR_DAWNGUARD, WashDirection::OUT_FROM_MIDDLE),
  new SolidColor(1000, COLOR_OFF),
  new WashColor(1000, COLOR_OFF, COLOR_OFF, COLOR_ALPHAFLIGHT, WashDirection::OUT_FROM_MIDDLE),
  new SolidColor(1000, COLOR_OFF),
  new WashColor(1000, COLOR_OFF, COLOR_OFF, COLOR_NIGHTWATCH, WashDirection::OUT_FROM_MIDDLE),
  new SolidColor(1000, COLOR_OFF),
  new WashColor(1000, COLOR_OFF, COLOR_OFF, COLOR_ZETASHIFT, WashDirection::OUT_FROM_MIDDLE),
  new SolidColor(1000, COLOR_OFF),
  new WashColor(1000, COLOR_OFF, COLOR_OFF, COLOR_DAWNGUARD, WashDirection::OUT_FROM_MIDDLE),
  new SolidColor(1000, COLOR_OFF),
  new WashColor(1000, COLOR_OFF, COLOR_OFF, COLOR_ALPHAFLIGHT, WashDirection::OUT_FROM_MIDDLE),
  new SolidColor(1000, COLOR_OFF),
  new WashColor(1000, COLOR_OFF, COLOR_OFF, COLOR_NIGHTWATCH, WashDirection::OUT_FROM_MIDDLE),
  new SolidColor(1000, COLOR_OFF),
  new WashColor(1000, COLOR_OFF, COLOR_OFF, COLOR_ZETASHIFT, WashDirection::OUT_FROM_MIDDLE),
  new SolidColor(1000, COLOR_OFF),
  new WashColor(1000, COLOR_OFF, COLOR_OFF, COLOR_WHITE, WashDirection::OUT_FROM_MIDDLE),
  new SolidColor(5000, COLOR_OFF),
};

/**
 * Do whatever is needed for the next frame of the current event animation.
 * This will return true if any animation occurred (and thus the idle lights
 * should be ignored), and false if the current event animation has ended (and
 * thus the idle lights should be processed).
 *
 * @param strip a pointer to the NeoPixel strip object
 * @param event the EventAnimation to run
 * @param now_millis the current time, in millis
 * @return true if an event was handled at all, false if not
 */
bool do_event_animation(Adafruit_NeoPixel* strip, EventAnimation event, unsigned long now_millis);

#endif
