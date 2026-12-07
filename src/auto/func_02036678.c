/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020211b4();
extern u8 data_02107914[];
extern u8 data_027e0064[];

s32 func_02036678(u8 *p0) {
    func_020211b4();
    *(u32 *)p0 = (u32)data_02107914;
    *(u32 *)((u8 *)p0 + 0x214) = 0;
    *(u8 *)((u8 *)*(u32 *)data_027e0064 + 0xbcf) = 0;
    *(u32 *)((u8 *)*(u32 *)data_027e0064 + 0xb10) = 0x1869f;
    return (s32)p0;
}

#pragma thumb reset
