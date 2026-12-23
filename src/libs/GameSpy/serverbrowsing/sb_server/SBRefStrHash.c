/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTokenPos_sb_server[];
void RefStringCompare();
void RefStringHash();
void RefStringFree();
s32 TableNew2();

void SBRefStrHash(void) {
    if (*(u32 *)((u8 *)sTokenPos_sb_server + 0x4) == 0) {
        s32 t0 = TableNew2(8, 0x64, 2, (u32)RefStringHash, (u32)RefStringCompare, (u32)RefStringFree);
        *(u32 *)((u8 *)sTokenPos_sb_server + 0x4) = t0;
    }
}

#pragma thumb reset
