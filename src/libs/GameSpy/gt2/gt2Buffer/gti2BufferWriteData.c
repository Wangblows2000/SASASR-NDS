/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 strlen();
s32 memcpy();

void gti2BufferWriteData(u8 *p0, s32 p1, s32 p2) {
    if ((s32)p1 != 0) {
        if ((s32)p2 != 0) {
            s32 v0 = (s32)p2;
            if ((s32)p2 == -1) {
                s32 t1 = strlen(p1);
                v0 = t1;
            }
            memcpy((*(u32 *)p0 + *(u32 *)((u8 *)p0 + 0x8)), p1, v0);
            *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + v0);
        }
    }
}

#pragma thumb reset
