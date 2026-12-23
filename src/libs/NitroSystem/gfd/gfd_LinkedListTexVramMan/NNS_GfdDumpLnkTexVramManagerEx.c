/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 mgr_gfd_LinkedListTexVramMan[];
s32 NNSi_GfdDumpLnkVramManFreeListInfo();

void NNS_GfdDumpLnkTexVramManagerEx(s32 p0, s32 p1, s32 p2) {
    if ((s32)p0 != 0) {
        NNSi_GfdDumpLnkVramManFreeListInfo(*(u32 *)mgr_gfd_LinkedListTexVramMan, p0, p2, p0);
    }
    if (*(u32 *)((u8 *)mgr_gfd_LinkedListTexVramMan + 0x10) != 0) {
        if ((s32)p1 != 0) {
            NNSi_GfdDumpLnkVramManFreeListInfo(*(u32 *)((u8 *)mgr_gfd_LinkedListTexVramMan + 0x4), p1, p2);
        }
    }
}

#pragma thumb reset
