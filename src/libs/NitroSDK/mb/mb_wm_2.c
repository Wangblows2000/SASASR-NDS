#include <nitro/types.h>
#include "libs/NitroSDK/mb/mb_wm.h"
#include "libs/NitroSDK/mb/mb_gameinfo.h"
#include "libs/NitroSDK/mb/mb_parent.h"
#include "libs/NitroSDK/mb/mb_rw.h"
#include "libs/NitroSDK/mb/mb_task.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/pxi/pxi_fifo.h"
#include "libs/NitroSDK/wm/wm_mp.h"
#include "libs/NitroSDK/wm/wm_standard.h"
#include "libs/NitroSDK/wm/wm_sync.h"

typedef struct UnkCtx_020d404c UnkCtx_020d404c;
typedef struct UnkStruct_020d44fc UnkStruct_020d44fc;
typedef struct UnkW_020d404c UnkW_020d404c;

struct UnkW_020d404c {
    u8 pad0[0x1318];
    u32 f1318;        /* 0x1318 */
    u8 pad131c[0x1340 - 0x131c];
    u8 f1340[0x14e4 - 0x1340];
    u32 f14e4;        /* 0x14e4 */
    u32 st[15];       /* 0x14e8 */
    u8 f1524;         /* 0x1524 */
    u8 f1525;
    s8 grp[15];       /* 0x1526 */
    u8 pad1535[0x1538 - 0x1535];
    u8 f1538[0x1754 - 0x1538];
    u8 f1754[0x1788 - 0x1754];
    u8 f1788[0x74c8 - 0x1788];
    u32 f74c8;        /* 0x74c8 */
};

struct UnkCtx_020d404c {
    u32 f0;
    u32 f4;
    u32 f8;
    MBCommonWork *p;   /* 0x0c */
    UnkW_020d404c *w;   /* 0x10 */
};

struct UnkStruct_020d44fc {
    u16 id;
    u16 result;
};

#pragma thumb on

BOOL MBi_IsCommSizeValid(u32 a, u32 b, u32 c) {
    if (a > 0x1fe || a < 0xe4) {
        return FALSE;
    }
    if (b > 0x10 || b < 8) {
        return FALSE;
    }
    if ((s32)((a + 0x26) * 4 + 0x14a + ((b + 0x20) * 4 + 0x70) * c) < 0x15e0) {
        return TRUE;
    }
    return FALSE;
}

BOOL MB_SetParentCommParam(u16 a, u16 b) {
    s32 e = OS_DisableInterrupts();
    if ((*(MbCtx_w48 *)&sWork_mb_wm).work[0x50d] != 0) {
        OS_RestoreInterrupts(e);
        return FALSE;
    }
    if (!MBi_IsCommSizeValid(a, 8, b)) {
        OS_RestoreInterrupts(e);
        return FALSE;
    }
    *(u16 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x10) = b;
    *(u16 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x500) = a;
    *(u16 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x502) = 8;
    OS_RestoreInterrupts(e);
    return TRUE;
}

s32 MBi_StartCommon(void) {
    s32 r;
    *(u16 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x528) = 0;
    *(u16 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x52a) = 0;
    *(u16 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x526) = 0;
    *(u16 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x548) = 0;
    MBi_SetMaxScanTime(0x1e);
    if (*(u32 *)((*(MbCtx_w48 *)&sWork_mb_wm).p10 + 0x1320) == 0) {
        do {
            r = ((s32 (*)(void *, u32, u16))WM_Initialize)((*(MbCtx_w48 *)&sWork_mb_wm).p4, *(u32 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x508), (*(MbCtx_w48 *)&sWork_mb_wm).h0);
        } while (r == 4);
        if (r != 2) {
            return 8;
        }
        WM_SetIndCallback(*(u32 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x508));
        (*(MbCtx_w48 *)&sWork_mb_wm).work[0x50d] = 1;
        return 0;
    }
    WM_SetIndCallback(*(u32 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x508));
    (*(MbCtx_w48 *)&sWork_mb_wm).work[0x50d] = 1;
    MBi_StartParentSetup();
    return 0;
}

