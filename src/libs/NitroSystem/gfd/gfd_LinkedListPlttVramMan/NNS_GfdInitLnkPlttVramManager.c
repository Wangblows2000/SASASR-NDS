/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 mgr_gfd_LinkedListPlttVramMan[];
s32 NNS_GfdResetLnkPlttVramState();
void NNS_GfdAllocLnkPlttVram();
extern u8 NNS_GfdDefaultFuncAllocPlttVram[];
void NNS_GfdFreeLnkPlttVram();
extern u8 NNS_GfdDefaultFuncFreePlttVram[];

void NNS_GfdInitLnkPlttVramManager(s32 p0, s32 p1, s32 p2, s32 p3) {
    *(u32 *)((u8 *)mgr_gfd_LinkedListPlttVramMan + 0x8) = p0;
    *(u32 *)((u8 *)mgr_gfd_LinkedListPlttVramMan + 0xc) = p1;
    *(u32 *)((u8 *)mgr_gfd_LinkedListPlttVramMan + 0x10) = p2;
    NNS_GfdResetLnkPlttVramState(p0, p1, p2, mgr_gfd_LinkedListPlttVramMan);
    if ((s32)p3 != 0) {
        *(u32 *)NNS_GfdDefaultFuncAllocPlttVram = (u32)NNS_GfdAllocLnkPlttVram;
        *(u32 *)NNS_GfdDefaultFuncFreePlttVram = (u32)NNS_GfdFreeLnkPlttVram;
    }
}

#pragma thumb reset
