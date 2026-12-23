// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

typedef struct W60Ctx_020774a8 W60Ctx_020774a8;

struct W60Ctx_020774a8 {
    s32 mode;
    u8 pad4[0x10];
    u8 *buf;
    u8 pad18[0x14];
    u32 f2c;
};

#pragma thumb on

s32 AOSS_SendSecurityRequest(s32 unused, const u8 *src, void *dst) {
    u8 key[8];
    SOCSockAddrIn pkt;
    AossSendParams s;
    u8 *buf;

    s.checksum = 0;
    s.length = 0;
    s.flags = 0;
    buf = (*(W60Ctx_020774a8 *)&sAossState).buf;
    ((void (*)(void *, s32, u32))AOSS_MemSet)(&pkt, 0, 8);
    ((void (*)(void *, s32, u32))AOSS_MemSet)(buf, 0, 0x5dc);
    pkt.len = 2;
    pkt.family = 0;
    pkt.port = AOSS_HToNs(4);
    pkt.addr = (*(W60Ctx_020774a8 *)&sAossState).f2c;
    pkt.addr = AOSS_HToNl(pkt.addr);
    s.length = 8;
    AOSS_WriteBody((*(W60Ctx_020774a8 *)&sAossState).mode, (AossCipherBody *)(buf + 0x18), &pkt, &s.length, &s.flags, &s.checksum);
    AOSS_MemCpy((s32)key, (s32)(src + 8), 8);
    if (AOSS_ScrambleId(key, 8, data_0210d4dc, 6) != 0) {
        AOSS_SetError(2);
        return -1;
    }
    AOSS_WriteHeader((AossPacketHeader *)buf, 0x2000, s.length, s.flags, s.checksum, 0x11, key);
    s.length += 0x18;
    AOSS_SendPacket(buf, s.length, 0, dst);
    return 0;
}

#pragma thumb reset
