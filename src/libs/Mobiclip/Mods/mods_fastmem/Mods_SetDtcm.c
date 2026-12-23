/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

extern u8 sModsFastMem[];

void Mods_SetDtcm(s32 p0, s32 p1) {
    *(u32 *)((u8 *)sModsFastMem + 0x10) = p0;
    *(u32 *)((u8 *)sModsFastMem + 0xc) = ((s32)p1 & ~3);
    *(u32 *)((u8 *)sModsFastMem + 0x4) = 0;
    *(u32 *)sModsFastMem = 0;
    *(u32 *)((u8 *)sModsFastMem + 0x20) = 0;
}
