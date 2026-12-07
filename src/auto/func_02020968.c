/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e006c[];
s32 func_02031e64();
s32 func_02031f90();
s32 func_02007614();

void func_02020968(u8 *p0) {
    s32 t0 = func_02031e64(*(u32 *)data_027e006c);
    if (t0 != 0) {
        if (*(u8 *)((u8 *)t0 + 0xacc) == 0) {
            s32 t1 = *(u32 *)((u8 *)p0 + 0x4);
            s32 t2 = func_02031f90(*(u32 *)data_027e006c, 0xacc);
            *(u32 *)((u8 *)p0 + 0x4) = t2;
            if ((u32)t1 >= (u32)0x12c) {
                if ((u32)t2 < (u32)0x12c) {
                    func_02007614(*(u32 *)((u8 *)*(u32 *)data_027e006c + 0x4c), 0x5af27599, 0x78);
                }
            }
        }
    }
}

#pragma thumb reset
