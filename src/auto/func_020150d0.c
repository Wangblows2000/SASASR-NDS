/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];

void func_020150d0(s32 p0, u8 *p1) {
    s32 t0 = *(u16 *)p1;
    if (t0 != 0xffff) {
        *(u16 *)p1 = (t0 + 0x1);
        s32 t1 = *(u32 *)data_027e0064;
        if (*(u8 *)((u8 *)*(u32 *)data_027e0064 + 0x1410) == 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18))(*(u32 *)((u8 *)t1 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18), t0);
        }
    }
}

#pragma thumb reset
