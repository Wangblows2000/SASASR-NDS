#include <nitro/types.h>
#include "libs/NitroSDK/wm/wm_system.h"
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_message.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_vram_address.h"
#include "libs/NitroSDK/pxi/pxi_fifo.h"
#include "libs/NitroSDK/pxi/pxi_init.h"
#include "libs/NitroSDK/spi/pm.h"
#include "libs/NitroSDK/wm/wm_ds.h"
#include "libs/NitroSDK/wm/wm_mp.h"

typedef struct UnkState_020ddf6c UnkState_020ddf6c;
typedef struct UnkSub_020de274 UnkSub_020de274;
typedef struct UnkSys_020de274 UnkSys_020de274;
typedef struct UnkWork_020ddf6c UnkWork_020ddf6c;

struct UnkSub_020de274 {
    u32 f0;
    u16 *state; /* 0x4 */
};

struct UnkSys_020de274 {
    u16 f0;
    u16 pad;
    UnkSub_020de274 *sub;   /* 0x4 */
};

struct UnkWork_020ddf6c {
    u8 *buf0;
    u8 *buf1;
    u32 f8;
    u8 *buf2;
    u8 *buf3;
    u16 dma;
    u8 pad16[0xcc - 0x16];
    u32 tabA[16];
    u32 tabB[16];
    u32 f14c;
    u16 f150;
};

struct UnkState_020ddf6c {
    vu16 initialized;
    u16 pad2;
    UnkWork_020ddf6c *work;
};

typedef void (*UnkCb_020de2c4)(void *);

#pragma thumb on

s32 WM_Init(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)())WmInitCore)(p0, p1, 0xf00);
    if (t0 == 0) {
        *(u16 *)((u8 *)*(u32 *)((u8 *)sSystem_wm_system + 0x4) + 0x16) = 0;
    }
    return t0;
}

#pragma opt_rotateloops off
#pragma opt_common_subs off
s32 WmInitCore(void *buf, u16 dma, u32 size)
{
    u32 e;
    int i;

    e = OS_DisableInterrupts();
    if ((*(UnkState_020ddf6c *)sSystem_wm_system).initialized != 0) {
        OS_RestoreInterrupts(e);
        return 3;
    }
    if (buf == NULL) {
        OS_RestoreInterrupts(e);
        return 6;
    }
    if (OS_IsOnVram((s32)buf)) {
        OS_RestoreInterrupts(e);
        return 6;
    }
    if (dma > 3) {
        OS_RestoreInterrupts(e);
        return 6;
    }
    if ((u32)buf & 0x1f) {
        OS_RestoreInterrupts(e);
        return 6;
    }
    PXI_Init();
    if (!PXI_IsCallbackReady(10, 1)) {
        OS_RestoreInterrupts(e);
        return 4;
    }
    DC_InvalidateRange(buf, size);
    MIi_DmaFill32(dma, (u32)buf, 0, size, 1);
    (*(UnkState_020ddf6c *)sSystem_wm_system).work = (UnkWork_020ddf6c *)buf;
    ((UnkWork_020ddf6c *)buf)->buf0 = (u8 *)buf + 0x200;
    (*(UnkState_020ddf6c *)sSystem_wm_system).work->buf1 = (*(UnkState_020ddf6c *)sSystem_wm_system).work->buf0 + 0x300;
    (*(UnkState_020ddf6c *)sSystem_wm_system).work->buf2 = (*(UnkState_020ddf6c *)sSystem_wm_system).work->buf1 + 0x800;
    (*(UnkState_020ddf6c *)sSystem_wm_system).work->buf3 = (*(UnkState_020ddf6c *)sSystem_wm_system).work->buf2 + 0x100;
    WmClearFifoRecvFlag();
    (*(UnkState_020ddf6c *)sSystem_wm_system).work->dma = dma;
    (*(UnkState_020ddf6c *)sSystem_wm_system).work->f14c = 0;
    (*(UnkState_020ddf6c *)sSystem_wm_system).work->f150 = 0;
    for (i = 0; i < 16; i++) {
        (*(UnkState_020ddf6c *)sSystem_wm_system).work->tabA[i] = 0;
        (*(UnkState_020ddf6c *)sSystem_wm_system).work->tabB[i] = 0;
    }
    OS_InitMessageQueue(sCommandQueue_wm_system, (s32)sCommandMessages_wm_system, 10);
    for (i = 0; i < 10; i++) {
        sCommandBuffers_wm_system[i].f0 = 0x8000;
        DC_StoreRange(&sCommandBuffers_wm_system[i], 2);
        OS_SendMessage((OSMessageQueue *)sCommandQueue_wm_system, &sCommandBuffers_wm_system[i], 1);
    }
    ((void (*)(u32, void (*)(void)))PXI_SetFifoRecvCallback)(10, ((void (*)(void))WmReceiveFifo));
    (*(UnkState_020ddf6c *)sSystem_wm_system).initialized = 1;
    OS_RestoreInterrupts(e);
    return 0;
}
#pragma thumb reset
#pragma opt_rotateloops reset
#pragma opt_common_subs reset

