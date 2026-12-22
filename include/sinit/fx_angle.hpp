/* Shared helpers for the static-initialiser TUs in src/sinit.
 *
 * Nearly every game TU carries its own copy of the same four file statics: pi,
 * 2.0, 360.0 and 2*pi/360. pi goes through an inline float conversion, so CW
 * initialises it (and the ratio) at start-up from the TU's __sinit function. */
#ifndef SINIT_FX_ANGLE_HPP
#define SINIT_FX_ANGLE_HPP

#include <nitro/types.h>

extern "C" {
fx32 func_020ce1a4(fx32 a, fx32 b); /* multiply */
fx32 func_020cd8e8(fx32 a, fx32 b); /* divide */
}

inline fx32 FxFromFloat(float f)
{
    return (fx32)(f * 4096.0f + 0.5f);
}

#define FX_INT(n) ((n) << 12)

#endif
