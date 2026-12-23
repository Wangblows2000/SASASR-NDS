/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

extern u8 sModsFastMem[];

void Mods_SetItcm(s32 p0, s32 p1) {
    *(u32 *)((u8 *)sModsFastMem + 0x18) = p0;
    *(u32 *)((u8 *)sModsFastMem + 0x14) = ((s32)p1 & ~3);
    *(u32 *)((u8 *)sModsFastMem + 0x8) = 0;
}