#pragma thumb on

s32 WM_Finish(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = WMi_CheckInitialized();
    if (t1 != 0) {
        OS_RestoreInterrupts(t0);
        return 3;
    }
    s32 t2 = WMi_CheckStateEx(1, 0);
    s32 v3 = t2;
    if (t2 == 0) {
        WmClearFifoRecvFlag();
        PXI_SetFifoRecvCallback(0xa, 0);
        *(u32 *)((u8 *)sSystem_wm_system + 0x4) = 0;
        *(u16 *)sSystem_wm_system = 0;
        OS_RestoreInterrupts(t0);
        v3 = 0;
    }
    return v3;
}

void WMi_SetCallbackTable(s32 p0, s32 p1) {
    *(u32 *)((u8 *)(*(u32 *)((u8 *)sSystem_wm_system + 0x4) + ((s32)p0 << 2)) + 0x18) = p1;
}

u16 *WmGetCommandBuffer4Arm7(void) {
    u16 *msg;
    if (!OS_ReceiveMessage((OSMessageQueue *)sCommandQueue_wm_system, (void **)&msg, 0)) {
        return NULL;
    }
    DC_InvalidateRange(msg, 2);
    if (!(*msg & 0x8000)) {
        OS_JamMessage((OSMessageQueue *)sCommandQueue_wm_system, msg, 1);
        return NULL;
    }
    return msg;
}

s32 WMi_SendCommand(u16 cmd, u16 n, ...) {
    WMSystem *m = (WMSystem *)WmGetCommandBuffer4Arm7();
    char *ap;
    int i;
    s32 r;
    s32 ret;
    if (m == NULL) {
        return 8;
    }
    m->isInitialized = cmd;
    ap = (char *)(((u32)&n & ~3) + 4);
    for (i = 0; i < n; i++) {
        ((u32 *)&m->work)[i] = *(u32 *)((ap += 4) - 4);
    }
    DC_StoreRange(m, 0x100);
    r = PXI_SendWordByFifo(10, (u32)m, 0);
    OS_SendMessage((OSMessageQueue *)sCommandQueue_wm_system, m, 1);
    ret = 8;
    if (r >= 0) {
        ret = 2;
    }
    return ret;
}

s32 WMi_SendCommandDirect(s32 p0, s32 p1) {
    s32 t0 = (s32)WmGetCommandBuffer4Arm7();
    if (t0 == 0) {
        return 8;
    }
    MI_CpuCopy8((const void *)p0, (void *)t0, p1);
    DC_StoreRange((void *)t0, p1);
    s32 t1 = PXI_SendWordByFifo(0xa, t0, 0);
    OS_SendMessage((OSMessageQueue *)sCommandQueue_wm_system, (void *)t0, 1);
    s32 v2 = 8;
    if (t1 >= 0) {
        v2 = 2;
    }
    return v2;
}

s32 WMi_GetSystemWork(void) {
    return *(u32 *)((u8 *)sSystem_wm_system + 0x4);
}

s32 WMi_CheckInitialized(void) {
    if (*(u16 *)sSystem_wm_system != 0) {
        return 0;
    }
    return 3;
}

