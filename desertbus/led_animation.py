#!/usr/bin/env python3

from enum import StrEnum

class LedAnimation(StrEnum):
    """LED animations that may occur."""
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
