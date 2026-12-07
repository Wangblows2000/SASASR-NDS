/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0203d2ec();

void func_0200b5dc(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        if (*(u32 *)((u8 *)p0 + 0x8) != 0) {
            s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
            if (t0 != 0) {
                func_0203d2ec(t0);
            }
            s32 t1 = *(u32 *)((u8 *)((s32)p0 + (*(u32 *)((u8 *)p0 + 0x8) << 2)) + 0x18);
            if (t1 != 0) {
                func_0203d2ec(t1);
            }
        }
    }
}

#pragma thumb reset
