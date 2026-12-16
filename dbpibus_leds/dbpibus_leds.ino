#include <Adafruit_NeoPixel.h>
#include <hardware/watchdog.h>

#include "src/globals.h"
#include "src/serial_constants.h"
#include "src/enum_constants.h"
#include "src/idle.h"
#include "src/events.h"

Shift shift = Shift::INVALID;
IdleType idle_type = IdleType::SLOW;
GroundEffects ground_effects = GroundEffects::MATCH_IDLE;
Adafruit_NeoPixel* strip;

char current_command = ' ';
char current_config = ' ';

unsigned long last_animation_began_millis = 0;
EventAnimation current_animation = EventAnimation::NONE;

void setup() {
  // TODO: Remove the serial monitor?
  Serial.begin(9600);

  // Fire up some serial!
  Serial1.begin(9600);

  // Make the NeoPixel object.  This'll be passed all over the place.
  strip = new Adafruit_NeoPixel(NEOPIXEL_STRAND_LENGTH, NEOPIXEL_PIN);

  // NeoPixels start up now, too!
  strip->begin();
  // The rainbow is just to confirm I'm sending LED data correctly; this should
  // get overwritten as soon as the Zero boots up and sends data.
  strip->rainbow(0, 3);
  strip->setBrightness(50);
  strip->show();

  if(watchdog_enable_caused_reboot()) {
    Serial.print("Restarted due to watchdog!  This is probably bad.\n");
  }

  // Start up the watchdog, too.  3 seconds (3000ms) should be way more than
  // enough per loop.  Of course, I don't know what to do (besides reset) if the
  // watchdog DOES pop off...
  watchdog_enable(3000, 1);

  // Then, ask for the config to be re-sent, if the Zero's awake at this point.
  // Realistically, the only way it won't is if this is a dev situation (or if
  // the watchdog reset us), as the Zero otherwise absolutely won't finish
  // booting before the Pico starts running.
  request_config();
}

void loop() {
  // Update all serial data as need be.
  read_serial();

  // Get the millis elapsed as a local value so that all calls get something
  // that's at least consistent (i.e. doesn't keep creeping up after every
  // operation).
  unsigned long now_millis = millis();

  // Do any event animation, if one is available.
  if(!do_event_animation(strip, current_animation, now_millis)) {
    // Otherwise, reset the animation to NONE and go idle.
    current_animation = EventAnimation::NONE;
    do_idle_animation(strip, now_millis, shift, idle_type, ground_effects);
  }

  // PET THE DOG
  watchdog_update();
}

void request_config() {
  Serial1.write(REQUEST_CONFIG);
}

// These serial functions are for abstraction purposes.  Y'know, in case I have
// the bright idea to change what pins (or USB) I'm using for serial again.
char get_serial_char() {
  return (char)Serial1.read();
}

bool serial_available() {
  return Serial1.available() > 0;
}

