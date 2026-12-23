// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"

typedef struct UnkStruct_0210d514_RakuRaku_ThreadMain UnkStruct_0210d514_RakuRaku_ThreadMain;

struct UnkStruct_0210d514_RakuRaku_ThreadMain { u8 pad0[0xc]; s32 xc; };

#pragma thumb on

void RakuRaku_ThreadMain(void) {
    s32 r = RakuRaku_RunProtocol();
    sRakuRaku.x78 = r;
    RakuRaku_DisconnectFromAp();
    if (r == 1) {
        sRakuRaku.x38 = 6;
    } else {
        sRakuRaku.x38 = 7;
    }
    (*(UnkStruct_0210d514_RakuRaku_ThreadMain *)&sRakuRakuConfig).xc = -1;
    RakuRaku_NotifyStatus();
}

#pragma thumb reset
