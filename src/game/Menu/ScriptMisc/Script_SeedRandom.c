/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sScriptRandom[];

void Script_SeedRandom(s32 p0, u8 *p1) {
    *(u32 *)sScriptRandom = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    *(u32 *)((u8 *)sScriptRandom + 0x4) = 0x5d588b65;
    *(u32 *)((u8 *)sScriptRandom + 0x8) = 0x269ec3;
}

#pragma thumb reset
