#include <nitro/types.h>
#include "libs/NitroSystem/snd/sndarc.h"

#pragma thumb on

s32 NNS_SndArcGetFileOffset(s32 p0) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)&sCurrent) + 0x90);
    if ((u32)(s32)p0 >= (u32)*(u32 *)((u8 *)*(u32 *)(*(u32 *)((u8 *)&sCurrent) + 0x90) + 0x8)) {
        return 0;
    }
    return *(u32 *)((u8 *)(t0 + ((s32)p0 << 4)) + 0xc);
}

s32 NNS_SndArcGetFileSize(s32 p0) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)&sCurrent) + 0x90);
    if ((u32)(s32)p0 >= (u32)*(u32 *)((u8 *)*(u32 *)(*(u32 *)((u8 *)&sCurrent) + 0x90) + 0x8)) {
        return 0;
    }
    return *(u32 *)((u8 *)(t0 + ((s32)p0 << 4)) + 0x10);
}

#pragma thumb reset

