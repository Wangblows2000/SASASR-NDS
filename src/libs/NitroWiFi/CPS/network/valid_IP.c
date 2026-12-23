/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 is_broadcast();
s32 is_multicast();

s32 valid_IP(s32 p0, s32 p1) {
    if ((s32)p0 != 0) {
        s32 t0 = is_broadcast();
        if (t0 == 0) {
            s32 t1 = is_multicast(p0);
            if (t1 == 0) {
                if ((s32)p1 != 0) {
                    s32 t2 = is_broadcast(p1);
                    if (t2 == 0) {
                        s32 t3 = is_multicast(p1);
                        if (t3 == 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

#pragma thumb reset
