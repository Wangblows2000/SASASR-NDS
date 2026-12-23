#include <nitro/types.h>
#include "libs/NitroSystem/gfd/gfd_FrameTexVramMan.h"

#pragma thumb on

void DefaultDumpCallBack_gfd_FrameTexVramMan(s32 i, u32 start, u32 end, u32 attr, u32 used, UnkStruct_020c08e8 *acc) {
    if (used != 0) {
        acc->total += end - start;
        acc->attr += attr;
    }
}

#pragma thumb reset
