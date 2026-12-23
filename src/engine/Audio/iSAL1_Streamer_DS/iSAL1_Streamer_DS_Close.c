/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Streamer_Close();
s32 NNS_SndStrmHandleRelease();
s32 NNS_SndHeapDestroy();

s32 iSAL1_Streamer_DS_Close(u8 *p0) {
    s32 t0 = iSAL1_Streamer_Close();
    if (t0 != 0) {
        return 1;
    }
    NNS_SndStrmHandleRelease(((u8 *)p0 + 0x820c));
    NNS_SndHeapDestroy(*(u32 *)((u8 *)p0 + 0x8168));
    *(u32 *)((u8 *)p0 + 0x8168) = 0;
    *(u32 *)((u8 *)p0 + 0x7c) = 1;
    return 0;
}

#pragma thumb reset
