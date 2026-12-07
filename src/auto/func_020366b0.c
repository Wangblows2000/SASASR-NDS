/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02107914[];
extern u8 data_027e0064[];

s32 func_020366b0(u8 *p0) {
    *(u32 *)p0 = (u32)data_02107914;
    *(u32 *)((u8 *)*(u32 *)data_027e0064 + 0xb98) = 0;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x214);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4), 0);
    }
    return (s32)p0;
}

#pragma thumb reset
