// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/wmctx.h>

#pragma thumb on

extern W25WmCtx2 sRakuRaku;
extern u32 sRakuRakuMessages[4];

void RakuRaku_ClearMessages(void) {
    u32 e = OS_DisableInterrupts();
    s32 i;
    u32 *p;
    sRakuRaku.f68 = 0;
    sRakuRaku.f6c = 0;
    for (i = 0, p = sRakuRakuMessages; i < 4; i++) {
        *p++ = 0;
    }
    OS_RestoreInterrupts(e);
}

#pragma thumb reset
