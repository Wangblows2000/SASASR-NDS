#include <nitro/types.h>

#pragma thumb on

extern u32 mgr_gfd_LinkedListPlttVramMan;
extern u32 data_02124168;
BOOL NNSi_GfdAllocLnkVramAligned(void *mgr, void *p1, u32 *addr, u32 size, u32 align);
BOOL NNSi_GfdFreeLnkVram(void *mgr, void *p1, u32 addr, u32 size);

u32 NNS_GfdAllocLnkPlttVram(u32 size, u32 is4pltt) {
    u32 sz;
    u32 addr;
    BOOL ok;
    if (size == 0) {
        sz = 8;
    } else {
        sz = (size + 7) & ~7;
    }
    if (sz >= 0x7fff8) return 0;
    if (is4pltt) {
        ok = NNSi_GfdAllocLnkVramAligned(&mgr_gfd_LinkedListPlttVramMan, &data_02124168, &addr, sz, 8);
        if (addr + sz > 0x10000) {
            NNSi_GfdFreeLnkVram(&mgr_gfd_LinkedListPlttVramMan, &data_02124168, addr, sz);
            return 0;
        }
    } else {
        ok = NNSi_GfdAllocLnkVramAligned(&mgr_gfd_LinkedListPlttVramMan, &data_02124168, &addr, sz, 0x10);
    }
    if (ok) {
        return ((sz >> 3) << 16) | ((addr << 13) >> 16);
    }
    return 0;
}

#pragma thumb reset
