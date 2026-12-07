/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 func_02060224();

s32 func_0205f660(s32 p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = func_02060224(p0);
    return t0;
}
