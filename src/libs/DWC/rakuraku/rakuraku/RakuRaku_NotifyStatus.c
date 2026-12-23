// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x7c]; void (*cb)(s32 *info); } UnkStruct_0211ecf0;
extern UnkStruct_0211ecf0 sRakuRaku;
BOOL RakuRaku_GetStatus(s32 *out);

void RakuRaku_NotifyStatus(void) {
    s32 info[3];
    RakuRaku_GetStatus(info);
    sRakuRaku.cb(info);
}

#pragma thumb reset
