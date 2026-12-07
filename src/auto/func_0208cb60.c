/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d64c0();
s32 func_020cda84();
s32 func_020d86f4();
s32 func_020d649c();

void func_0208cb60(u8 *p0, s32 p1) {
    s32 t0 = func_020d64c0(1);
    s32 t1 = func_020cda84((*(u8 *)((u8 *)p0 + 0x3) + 0x1), *(u16 *)p0);
    s32 t2 = *(u8 *)((u8 *)p0 + 0x2);
    if (t1 == t2) {
        func_020d86f4(t2);
    }
    *(u32 *)((u8 *)((s32)p0 + (*(u8 *)((u8 *)p0 + 0x3) << 2)) + 0x4) = p1;
    *(u8 *)((u8 *)p0 + 0x3) = t1;
    func_020d649c(t0);
}

#pragma thumb reset
