// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

extern u32 mgr_gfd_LinkedListTexVramMan;
extern u32 data_0212414c;
extern u32 data_02124150;
BOOL NNSi_GfdAllocLnkVram(void *mgr, void *p1, u32 *addr, u32 size);

u32 NNS_GfdAllocLnkTexVram(u32 size, u32 is4x4) {
    u32 sz;
    u32 addr;
    BOOL ok;
    if (size == 0) {
        sz = 0x10;
    } else {
        sz = (size + 0xf) & ~0xf;
    }
    if (sz >= 0x7fff0) return 0;
    {
        u32 *pAddr;
        void *mgr;
        if (is4x4) {
            pAddr = &addr;
            mgr = &data_0212414c;
        } else {
            pAddr = &addr;
            mgr = &mgr_gfd_LinkedListTexVramMan;
        }
        ok = NNSi_GfdAllocLnkVram(mgr, &data_02124150, pAddr, sz);
    }
    if (ok) {
        return (is4x4 << 31) | (((sz >> 4) << 16) | ((addr << 13) >> 16));
    }
    return 0;
}

#pragma thumb reset
