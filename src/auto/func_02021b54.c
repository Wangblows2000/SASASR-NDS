/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020211dc();
extern u8 data_027e0064[];
extern u8 data_027e006c[];
s32 func_02007e44();
s32 func_02031f70();

void func_02021b54(s32 p0) {
    func_020211dc();
    *(u32 *)((u8 *)*(u32 *)data_027e0064 + 0xb10) = 1;
    func_02007e44(*(u32 *)((u8 *)*(u32 *)data_027e006c + 0x4c), 4);
    func_02031f70(*(u32 *)data_027e006c, *(u32 *)((u8 *)*(u32 *)data_027e0064 + 0xb20), 1);
    *(u8 *)((u8 *)p0 + 0x211) = 1;
}

#pragma thumb reset
