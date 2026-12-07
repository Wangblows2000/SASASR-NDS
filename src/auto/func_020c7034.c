/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d90d8();
s32 func_020d95f0();
s32 func_020d94a4();
s32 func_020d95ac();

void func_020c7034(u8 *p0) {
    if (((s32)(*(u32 *)((u8 *)p0 + 0x2c) << 0x1e) >> 0x1f) != 0) {
        func_020d90d8(*(u32 *)((u8 *)p0 + 0x4c), 0, (1 << *(u32 *)((u8 *)p0 + 0x48)), 0);
        s32 t0 = func_020d95f0();
        func_020d94a4(1);
        func_020d95ac(t0);
    }
}

#pragma thumb reset