int MB_StartParentCore(u16 a0) {
    u32 x;
    u32 en;
    int i;
    int r;

    en = OS_DisableInterrupts();
    (*(UnkCtx_020d404c *)&sWork_mb_wm).p->parentParam.channel = a0;
    (*(UnkCtx_020d404c *)&sWork_mb_wm).f4 = ((u32)(*(UnkCtx_020d404c *)&sWork_mb_wm).w + 0x7d1f) & ~0x1f;
    x = (*(UnkCtx_020d404c *)&sWork_mb_wm).w->f14e4;
    MIi_CpuClear16(0, (*(UnkCtx_020d404c *)&sWork_mb_wm).w->f1340, 0x69c0);
    MB_CommSetParentStateCallback(x);
    (*(UnkCtx_020d404c *)&sWork_mb_wm).w->f1318 = (*(UnkCtx_020d404c *)&sWork_mb_wm).p->parentSendSize - 6;
    MBi_SetChildMPMaxSize((*(UnkCtx_020d404c *)&sWork_mb_wm).p->childSendSize);
    MBi_SetParentPieceBuffer((s32)(*(UnkCtx_020d404c *)&sWork_mb_wm).w->f1538);
    for (i = 0; i < 15; i++) {
        (*(UnkCtx_020d404c *)&sWork_mb_wm).w->st[i] = 0;
        (*(UnkCtx_020d404c *)&sWork_mb_wm).w->grp[i] = -1;
    }
    (*(UnkCtx_020d404c *)&sWork_mb_wm).w->f1524 = 0;
    MIi_CpuClear16(0, (*(UnkCtx_020d404c *)&sWork_mb_wm).w->f1788, 0x5d40);
    MI_CpuFill8((*(UnkCtx_020d404c *)&sWork_mb_wm).w->f1754, 0, 0x1e);
    (*(UnkCtx_020d404c *)&sWork_mb_wm).p->mode = 1;
    (*(UnkCtx_020d404c *)&sWork_mb_wm).p->callback = (void *)MBi_CommParentCallback;
    (*(UnkCtx_020d404c *)&sWork_mb_wm).p->wmCallback = (void *)MBi_ParentCallback;
    (*(UnkCtx_020d404c *)&sWork_mb_wm).p->parentParam.parentMaxSize = (*(UnkCtx_020d404c *)&sWork_mb_wm).p->parentSendSize;
    (*(UnkCtx_020d404c *)&sWork_mb_wm).p->sendBufSize = ((*(UnkCtx_020d404c *)&sWork_mb_wm).p->parentParam.parentMaxSize + 0x23) & ~0x1f;
    (*(UnkCtx_020d404c *)&sWork_mb_wm).p->parentParam.childMaxSize = (*(UnkCtx_020d404c *)&sWork_mb_wm).p->childSendSize;
    (*(UnkCtx_020d404c *)&sWork_mb_wm).p->recvBufSize = ((((*(UnkCtx_020d404c *)&sWork_mb_wm).p->parentParam.childMaxSize + 0xe) * 0xf + 0x29) & ~0x1f) * 2;
    MB_InitSendGameInfoStatus();
    r = MBi_StartCommon();
    OS_RestoreInterrupts(en);
    (*(UnkCtx_020d404c *)&sWork_mb_wm).w->f74c8 = PXI_IsCallbackReady(0xf, 1);
    return r;
}

void MB_StartParentFromIdle(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWork_mb_wm) + 0x10);
    *(u32 *)((u8 *)t0 + 0x1320) = 1;
    ((s32 (*)())MB_StartParentCore)(p0, 0x1320, t0);
}

s32 MBi_CallReset(void) {
    s32 t0 = ((s32 (*)())WM_Reset)(*(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_mb_wm) + 0xc) + 0x508), *(u32 *)((u8 *)((u8 *)&sWork_mb_wm) + 0xc));
    ((s32 (*)())MBi_CheckWmErrcode)(1, t0);
    s32 v1 = t0;
    if (t0 == 2) {
        v1 = 0;
    }
    return v1;
}

void MBi_OnReset(void) {
    MBi_CallReset();
}

s32 MB_EndCore(void) {
    s32 ret = 1;
    s32 e = OS_DisableInterrupts();
    if ((*(MbCtx_w48 *)&sWork_mb_wm).work[0x50d] == 0) {
        MBi_CommEnd(0);
    } else if (*(u16 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x526) == 0) {
        *(u32 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x5e4) = 0;
        *(u16 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x526) = 1;
        if (MBi_IsTaskAvailable()) {
            MBi_EndTaskThread((s32)MBi_OnReset);
            ret = 0;
        } else {
            ret = MBi_CallReset();
        }
    }
    OS_RestoreInterrupts(e);
    return ret;
}

void MB_EndToIdle(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_mb_wm) + 0x10) + 0x1320);
    s32 t2 = *(u32 *)((u8 *)((u8 *)&sWork_mb_wm) + 0x10);
    if (t1 == 0) {
        ((s32 (*)())OS_Terminate)(t1, t2);
    }
    MB_EndCore();
    OS_RestoreInterrupts(t0);
}

