// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/NitroSystem/gfd/gfd_LinkedListTexVramMan.h"
#include "libs/NitroSystem/gfd/gfdi_LinkedListVramMan.h"

#pragma thumb on

s32 NNS_GfdFreeLnkTexVram(u32 key) {
    u32 addr = (key << 16) >> 13;
    u32 size = ((key & 0x7fff0000) >> 16) << 4;
    u32 is4x4 = (key & 0x80000000) >> 31;
    if (size != 0) {
        if (NNSi_GfdFreeLnkVram((W42VBlk **)(is4x4 ? &data_0212414c : &mgr_gfd_LinkedListTexVramMan), (W42VBlk **)&data_02124150, addr, size)) {
            return 0;
        }
        return 1;
    }
    return 2;
}

#pragma thumb reset