s32 WMi_CheckIdle(void) {
    s32 t0 = WMi_CheckInitialized();
    s32 v1 = t0;
    if (t0 == 0) {
        DC_InvalidateRange((void *)*(u32 *)((u8 *)*(u32 *)((u8 *)sSystem_wm_system + 0x4) + 0x4), 2);
        if ((u32)*(u16 *)*(u32 *)((u8 *)*(u32 *)((u8 *)sSystem_wm_system + 0x4) + 0x4) <= (u32)1) {
            return 3;
        }
        v1 = 0;
    }
    return v1;
}

s32 WMi_CheckStateEx(u32 n, ...) {
    s32 ret = WMi_CheckInitialized();
    if (ret == 0) {
        u16 state;
        char *ap;
        DC_InvalidateRange((*(UnkSys_020de274 *)sSystem_wm_system).sub->state, 2);
        state = *(*(UnkSys_020de274 *)sSystem_wm_system).sub->state;
        ret = 3;
        ap = (char *)(((u32)&n & ~3) + 4);
        while (n != 0) {
            if (*(u32 *)((ap += 4) - 4) == state) {
                ret = 0;
            }
            n--;
        }
    }
    return ret;
}

#pragma thumb reset

#define H(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define W(p, o) (*(u32 *)((u8 *)(p) + (o)))

#pragma thumb on

void WmReceiveFifo(u32 tag, u32 data, BOOL err) {
    UnkInd_020de2c4 *cb = (UnkInd_020de2c4 *)data;
    WMArm9Buf *w = (*(WMSystem *)sSystem_wm_system).work;
    UnkCb_020de2c4 f;
    u16 api;

    if (err) {
        return;
    }
    DC_InvalidateRange(w->fifo7to9, 0x100);
    if (w->isScanOnly == 0) {
        DC_InvalidateRange(w->status, 0x800);
    }
    if (cb != w->fifo7to9) {
        DC_InvalidateRange(cb, 0x100);
    }
    api = cb->apiid;
    if (api >= 0x2c) {
        if (api == 0x80) {
            if (cb->err == 0x13) {
                OS_Terminate();
            }
            f = w->indCallback;
            if (f != NULL) {
                f(cb);
            }
        } else if (api == 0x82) {
            if (w->portCallback[cb->port] != NULL) {
                cb->arg = ((u32 *)&w->portCallbackArg)[cb->port];
                cb->f22 = w->connectedAidBitmap;
                DC_InvalidateRange((void *)cb->f08, w->status->mpRecvBufSize);
                w->portCallback[cb->port](cb);
            }
        } else if (api == 0x81) {
            cb->apiid = 0xf;
            f = (UnkCb_020de2c4)((UnkInd_020de2c4 *)data)->arg;
            if (f != NULL) {
                f(cb);
            }
        }
    } else {
        u16 state;
        u16 s14, s10;
        u8 *pa;
        u8 *pb;
        u16 s4, s0;
        u16 aid;
        if (api == 0xe && (cb->state == 11 || cb->state == 12) && cb->err == 0) {
            DC_InvalidateRange((void *)cb->f08, w->status->mpRecvBufSize);
        }
        if (((cb->apiid == 4 || cb->apiid == 2) && cb->err == 0) ||
            ((cb->apiid == 3 || cb->apiid == 0) && cb->err != 0)) {
            WMi_DeleteSleepCallback();
        }
        if (cb->apiid == 2 && cb->err == 0) {
            f = w->callbackTable[cb->apiid];
            WM_Finish();
            if (f != NULL) {
                f(cb);
            }
            return;
        }
        f = w->callbackTable[cb->apiid];
        if (f != NULL) {
            f(cb);
            if ((*(WMSystem *)sSystem_wm_system).isInitialized == 0) {
                return;
            }
        }
        if (cb->apiid != 8 && cb->apiid != 12) {
            goto end;
        }
        if (cb->apiid == 8) {
            state = H(cb, 8);
            aid = 0;
            s14 = H(cb, 0x10);
            pa = (u8 *)cb + 0xa;
            pb = (u8 *)cb + 0x14;
            s10 = H(cb, 0x12);
            s4 = H(cb, 0x2c);
            s0 = H(cb, 0x2e);
        } else if (cb->apiid == 12) {
            state = H(cb, 8);
            s14 = 0;
            pa = (u8 *)cb + 0x10;
            pb = NULL;
            aid = H(cb, 0xa);
            s10 = H(cb, 0xc);
            s4 = H(cb, 0x16);
            s0 = H(cb, 0x18);
        }
        if (state == 7 || state == 9 || state == 0x1a) {
            u16 i;
            if (state == 7) {
                w->connectedAidBitmap |= 1 << s14;
            } else {
                w->connectedAidBitmap &= ~(1 << s14);
            }
            w->myAid = aid;
            MI_CpuFill8(&sPortCallbackArg_wm_system, 0, 0x44);
            sPortCallbackArg_wm_system.apiid = 0x82;
            sPortCallbackArg_wm_system.err = 0;
            sPortCallbackArg_wm_system.state = state;
            sPortCallbackArg_wm_system.f08 = 0;
            sPortCallbackArg_wm_system.f0c = 0;
            sPortCallbackArg_wm_system.f10 = 0;
            sPortCallbackArg_wm_system.f12 = s14;
            sPortCallbackArg_wm_system.f20 = aid;
            sPortCallbackArg_wm_system.f22 = w->connectedAidBitmap;
            sPortCallbackArg_wm_system.f1a = 0xffff;
            sPortCallbackArg_wm_system.f3c = s10;
            MI_CpuCopy8(pa, data_0212b7bc, 6);
            if (pb != NULL) {
                MIi_CpuCopy16(pb, data_0212b7cc, 0x18);
            } else {
                MIi_CpuClear16(0, data_0212b7cc, 0x18);
            }
            data_0212b7e8[0] = aid == 0 ? s4 : s0;
            if (aid != 0) {
                s0 = s4;
            }
            data_0212b7e8[1] = s0;
            for (i = 0; i < 16; i++) {
                sPortCallbackArg_wm_system.port = i;
                if (w->portCallback[i] != NULL) {
                    sPortCallbackArg_wm_system.arg = ((u32 *)&w->portCallbackArg)[i];
                    w->portCallback[i](&sPortCallbackArg_wm_system);
                }
            }
        }
    }
end:
    DC_InvalidateRange(w->fifo7to9, 0x100);
    WmClearFifoRecvFlag();
    if (cb != w->fifo7to9) {
        cb->apiid |= 0x8000;
        DC_StoreRange(cb, 0x100);
    }
}

