/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTokenPos_sb_server[];
s32 TableCount();
s32 TableFree();

void SBRefStrHashCleanup(void) {
    s32 t0 = *(u32 *)((u8 *)sTokenPos_sb_server + 0x4);
    if (t0 != 0) {
        s32 t1 = TableCount(t0);
        if (t1 == 0) {
            TableFree(*(u32 *)((u8 *)sTokenPos_sb_server + 0x4));
            *(u32 *)((u8 *)sTokenPos_sb_server + 0x4) = 0;
        }
    }
}

#pragma thumb reset
