/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020751c8();
s32 func_0208f8f4();
s32 func_020d5174();
extern u8 data_027e0064[];

s32 func_020157f0(s32 p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)0x40) {
        s32 t0 = func_020751c8(((s32)((u8 *)p0 + 0x40) + (0xc * (s32)p1)));
        if (t0 != 0) {
            func_0208f8f4(((s32)((u8 *)p0 + 0x40) + (0xc * (s32)p1)));
            func_020d5174(((s32)((u8 *)p0 + 0x360) + (0x14 * (s32)p1)), 0, 0x14);
            s32 t1 = *(u32 *)data_027e0064;
            if (*(u8 *)((u8 *)*(u32 *)data_027e0064 + 0x1410) == 0) {
                ((s32 (*)())*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18))(*(u32 *)((u8 *)t1 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)t1 + 0x8) + 0x18));
            }
            s32 t2 = *(u32 *)data_027e0064;
            if (*(u8 *)((u8 *)*(u32 *)data_027e0064 + 0x1410) == 0) {
                *(u8 *)((u8 *)t2 + 0x1412) = 1;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}

#pragma thumb reset