void WmClearFifoRecvFlag(void) {
    s32 t0 = *(u16 *)0x2ffff96;
    if ((1 & *(u16 *)0x2ffff96) != 0) {
        *(u16 *)0x2ffff96 = (0xfffe & t0);
    }
}

s32 WMi_GetStatusAddress(void) {
    s32 t0 = WMi_CheckInitialized();
    if (t0 != 0) {
        return 0;
    }
    return *(u32 *)((u8 *)*(u32 *)((u8 *)sSystem_wm_system + 0x4) + 0x4);
}

s32 WM_GetAID(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)sSystem_wm_system + 0x4);
    s32 v2 = (s32)sSystem_wm_system;
    s32 v3;
    if (t1 != 0) {
        v2 = 0x150;
        v3 = *(u16 *)((u8 *)t1 + 0x150);
    } else {
        v3 = 0;
    }
    ((s32 (*)())OS_RestoreInterrupts)(t0, v2, t1);
    return v3;
}

s32 WM_GetConnectedAIDs(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)sSystem_wm_system + 0x4);
    s32 v2 = (s32)sSystem_wm_system;
    s32 v3;
    if (t1 != 0) {
        v2 = 0x14c;
        v3 = *(u32 *)((u8 *)t1 + 0x14c);
    } else {
        v3 = 0;
    }
    ((s32 (*)())OS_RestoreInterrupts)(t0, v2, t1);
    return ((u32)(v3 << 0x10) >> 0x10);
}

void WMi_InsertSleepCallback(void) {
    *(u32 *)((u8 *)sSystem_wm_system + 0x8) = (u32)WMi_SleepCallback;
    *(u32 *)((u8 *)sSystem_wm_system + 0xc) = 0;
    PM_InsertPreSleepCallback((s32)sSleepCallbackInfo_wm_system, 0x3e8);
}

void WMi_DeleteSleepCallback(void) {
    PM_DeletePreSleepCallback((s32)sSleepCallbackInfo_wm_system);
}

void WMi_SleepCallback(void) {
    OS_Terminate();
}

#pragma thumb reset

