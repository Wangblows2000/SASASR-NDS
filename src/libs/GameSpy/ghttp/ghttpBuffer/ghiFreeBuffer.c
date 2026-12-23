/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsifree();
s32 memset();

void ghiFreeBuffer(u8 *p0) {
    if ((s32)p0 != 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
        if (t0 != 0) {
            s32 t1 = *(u32 *)((u8 *)p0 + 0x1c);
            if (t1 == 0) {
                gsifree(t0, t1);
            }
            memset(p0, 0, 0x24);
        }
    }
}

#pragma thumb reset
