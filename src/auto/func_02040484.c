/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020d8410();

void func_02040484(u8 *p0, u8 *p1) {
    s32 t0 = func_020d83fc();
    s32 v1 = *(u32 *)((u8 *)p0 + 0x4);
    if (*(u32 *)((u8 *)p0 + 0x4) == 0) {
        *(u32 *)p0 = p1;
        *(u32 *)((u8 *)p0 + 0x4) = p1;
        *(u32 *)p1 = 0;
        *(u32 *)((u8 *)p1 + 0x4) = 0;
        v1 = 0;
    } else {
        *(u32 *)p1 = 0;
        *(u32 *)((u8 *)p1 + 0x4) = *(u32 *)((u8 *)p0 + 0x4);
        s32 t2 = *(u32 *)((u8 *)p0 + 0x4);
        *(u32 *)t2 = (u32)p1;
        *(u32 *)((u8 *)p0 + 0x4) = (u32)p1;
        v1 = t2;
    }
    func_020d8410(t0, v1);
}

#pragma thumb reset
