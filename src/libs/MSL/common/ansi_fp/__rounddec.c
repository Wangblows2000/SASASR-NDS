/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 __must_round();
s32 __dorounddecup();

void __rounddec(u8 *p0, s32 p1) {
    if ((s32)p1 > 0) {
        s32 t0 = *(u8 *)((u8 *)p0 + 0x4);
        if ((s32)p1 < t0) {
            s32 t1 = __must_round(p0, p1, t0);
            *(u8 *)((u8 *)p0 + 0x4) = p1;
            if (t1 >= 0) {
                __dorounddecup(p0, p1);
            }
        }
    }
}

#pragma thumb reset
