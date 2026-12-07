/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206dd18();

s32 func_0206db20(s32 p0, u8 *p1) {
    u32 t0 = *(u32 *)p1;
    u32 t1 = *(u32 *)((u8 *)t0 + 0x8);
    u32 t2 = *(u32 *)((u8 *)t1 + 0x4);
    u32 t3 = *(u32 *)((u8 *)t2 + 0x4);
    u32 t4 = *(u32 *)((u8 *)t2 + 0x8);
    *(u32 *)p1 = t2;
    u32 t5 = *(u32 *)((u8 *)t0 + 0xc);
    *(u32 *)((u8 *)t2 + 0xc) = t5;
    *(u32 *)((u8 *)t2 + 0x4) = t0;
    *(u32 *)((u8 *)t0 + 0xc) = t2;
    *(u32 *)((u8 *)t2 + 0x8) = t1;
    *(u32 *)((u8 *)t1 + 0xc) = t2;
    *(u32 *)((u8 *)t0 + 0x8) = t3;
    if (t3 != 0) {
        *(u32 *)((u8 *)t3 + 0xc) = t0;
    }
    *(u32 *)((u8 *)t1 + 0x4) = t4;
    if (t4 != 0) {
        *(u32 *)((u8 *)t4 + 0xc) = t1;
    }
    func_0206dd18(p0, t0, t0, t4);
    func_0206dd18(p0, t1);
    func_0206dd18(p0, t2);
    return t2;
}

#pragma thumb reset
