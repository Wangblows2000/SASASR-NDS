/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 get_targetip();
s32 inq_arpcache();

s32 no_need_inq(void) {
    s32 t0 = get_targetip();
    if (t0 == 0) {
        return 1;
    }
    s32 t1 = inq_arpcache(t0);
    return t1;
}

#pragma thumb reset
