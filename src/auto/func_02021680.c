/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
extern u8 data_027e006c[];
s32 func_02031f90();
s32 func_02021518();

void func_02021680(s32 p0) {
    s32 t0 = *(u32 *)data_027e0064;
    if (*(u32 *)((u8 *)*(u32 *)data_027e0064 + 0xb20) != 0) {
        s32 t1 = func_02031f90(*(u32 *)data_027e006c, t0);
        if (t1 == 0) {
            if (*(u8 *)((u8 *)p0 + 0x211) != 0) {
                func_02021518(p0);
            }
        }
    }
}

#pragma thumb reset
