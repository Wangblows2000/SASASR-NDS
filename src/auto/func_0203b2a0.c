/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114fcc[];
extern u8 data_02114fcd[];
extern u8 data_02118c0c[];
s32 func_02064b70();

void func_0203b2a0(u8 *p0, s32 p1) {
    if (*(u8 *)data_02114fcc != 0) {
        s32 v0 = 0;
        if (*(u8 *)data_02114fcd == 0) {
            v0 = 1;
        }
        func_02064b70(data_02118c0c, v0);
    }
    if ((s32)p1 != 0) {
        s32 t1 = *(u32 *)((u8 *)p0 + 0x8);
        if (t1 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x10))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x10));
        }
    }
}

#pragma thumb reset
