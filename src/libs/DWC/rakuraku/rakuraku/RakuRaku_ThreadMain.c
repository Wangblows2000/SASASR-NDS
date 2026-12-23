// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x38]; s32 x38; u8 pad1[0x78 - 0x3c]; s32 x78; } UnkStruct_0211ecf0;
typedef struct { u8 pad0[0xc]; s32 xc; } UnkStruct_0210d514;
extern UnkStruct_0211ecf0 sRakuRaku;
extern UnkStruct_0210d514 sRakuRakuConfig;
s32 RakuRaku_RunProtocol(void);
void RakuRaku_DisconnectFromAp(void);
void RakuRaku_NotifyStatus(void);

void RakuRaku_ThreadMain(void) {
    s32 r = RakuRaku_RunProtocol();
    sRakuRaku.x78 = r;
    RakuRaku_DisconnectFromAp();
    if (r == 1) {
        sRakuRaku.x38 = 6;
    } else {
        sRakuRaku.x38 = 7;
    }
    sRakuRakuConfig.xc = -1;
    RakuRaku_NotifyStatus();
}

#pragma thumb reset