void MB_DisconnectChild(u32 aid) {
    WM_Disconnect((void *)MBi_ParentCallback, aid);
    if (aid != 0 && aid < 16) {
        u32 i = aid - 1;
        (*(MBWmStatics *)&sWork_mb_wm).parent->childVersion[i] = 0;
        MI_CpuFill8(&(*(MBWmStatics *)&sWork_mb_wm).parent->childGgid[i], 0, 4);
        MI_CpuFill8(&(*(MBWmStatics *)&sWork_mb_wm).parent->childUser[i], 0, 0x16);
        MBi_ClearParentPieceBuffer(aid);
        (*(MBWmStatics *)&sWork_mb_wm).parent->childRequest[i] = 0;
        if ((*(MBWmStatics *)&sWork_mb_wm).parent->childFile[i] != -1) {
            u8 g = (u8)(*(MBWmStatics *)&sWork_mb_wm).parent->childFile[i];
            s32 bit = 1 << aid;
            *(u16 *)((u8 *)(*(MBWmStatics *)&sWork_mb_wm).parent + g * 0x5d4 + 0x1d4e) &= (u16)~bit;
            *(u16 *)((u8 *)(*(MBWmStatics *)&sWork_mb_wm).parent + g * 0x5d4 + 0x1d50) |= (u16)bit;
            (*(MBWmStatics *)&sWork_mb_wm).parent->childFile[(u32)(aid - 1)] = -1;
            *(u16 *)((u8 *)(*(MBWmStatics *)&sWork_mb_wm).parent + g * 0x5d4 + 0x1d4c) &= (u16)~bit;
        }
        if ((*(MBWmStatics *)&sWork_mb_wm).parent->childMask & (1 << aid)) {
            (*(MBWmStatics *)&sWork_mb_wm).parent->childCount--;
            (*(MBWmStatics *)&sWork_mb_wm).parent->childMask &= (u16)~(1 << aid);
        }
        (*(MBWmStatics *)&sWork_mb_wm).parent->childState[i] = 0;
    }
}

void MBi_SetMaxScanTime(s32 p0) {
    *(u16 *)((u8 *)sScanParam_mb_wm + 0x8) = p0;
}

s32 MBi_SetMPData(u32 a, u32 b, u32 c, u32 unused, u16 d) {
    s32 r = ((s32 (*)(u32, u32, u32, u32, u16, u32, u32))WM_SetMPDataToPortEx)(a, 0, b, c, d, 1, 3);
    ((void (*)(u32, s32))MBi_CheckWmErrcode)(0xf, r);
    return r;
}

s32 MBi_SendMP(u32 a, u32 b_, u32 c_) {
    u16 b = b_;
    u16 c = c_;
    s32 r;
    if (*(u16 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x528) == 0 || *(u16 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x526) == 1) {
        return 1;
    }
    switch (*(u16 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x524)) {
    case 1:
        r = ((s32 (*)(u32, u32, u16, u16, u16))MBi_SetMPData)(*(u32 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x508), a, b,
                          *(u16 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x52c) == 0 ? 1000 : 0, c);
        if (r == 2) {
            (*(MbCtx_w48 *)&sWork_mb_wm).work[0x50c] = 1;
        }
        if (r == 2) {
            return 0;
        }
        return r;
    case 2:
        r = ((s32 (*)(u32, u32, u16, u16, u16))MBi_SetMPData)((u32)MBi_ChildCallback, a, b, 0, c);
        if (r == 2) {
            (*(MbCtx_w48 *)&sWork_mb_wm).work[0x50c] = 1;
        }
        if (r == 2) {
            return 0;
        }
        return r;
    }
    return 1;
}

s32 MBi_GetGgid(void) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_mb_wm) + 0xc) + 0x8);
}

s32 MBi_GetTgid(void) {
    return *(u16 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_mb_wm) + 0xc) + 0xc);
}

u8 MBi_GetAttribute(void) {
    u8 *w = (u8 *)(*(MBWmStatics *)&sWork_mb_wm).common;
    u32 b1 = *(u16 *)(w + 0x12) != 0 ? 2 : 0;
    u32 b0 = *(u16 *)(w + 0xe) != 0 ? 1 : 0;
    u32 b2 = *(u16 *)(w + 0x14) != 0 ? 4 : 0;
    u32 b3 = *(u16 *)(w + 0x16) != 0 ? 8 : 0;
    return (u8)(b0 | b1 | b2 | b3);
}

s32 MBi_IsStarted(void) {
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_mb_wm) + 0xc) + 0x50d) == 1) {
        return 1;
    }
    return 0;
}

void MBi_CheckWmErrcode(u16 id, u16 result) {
    UnkStruct_020d44fc s;
    if (result != 2 && result != 0) {
        s.id = id;
        s.result = result;
        (*(MbCb_w48 *)((*(MbCtx_w48 *)&sWork_mb_wm).work + 0x51c))(0xff, &s);
    }
}

#pragma thumb reset

