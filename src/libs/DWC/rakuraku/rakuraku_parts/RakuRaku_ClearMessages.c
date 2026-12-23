// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/NitroSDK/os/os_system.h"

typedef struct W25WmCtx2_RakuRaku_ClearMessages W25WmCtx2_RakuRaku_ClearMessages;

struct W25WmCtx2_RakuRaku_ClearMessages {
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

void RakuRaku_ClearMessages(void) {
    u32 e = OS_DisableInterrupts();
    s32 i;
    u32 *p;
    (*(W25WmCtx2_RakuRaku_ClearMessages *)&sRakuRaku).f68 = 0;
    (*(W25WmCtx2_RakuRaku_ClearMessages *)&sRakuRaku).f6c = 0;
    for (i = 0, p = (u32 *)sRakuRakuMessages; i < 4; i++) {
        *p++ = 0;
    }
    OS_RestoreInterrupts(e);
}

#pragma thumb reset
