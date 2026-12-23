// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

typedef struct UnkStruct_0211dd74_AOSS_SendFinishRequest UnkStruct_0211dd74_AOSS_SendFinishRequest;

struct UnkStruct_0211dd74_AOSS_SendFinishRequest {
    u8 pad0[0x14];
    u8 *f14;
};

#pragma thumb on

s32 AOSS_SendFinishRequest(void *a, UnkStruct_02077584 *b, void *c) {
    u8 *buf = (*(UnkStruct_0211dd74_AOSS_SendFinishRequest *)&sAossState).f14;
    u8 key[8];
    ((void (*)(void *, s32, u32))AOSS_MemSet)(buf, 0, 0x5dc);
    AOSS_MemCpy((s32)key, (s32)b->f10, 8);
    AOSS_ScrambleId(key, 8, data_0210d4dc, AOSS_StrLen(data_0210d4dc));
    AOSS_WriteHeader((AossPacketHeader *)buf, 0x3000, 0, 0, 0, 0x11, key);
    AOSS_SendPacket(buf, 0x18, 0, c);
    return 0;
}

#pragma thumb reset
