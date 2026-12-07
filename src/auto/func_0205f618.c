/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 func_02060060();

s32 func_0205f618(s32 p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = func_02060060(p0);
    return (t0 == 1);
}
