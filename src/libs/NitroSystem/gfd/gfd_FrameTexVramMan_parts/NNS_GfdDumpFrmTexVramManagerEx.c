#include <nitro/types.h>
#include "libs/NitroSystem/gfd/gfd_FrameTexVramMan.h"

#pragma thumb on
void NNS_GfdDumpFrmTexVramManagerEx(UnkCb_020c0920 cb, void *arg) {
    s32 i;
    for (i = 0; i < 5; i++) {
        NNSiGfdVramRegion *r = &vramRegions_[i];
        cb(i, r->head + r->baseOffset, r->tail + r->baseOffset, r->isHalfSlot != 0 ? 0x10000 : 0x20000, r->isActive, arg);
    }
}
#pragma thumb reset
