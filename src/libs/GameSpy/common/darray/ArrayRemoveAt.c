/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ArrayNth();
s32 memmove();

void ArrayRemoveAt(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)p0;
    s32 t1 = (*(u32 *)p0 - 0x1);
    if ((s32)p1 < t1) {
        s32 t2 = ArrayNth(p0, p1, t0);
        s32 t3 = ArrayNth(p0, ((u8 *)p1 + 0x1));
        memmove(t2, t3, (*(u32 *)((u8 *)p0 + 0x8) * (t1 - (s32)p1)), *(u32 *)((u8 *)p0 + 0x8));
    }
    *(u32 *)p0 = (*(u32 *)p0 - 0x1);
}

#pragma thumb reset
