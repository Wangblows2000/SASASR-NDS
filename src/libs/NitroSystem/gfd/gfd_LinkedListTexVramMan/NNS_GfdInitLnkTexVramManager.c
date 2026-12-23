#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    u32 f0c;
    u32 f10;
    u32 f14;
    u32 f18;
} UnkVramState_020c0d74;

extern UnkVramState_020c0d74 mgr_gfd_LinkedListTexVramMan;
extern void *NNS_GfdDefaultFuncAllocTexVram;
extern void *NNS_GfdDefaultFuncFreeTexVram;

void NNS_GfdResetLnkTexVramState(void);
u32 NNS_GfdAllocLnkTexVram();
void NNS_GfdFreeLnkTexVram();

#pragma thumb on
void NNS_GfdInitLnkTexVramManager(u32 a, u32 b, u32 c, u32 d, BOOL useDefault) {
    mgr_gfd_LinkedListTexVramMan.f0c = a;
    mgr_gfd_LinkedListTexVramMan.f10 = b;
    mgr_gfd_LinkedListTexVramMan.f14 = c;
    mgr_gfd_LinkedListTexVramMan.f18 = d;
    NNS_GfdResetLnkTexVramState();
    if (useDefault) {
        NNS_GfdDefaultFuncAllocTexVram = (void *)NNS_GfdAllocLnkTexVram;
        NNS_GfdDefaultFuncFreeTexVram = (void *)NNS_GfdFreeLnkTexVram;
    }
}
#pragma thumb reset
