// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

typedef struct UnkStruct_0211ecf0_RakuRaku_NotifyStatus UnkStruct_0211ecf0_RakuRaku_NotifyStatus;

struct UnkStruct_0211ecf0_RakuRaku_NotifyStatus { u8 pad0[0x7c]; void (*cb)(s32 *info); };

#pragma thumb on

void RakuRaku_NotifyStatus(void) {
    s32 info[3];
    RakuRaku_GetStatus(info);
    (*(UnkStruct_0211ecf0_RakuRaku_NotifyStatus *)&sRakuRaku).cb(info);
}

#pragma thumb reset
