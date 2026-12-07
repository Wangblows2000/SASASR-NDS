/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209ae5c();

void func_0209efa0(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x174) != 0) {
        s32 t0 = func_0209ae5c(*(u32 *)((u8 *)p0 + 0x164));
        ((s32 (*)())*(u32 *)((u8 *)p0 + 0x174))(*(u32 *)((u8 *)p0 + 0x4), *(u32 *)((u8 *)p0 + 0x16c), *(u32 *)((u8 *)p0 + 0x170), *(u32 *)((u8 *)p0 + 0x168), t0, *(u32 *)((u8 *)p0 + 0x48));
    }
}

#pragma thumb reset
