#!/usr/bin/env python3

from desertbus.shift_data import Shift
from desertbus.config import get_setting, ConfigKey, IdleLedFade, GroundEffects
from enum import StrEnum
import logging
import serial

logger = logging.getLogger(__name__)

_ser = None

# These constants all match serial_constants.h on the Pico side of things.
_REQUEST_CONFIG = '?'

_COMMAND_EVENT_ANIMATION = 'E'
_COMMAND_STOP_EVENT = 'X'
_COMMAND_SET_IDLE_ANIMATION = 'I'
_COMMAND_UPDATE_CONFIG = 'U'

_CONFIG_IDLE_TYPE = 't'
_CONFIG_GROUND_EFFECTS = 'g'

_IDLE_TYPE_OFF = '0'
_IDLE_TYPE_STATIC = '1'
_IDLE_TYPE_SLOW = '2'
_IDLE_TYPE_FAST = '3'

_GROUND_EFFECTS_OFF = '0'
_GROUND_EFFECTS_MATCH_IDLE = '1'
_GROUND_EFFECTS_PULSE = '2'
_GROUND_EFFECTS_CLOCK = '3'

_IDLE_ANIMATION_DAWNGUARD = '0'
_IDLE_ANIMATION_ALPHAFLIGHT = '1'
_IDLE_ANIMATION_NIGHTWATCH = '2'
_IDLE_ANIMATION_ZETASHIFT = '3'
_IDLE_ANIMATION_OMEGASHIFT = '4'

_EVENT_ANIMATION_POINT = '0'
_EVENT_ANIMATION_CRASH = '1'
_EVENT_ANIMATION_BUS_STOP = '2'
_EVENT_ANIMATION_BUG_SPLAT = '3'
_EVENT_ANIMATION_DAWN_GUARD = '4'
_EVENT_ANIMATION_ALPHA_FLIGHT = '5'
_EVENT_ANIMATION_NIGHT_WATCH = '6'
_EVENT_ANIMATION_ZETA_SHIFT = '7'
_EVENT_ANIMATION_OMEGA_SHIFT = '8'

class Animation(StrEnum):
    """Event animations that may occur.  Technically, this doesn't really belong
    in serial_dispatcher, but given it covers both shift transitions and events
    (so it doesn't belong in either of those), I don't really have any better
    place to put it at the moment."""
    # A point has been scored.
    POINT = 'Point'
    # The bus has crashed.
    CRASH = 'Crash'
    # A bus stop has been achieved.
    BUS_STOP = 'BusStop'
    # A bug has splatted.
    BUG_SPLAT = 'BugSplat'
    # Dawn Guard has begun.
    DAWN_GUARD = 'DawnGuard'
    # Alpha Flight has begun.
    ALPHA_FLIGHT = 'AlphaFlight'
    # Night Watch has begun.
    NIGHT_WATCH = 'NightWatch'
    # LLLLLLLET'S GET READY TO RUMBLE!!!!!
    ZETA_SHIFT = 'ZetaShift'
    # Omega Shift has begun.
    OMEGA_SHIFT = 'OmegaShift'

def init_serial():
    """Initializes serial communications.  If serial's already initialized, does
    nothing.  If something goes wrong, SerialException will be raised."""
    global _ser

    if not is_serial_ready():
        _ser = serial.Serial('/dev/serial0', 9600, timeout = 5)

def close_serial():
    """Closes serial communications.  If serial isn't ready, does nothing."""
    global _ser

    if is_serial_ready():
        try:
            _ser.close()
        except:
            pass

    _ser = None

def is_serial_ready() -> bool:
    """Returns true if serial is ready to go, false if it isn't."""
    return _ser is not None

def handle_config_request(shift: Shift):
    """Checks for an incoming config request from the Pico and acts
    accordingly."""
    if not is_serial_ready():
        logger.error('Tried to check for config requests, but _ser was None?')
        return

    while _ser.in_waiting > 0:
        try:
            incoming = _ser.read(1).decode()
        except UnicodeDecodeError:
            # Ignore decoder errors.  Anything can happen there serial-wise.
            # The Pico screams a lot while it flashes new data.
            continue

        if incoming == _REQUEST_CONFIG:
            # Aha!  The Pico needs our help!  Dispatch the config AND the
            # current shift.
            logger.info('Received request for config from the Pico, dispatching now...')
            change_shift(shift)
            dispatch_config()

def dispatch_config():
    """Dispatches all relevant config settings to serial."""
    logger.info('Dispatching all config data...')

    change_idle_type(get_setting(ConfigKey.IDLE_LED_FADE))
    change_ground_effects(get_setting(ConfigKey.GROUND_EFFECTS))

