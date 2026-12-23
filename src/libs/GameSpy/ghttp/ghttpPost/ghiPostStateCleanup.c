/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 fclose();

void ghiPostStateCleanup(u8 *p0) {
    s32 t0 = *(u32 *)*(u32 *)p0;
    if (t0 != 0) {
        if (t0 == 1) {
            s32 t1 = *(u32 *)((u8 *)p0 + 0x8);
            if (t1 != 0) {
                fclose(t1);
            }
            *(u32 *)((u8 *)p0 + 0x8) = 0;
        }
    }
}

#pragma thumb reset
