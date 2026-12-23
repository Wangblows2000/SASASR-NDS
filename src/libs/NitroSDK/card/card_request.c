#include <nitro/types.h>
#include "libs/NitroSDK/card/card_request.h"
#include "libs/NitroSDK/card/card_backup.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/pxi/pxi_fifo.h"
#include "libs/NitroWiFi/CPS/network.h"

typedef struct UnkSndShared_020c9958 UnkSndShared_020c9958;

struct UnkSndShared_020c9958 {
    u32 f0;
    u32 tick;
};

#pragma thumb on

void CARDi_OnFifoRecv(s32 p0, s32 p1, s32 p2) {
    if ((s32)p0 == 0xb) {
        if ((s32)p2 != 0) {
            s32 t0 = (*(u32 *)((u8 *)cardi_common + 0x4) & ~0x20);
            *(u32 *)((u8 *)cardi_common + 0x4) = t0;
            ((s32 (*)())OS_WakeupThreadDirect)(*(u32 *)((u8 *)data_02128e40 + 0x1c), cardi_common, t0);
        }
    }
}

static inline void SendFifo_020c9958(u32 data)
{
    while (PXI_SendWordByFifo(0xb, data, TRUE) < 0) {
    }
}

BOOL CARDi_Request(CARDiCommon *ctx, u32 data, s32 retry)
{
    s32 state;

    if (!(ctx->flag & 2)) {
        ctx->flag |= 2;
        while (!PXI_IsCallbackReady(0xb, TRUE)) {
            OS_SpinWaitSysCycles(0x32);
        }
        CARDi_Request(ctx, 0, 1);
    }
    DC_FlushRange(ctx->cmd, 0x60);
    DC_WaitWriteBufferEmpty();
    ctx->cur_th = (OSThread *)(*(UnkSndShared_020c9958 *)&OSi_ThreadInfo).tick;
    do {
        u32 old;
        ctx->flag |= 0x20;
        SendFifo_020c9958(data);
        if (data == 0) {
            SendFifo_020c9958((u32)ctx->cmd);
        }
        old = OS_DisableInterrupts();
        while (ctx->flag & 0x20) {
            OS_SleepThread((s32)NULL);
        }
        OS_RestoreInterrupts(old);
        DC_InvalidateRange(ctx->cmd, 0x60);
        state = ctx->cmd->result;
        if (state != 4) {
            break;
        }
    } while (--retry > 0);
    return state == 0;
}
#pragma thumb reset