def change_shift(shift: Shift):
    """Sends the command to change the current idle colors for the shift."""
    match(shift):
        case Shift.DAWN_GUARD:
            _dispatch(_COMMAND_SET_IDLE_ANIMATION + _IDLE_ANIMATION_DAWNGUARD)
        case Shift.ALPHA_FLIGHT:
            _dispatch(_COMMAND_SET_IDLE_ANIMATION + _IDLE_ANIMATION_ALPHAFLIGHT)
        case Shift.NIGHT_WATCH:
            _dispatch(_COMMAND_SET_IDLE_ANIMATION + _IDLE_ANIMATION_NIGHTWATCH)
        case Shift.ZETA_SHIFT:
            _dispatch(_COMMAND_SET_IDLE_ANIMATION + _IDLE_ANIMATION_ZETASHIFT)
        case Shift.OMEGA_SHIFT:
            _dispatch(_COMMAND_SET_IDLE_ANIMATION + _IDLE_ANIMATION_OMEGASHIFT)
        case _:
            raise ValueError(f"Invalid value passed to change_shift(): {shift}")

def change_idle_type(fade: IdleLedFade):
    """Sends the command to change the fade type for the LEDs."""
    match(fade):
        case IdleLedFade.OFF:
            _dispatch(_COMMAND_UPDATE_CONFIG + _CONFIG_IDLE_TYPE + _IDLE_TYPE_OFF)
        case IdleLedFade.STATIC:
            _dispatch(_COMMAND_UPDATE_CONFIG + _CONFIG_IDLE_TYPE + _IDLE_TYPE_STATIC)
        case IdleLedFade.SLOW:
            _dispatch(_COMMAND_UPDATE_CONFIG + _CONFIG_IDLE_TYPE + _IDLE_TYPE_SLOW)
        case IdleLedFade.FAST:
            _dispatch(_COMMAND_UPDATE_CONFIG + _CONFIG_IDLE_TYPE + _IDLE_TYPE_FAST)
        case _:
            raise ValueError(f"Invalid value passed to change_idle_type(): {fade}")

def change_ground_effects(effect: GroundEffects):
    """Sends the command to change the ground effects."""
    match(effect):
        case GroundEffects.OFF:
            _dispatch(_COMMAND_UPDATE_CONFIG + _CONFIG_GROUND_EFFECTS + _GROUND_EFFECTS_OFF)
        case GroundEffects.MATCH_IDLE:
            _dispatch(_COMMAND_UPDATE_CONFIG + _CONFIG_GROUND_EFFECTS + _GROUND_EFFECTS_MATCH_IDLE)
        case GroundEffects.PULSE:
            _dispatch(_COMMAND_UPDATE_CONFIG + _CONFIG_GROUND_EFFECTS + _GROUND_EFFECTS_PULSE)
        case GroundEffects.CLOCK:
            _dispatch(_COMMAND_UPDATE_CONFIG + _CONFIG_GROUND_EFFECTS + _GROUND_EFFECTS_CLOCK)
        case _:
            raise ValueError(f"Invalid value passed to change_ground_effects(): {effect}")

def start_animation(animation: Animation):
    """Sends the command to start an event animation."""
    match(animation):
        case Animation.POINT:
            _dispatch(_COMMAND_EVENT_ANIMATION + _EVENT_ANIMATION_POINT)
        case Animation.CRASH:
            _dispatch(_COMMAND_EVENT_ANIMATION + _EVENT_ANIMATION_CRASH)
        case Animation.BUS_STOP:
            _dispatch(_COMMAND_EVENT_ANIMATION + _EVENT_ANIMATION_BUS_STOP)
        case Animation.BUG_SPLAT:
            _dispatch(_COMMAND_EVENT_ANIMATION + _EVENT_ANIMATION_BUG_SPLAT)
        case Animation.DAWN_GUARD:
            _dispatch(_COMMAND_EVENT_ANIMATION + _EVENT_ANIMATION_DAWN_GUARD)
        case Animation.ALPHA_FLIGHT:
            _dispatch(_COMMAND_EVENT_ANIMATION + _EVENT_ANIMATION_ALPHA_FLIGHT)
        case Animation.NIGHT_WATCH:
            _dispatch(_COMMAND_EVENT_ANIMATION + _EVENT_ANIMATION_NIGHT_WATCH)
        case Animation.ZETA_SHIFT:
            _dispatch(_COMMAND_EVENT_ANIMATION + _EVENT_ANIMATION_ZETA_SHIFT)
        case Animation.OMEGA_SHIFT:
            _dispatch(_COMMAND_EVENT_ANIMATION + _EVENT_ANIMATION_OMEGA_SHIFT)
        case _:
            raise ValueError(f"Invalid value passed to start_animation(): {animation}")

def stop_animation():
    """Sends the command to stop any ongoing events and return to idle."""
    _dispatch(_COMMAND_STOP_EVENT)

def _dispatch(to_write):
    """Dispatches the given string to serial.  You probably want to wrap this in
    a try block, though I don't know what you'd do if something goes wrong."""
    if _ser is not None:
        # Out it goes!
        logger.debug(f'Dispatching to serial: "{to_write}"')
        _ser.write(to_write.encode())
    else:
        logger.error(f'Tried to dispatch "{to_write}" to serial, but _ser was None?')
