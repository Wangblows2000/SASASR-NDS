/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d5208();
extern u8 data_02114d7c[];
s32 func_0201f81c();
s32 func_0201f840();

void func_0204a154(u8 *p0, u8 *p1) {
    s32 t0 = *(u8 *)((u8 *)p1 + 0x4);
    if (t0 != 0) {
        if ((u32)t0 < (u32)2) {
            if ((u32)t0 < (u32)2) {
                func_020d5208(((u8 *)p1 + 0x5), *(u32 *)((u8 *)((s32)p0 + (t0 << 2)) + 0x4), 0x18);
                s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)((s32)p0 + (*(u8 *)((u8 *)p1 + 0x4) << 2)) + 0x4) + 0x14);
                s32 t2 = func_0201f81c(*(u32 *)data_02114d7c, *(u8 *)p0);
                if (t1 != t2) {
                    func_0201f840(*(u32 *)data_02114d7c, *(u8 *)p0, t1);
                }
            }
        }
    }
}

#pragma thumb reset
