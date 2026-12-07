/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];

void func_02015158(s32 p0, u8 *p1, s32 p2) {
    if ((u32)(s32)p2 >= (u32)*(u16 *)p1) {
        *(u16 *)p1 = p2;
        s32 t0 = *(u32 *)data_027e0064;
        if (*(u8 *)((u8 *)*(u32 *)data_027e0064 + 0x1410) == 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t0 + 0x8) + 0x18))(*(u32 *)((u8 *)t0 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t0 + 0x8) + 0x18));
        }
    }
}

#pragma thumb reset
