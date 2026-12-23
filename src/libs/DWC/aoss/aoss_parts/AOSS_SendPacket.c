// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

typedef struct UnkStruct_0211dd74_AOSS_SendPacket UnkStruct_0211dd74_AOSS_SendPacket;

struct UnkStruct_0211dd74_AOSS_SendPacket {
    u8 pad0[0x34];
    u32 f34;
};

#pragma thumb on

s32 AOSS_SendPacket(void *buf, u32 len, s32 flag, void *dst) {
    SOCSockAddrIn hdr;
    ((void (*)(void *, s32, u32))AOSS_MemSet)(&hdr, 0, sizeof(hdr));
    hdr.family = 2;
    hdr.port = AOSS_HToNs(0x5790);
    hdr.addr = AOSS_HToNl((*(UnkStruct_0211dd74_AOSS_SendPacket *)&sAossState).f34);
    if (flag == 0xff || data_0211dd94.f1c == 0) {
        hdr.addr = -1;
    }
    return AOSS_SendTo(dst, buf, len, 0, &hdr, 8);
}

#pragma thumb reset
