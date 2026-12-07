/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121e1c[];

void func_020be930(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0xc);
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x828);
    if ((u32)(s32)p0 >= (u32)(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x828) - *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x82c))) {
        s32 t2 = *(u32 *)((u8 *)t0 + 0x824);
        if (t2 != 0) {
            ((s32 (*)())*(u32 *)data_02121e1c)(t2, *(u32 *)data_02121e1c, 0x828, t1);
        }
        *(u32 *)((u8 *)t0 + 0x824) = 0;
        return;
    }
    *(u32 *)((u8 *)t0 + 0x82c) = (*(u32 *)((u8 *)t0 + 0x82c) + (s32)p0);
}

#pragma thumb reset
