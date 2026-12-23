// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

extern u32 mgr_gfd_LinkedListTexVramMan;
extern u32 data_0212414c;
extern u32 data_02124150;
BOOL NNSi_GfdFreeLnkVram(void *mgr, void *p1, u32 addr, u32 size);

s32 NNS_GfdFreeLnkTexVram(u32 key) {
    u32 addr = (key << 16) >> 13;
    u32 size = ((key & 0x7fff0000) >> 16) << 4;
    u32 is4x4 = (key & 0x80000000) >> 31;
    if (size != 0) {
        if (NNSi_GfdFreeLnkVram(is4x4 ? &data_0212414c : &mgr_gfd_LinkedListTexVramMan, &data_02124150, addr, size)) {
            return 0;
        }
        return 1;
    }
    return 2;
}

#pragma thumb reset
