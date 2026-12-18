/*!
  @file
    Definition of the events functions.
*/

#include <Adafruit_NeoPixel.h>
#include <algorithm>
#include <utility>
#include <queue>
#include <vector>

#include "events.h"
#include "globals.h"
#include "events/base_animation.h"

// The last seen event animation.  If this is different from what's given to
// do_event_animation, we need to restart the animation.
EventAnimation last_seen_event = EventAnimation::NONE;

// The current animation queue.
std::queue<std::pair<unsigned long, BaseAnimation*>> anim_queue = {};

const std::vector<BaseAnimation*>& getSequenceForEventAnimation(EventAnimation event) {
  switch(event) {
    case EventAnimation::POINT:
      return ANIMATION_POINT;
    case EventAnimation::CRASH:
      return ANIMATION_CRASH;
    case EventAnimation::BUG_SPLAT:
      return ANIMATION_BUG_SPLAT;
    case EventAnimation::BUS_STOP:
      return ANIMATION_BUS_STOP;
    case EventAnimation::OMEGA_SHIFT:
      return ANIMATION_OMEGA_SHIFT;
    default:
      return ANIMATION_EMPTY;
  }
}

bool do_event_animation(Adafruit_NeoPixel* strip, EventAnimation event, unsigned long now_millis) {
  if(event == EventAnimation::NONE) {
    // If nothing's being animated, stop right away and return false.
    last_seen_event = EventAnimation::NONE;
    return false;
  }

  if(event != last_seen_event) {
    // Aha!  A new event (that isn't NONE)!  Rebuild the queue!
    anim_queue = {};

    const std::vector<BaseAnimation*>& anims = getSequenceForEventAnimation(event);

    unsigned long next_start_millis = now_millis;

    // The first anim object needs to happen immediately, else it will show up
    // "late" (that is, after the queue is created).  It might be a matter of
    // milliseconds, but still, I like to be thorough once in a while.
    anims.front()->init();
    anims.front()->draw(strip, 0);
    strip->show();

    // Now, build the queue.  Each element is a pair of the end time in millis
    // (the first has the current now_millis) and the actual object.
    std::for_each(anims.begin(), anims.end(), [&next_start_millis](BaseAnimation* a) {
      next_start_millis += a->getDuration();
      anim_queue.push(std::make_pair(next_start_millis, a));
    });

    // With the queue made, update last_seen_event.
    last_seen_event = event;
  }

  // Figure out if we need to advance the queue yet.
  while(!anim_queue.empty() && anim_queue.front().first < now_millis) {
    // The queue ISN'T empty yet, and the front of the queue's end time is
    // BEFORE the current time.  Pop!
    anim_queue.pop();

    // And init!
    if(!anim_queue.empty()) {
      anim_queue.front().second->init();
    }
  }

  if(anim_queue.empty()) {
    // The queue is empty!  That means we've processed everything and thus
    // should head back to idle mode.
    return false;
  } else {
    // We've got something to draw!
    auto queue_front = anim_queue.front();

    // Draw the anim object!  For the elapsed time param, the issue is that we
    // have the time it should END and the time it is NOW, so any unsigned math
    // we can do on that will go BACKWARD, hence the awkwardness.
    queue_front.second->draw(strip, queue_front.second->getDuration() - (queue_front.first - now_millis));
    strip->show();
  }
  return true;
}