void read_serial() {
  while(serial_available()) {
    // We got something!  It'll be a single character command.  Further data
    // will be dependent on the command.
    char input = get_serial_char();

    // We handle exactly one char at a time, then return.  The program runs too
    // fast for the baud rate, so the next char (for parameters to a command)
    // won't be here in time if we try to handle them all at once.  Thus, we
    // stash the current chars we're processing, resetting once we've processed
    // a full command (or we hit an invalid character).  What I'm saying is this
    // is becoming an ersatz state machine.

    // To that end, are we already in a command?  If not, this may be a command.
    if(current_command == ' ') {
      switch(input) {
        case COMMAND_STOP_EVENT:
          // Stopping the current event is simple: Set the flag and wait.  It
          // doesn't even need any additional parameters.  The loop will realize
          // what's up and go back to idle.
          current_animation = EventAnimation::NONE;
          break;
        case COMMAND_EVENT_ANIMATION:
        case COMMAND_SET_IDLE_ANIMATION:
        case COMMAND_UPDATE_CONFIG:
          // Each of these require additional details in subsequent characters.
          current_command = input;
          break;
        // If it's not a valid command, just ignore it.
      }

      return;
    }

    // We ARE in a command!  Well, this has to be an argument FOR that command!
    switch(current_command) {
      case COMMAND_SET_IDLE_ANIMATION: {
        switch(input) {
          case IDLE_ANIMATION_DAWNGUARD:
            shift = Shift::DAWNGUARD;
            break;
          case IDLE_ANIMATION_ALPHAFLIGHT:
            shift = Shift::ALPHAFLIGHT;
            break;
          case IDLE_ANIMATION_NIGHTWATCH:
            shift = Shift::NIGHTWATCH;
            break;
          case IDLE_ANIMATION_ZETASHIFT:
            shift = Shift::ZETASHIFT;
            break;
          case IDLE_ANIMATION_OMEGASHIFT:
            shift = Shift::OMEGASHIFT;
            break;
        }

        // Valid or not, reset.
        reset_inputs();
        break;
      }
      case COMMAND_UPDATE_CONFIG: {
        if(current_config == ' ') {
          // This should be the option being changed.
          switch(input) {
            case CONFIG_IDLE_TYPE:
            case CONFIG_GROUND_EFFECTS:
              current_config = input;
              break;
            default:
              // Invalid!
              reset_inputs();
          }

          // Either way, wait for the next input.
          return;
        }

        // So THIS input should be the specific option for the given config.
        switch(current_config) {
          case CONFIG_IDLE_TYPE: {
            switch(input) {
              case IDLE_TYPE_OFF:
                idle_type = IdleType::OFF;
                break;
              case IDLE_TYPE_STATIC:
                idle_type = IdleType::STATIC;
                break;
              case IDLE_TYPE_SLOW:
                idle_type = IdleType::SLOW;
                break;
              case IDLE_TYPE_FAST:
                idle_type = IdleType::FAST;
                break;
            }

            reset_inputs();
            break;
          }
          case CONFIG_GROUND_EFFECTS: {
            switch(input) {
              case GROUND_EFFECTS_OFF:
                ground_effects = GroundEffects::OFF;
                break;
              case GROUND_EFFECTS_MATCH_IDLE:
                ground_effects = GroundEffects::MATCH_IDLE;
                break;
              case GROUND_EFFECTS_CLOCK:
                ground_effects = GroundEffects::CLOCK;
                break;
              case GROUND_EFFECTS_PULSE:
                ground_effects = GroundEffects::PULSE;
                break;
            }

            reset_inputs();
            break;
          }
        }

        break;
      }
      case COMMAND_EVENT_ANIMATION: {
        switch(input) {
          case EVENT_ANIMATION_POINT:
            current_animation = EventAnimation::POINT;
            break;
          case EVENT_ANIMATION_CRASH:
            current_animation = EventAnimation::CRASH;
            break;
          case EVENT_ANIMATION_BUS_STOP:
            current_animation = EventAnimation::BUS_STOP;
            break;
          case EVENT_ANIMATION_BUG_SPLAT:
            current_animation = EventAnimation::BUG_SPLAT;
            break;
          case EVENT_ANIMATION_DAWN_GUARD:
            current_animation = EventAnimation::DAWN_GUARD;
            break;
          case EVENT_ANIMATION_ALPHA_FLIGHT:
            current_animation = EventAnimation::ALPHA_FLIGHT;
            break;
          case EVENT_ANIMATION_NIGHT_WATCH:
            current_animation = EventAnimation::NIGHT_WATCH;
            break;
          case EVENT_ANIMATION_ZETA_SHIFT:
            current_animation = EventAnimation::ZETA_SHIFT;
            break;
          case EVENT_ANIMATION_OMEGA_SHIFT:
            current_animation = EventAnimation::OMEGA_SHIFT;
            break;
        }

        // In any event, reset.
        reset_inputs();
        break;
      }
      default:
        // We shouldn't get here once all the commands are coded, but if we
        // do, just reset.
        reset_inputs();
    }
  }
}

/** Resets the serial communication state machine. */
void reset_inputs() {
  current_command = ' ';
  current_config = ' ';
}
