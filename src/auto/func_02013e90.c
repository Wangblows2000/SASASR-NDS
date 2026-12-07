/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_02013f18();

void func_02013e90(s32 p0, s32 p1) {
    s32 v0;
    if ((s32)p1 < 0x18) {
        s32 t1 = *(u8 *)((u8 *)((u8 *)p0 + 0x47) + ((u32)(s32)p1 >> 3));
        *(u8 *)((u8 *)((u8 *)p0 + 0x47) + ((u32)(s32)p1 >> 3)) = (((u32)((1 << ((s32)p1 & 7)) << 0x18) >> 0x18) | *(u8 *)((u8 *)((u8 *)p0 + 0x47) + ((u32)(s32)p1 >> 3)));
        v0 = t1;
    }
    s32 t2 = *(u32 *)data_027e0064;
    if (*(u8 *)((u8 *)*(u32 *)data_027e0064 + 0x1410) == 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t2 + 0x8) + 0x18))(*(u32 *)((u8 *)t2 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t2 + 0x8) + 0x18), v0);
    }
    func_02013f18(p0);
}

#pragma thumb reset
