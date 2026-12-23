// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

typedef struct UnkStruct_0210d514_RakuRaku_GetStatus UnkStruct_0210d514_RakuRaku_GetStatus;

struct UnkStruct_0210d514_RakuRaku_GetStatus { u8 pad0[0xc]; s32 xc; };

#pragma thumb on

BOOL RakuRaku_GetStatus(s32 *out) {
    out[0] = sRakuRaku.x38;
    if ((*(UnkStruct_0210d514_RakuRaku_GetStatus *)&sRakuRakuConfig).xc == -1) {
        out[1] = -1;
    } else {
        out[1] = (*(UnkStruct_0210d514_RakuRaku_GetStatus *)&sRakuRakuConfig).xc - RakuRaku_GetTimeMs();
    }
    out[2] = sRakuRaku.x78;
    return TRUE;
}

#pragma thumb reset
