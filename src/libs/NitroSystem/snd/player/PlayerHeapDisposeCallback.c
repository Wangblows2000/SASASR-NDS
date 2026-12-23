/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_SndHeapDestroy();
extern u8 sPlayer[];
s32 NNS_FndRemoveListObject();

void PlayerHeapDisposeCallback(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        NNS_SndHeapDestroy(t0);
        s32 t1 = *(u32 *)((u8 *)p0 + 0xc);
        if (t1 != 0) {
            *(u32 *)((u8 *)t1 + 0x8) = 0;
            return;
        }
        NNS_FndRemoveListObject((((s32)sPlayer + (*(u32 *)((u8 *)p0 + 0x10) * 0x24)) + 0xc), p0, sPlayer);
    }
}

#pragma thumb reset
