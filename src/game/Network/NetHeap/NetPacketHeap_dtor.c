/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_FndDestroyExpHeap();
s32 NetHeap_Free();

s32 NetPacketHeap_dtor(u8 *p0) {
    NNS_FndDestroyExpHeap(*(u32 *)((u8 *)p0 + 0x8));
    NetHeap_Free(*(u32 *)p0, *(u32 *)((u8 *)p0 + 0x4));
    return (s32)p0;
}

#pragma thumb reset
