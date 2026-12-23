#include <nitro/types.h>
#include "libs/Mobiclip/Mods/mods_fastmem.h"

s32 Mods_GetItcmSize(void) {
    return 0x659c;
}

s32 Mods_GetDtcmSize(void) {
    return 0x2580;
}

void Mods_SetItcm(s32 p0, s32 p1) {
    *(u32 *)((u8 *)((u8 *)&sModsFastMem) + 0x18) = p0;
    *(u32 *)((u8 *)((u8 *)&sModsFastMem) + 0x14) = ((s32)p1 & ~3);
    *(u32 *)((u8 *)((u8 *)&sModsFastMem) + 0x8) = 0;
}

void Mods_SetDtcm(s32 p0, s32 p1) {
    *(u32 *)((u8 *)((u8 *)&sModsFastMem) + 0x10) = p0;
    *(u32 *)((u8 *)((u8 *)&sModsFastMem) + 0xc) = ((s32)p1 & ~3);
    *(u32 *)((u8 *)((u8 *)&sModsFastMem) + 0x4) = 0;
    *(u32 *)((u8 *)&sModsFastMem) = 0;
    *(u32 *)((u8 *)((u8 *)&sModsFastMem) + 0x20) = 0;
}

