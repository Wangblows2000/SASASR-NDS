/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

extern u8 data_02118bac[];

void func_02060ae8(s32 p0, s32 p1) {
    *(u32 *)((u8 *)data_02118bac + 0x10) = p0;
    *(u32 *)((u8 *)data_02118bac + 0xc) = ((s32)p1 & ~3);
    *(u32 *)((u8 *)data_02118bac + 0x4) = 0;
    *(u32 *)data_02118bac = 0;
    *(u32 *)((u8 *)data_02118bac + 0x20) = 0;
}
