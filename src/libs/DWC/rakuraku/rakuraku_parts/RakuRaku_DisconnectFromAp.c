// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/SOC/soc.h"

typedef struct W25WmCtx2_RakuRaku_DisconnectFromAp W25WmCtx2_RakuRaku_DisconnectFromAp;

struct W25WmCtx2_RakuRaku_DisconnectFromAp {
    u32 f0;
    void *(*f4)(u32 size);
    W25WmBuf *f8;
    void (*fc)(void *p);
    u8 pad10[0x10];
    u32 f20;
    u32 f24;
    void *f28;
    u32 f2c;
    u8 pad30[0xc];
    u32 f3c;
    u32 f40;
    u8 pad44[8];
    void *f4c;
    u8 pad50[4];
    void *f54;
    u32 f58;
    u32 f5c;
    u8 pad60[8];
    u32 f68;
    u32 f6c;
    u32 f70;
};

#ifndef W25_WMCTX2_H
#define W25_WMCTX2_H

#endif

#pragma thumb on

void RakuRaku_DisconnectFromAp(void) {
    s32 more = 1;
    s32 ev;
    if ((*(W25WmCtx2_RakuRaku_DisconnectFromAp *)&sRakuRaku).f20 != 0) {
        if (RakuRaku_WcmDisconnect()) {
            do {
                OS_Sleep(10);
                for (ev = RakuRaku_PopMessage(); ev != 0; ev = RakuRaku_PopMessage()) {
                    switch (ev) {
                    case 4:
                    case 5:
                        break;
                    case 14:
                        more = 0;
                        break;
                    default:
                        more = 0;
                        break;
                    }
                }
            } while (more != 0);
        }
        (*(W25WmCtx2_RakuRaku_DisconnectFromAp *)&sRakuRaku).f20 = 0;
    }
    if ((*(W25WmCtx2_RakuRaku_DisconnectFromAp *)&sRakuRaku).f24 != 0) {
        (*(W25WmCtx2_RakuRaku_DisconnectFromAp *)&sRakuRaku).f24 = 0;
        SOC_Cleanup();
    }
}

#pragma thumb reset
