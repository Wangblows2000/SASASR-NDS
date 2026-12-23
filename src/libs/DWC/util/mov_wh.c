#include <nitro/types.h>
#include "libs/DWC/util/mov_wh.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/common/rand.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/wm/wm_ds.h"
#include "libs/NitroSDK/wm/wm_etc.h"
#include "libs/NitroSDK/wm/wm_ks.h"
#include "libs/NitroSDK/wm/wm_mp.h"
#include "libs/NitroSDK/wm/wm_standard.h"
#include "libs/NitroSDK/wm/wm_sync.h"

#pragma thumb on

void DWCi_MOV_WH_SetWork(u8 *p0) {
    *(u32 *)((u8 *)sState_mov_wh + 0x4) = (u32)p0;
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x13a8) = 0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x13ac) = 0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x13b0) = 0;
}

void DWCi_MOV_WH_ChangeSysState(s32 p0) {
    s32 t0 = *(u32 *)sState_mov_wh;
    if (t0 != 0) {
        ((s32 (*)())t0)(0x8000000, data_0210e770, *(u32 *)((u8 *)sStateNames_mov_wh + (*(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40) << 2)), t0);
    }
    *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40) = p0;
    s32 t1 = *(u32 *)sState_mov_wh;
    if (t1 != 0) {
        ((s32 (*)())t1)(0x8000000, data_0210e778, *(u32 *)((u8 *)sStateNames_mov_wh + (*(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40) << 2)), t1);
    }
}

void DWCi_MOV_WH_SetError(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)sState_mov_wh + 0x4);
    if ((u32)(*(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40) - 0x9) > (u32)1) {
        *(u32 *)((u8 *)t0 + 0x54) = p0;
    }
}

s32 DWCi_MOV_WH_StateInSetParentParam(void) {
    DWCi_MOV_WH_ChangeSysState(3);
    s32 t0 = WM_SetParentParameter((u32)DWCi_MOV_WH_StateOutSetParentParam, (WMParentParam *)*(u32 *)((u8 *)sState_mov_wh + 0x4));
    if (t0 != 2) {
        ((s32 (*)())DWCi_MOV_WH_SetError)();
        DWCi_MOV_WH_ChangeSysState(9);
        return 0;
    }
    return 1;
}

#pragma thumb reset

/* context at sState_mov_wh.ctx (0x0208ad1c sets it) */

#pragma thumb on

void DWCi_MOV_WH_StateOutSetParentParam(UnkArg_0208add8 *arg) {
    if (arg->err != 0) {
        DWCi_MOV_WH_SetError(arg->err);
        DWCi_MOV_WH_ChangeSysState(9);
        return;
    }
    if ((*(DWCi_MOV_WHState *)sState_mov_wh).work->parentWEPKeyGenerator != 0) {
        if (!DWCi_MOV_WH_StateInSetParentWEPKey()) {
            DWCi_MOV_WH_ChangeSysState(9);
        }
    } else {
        if (!DWCi_MOV_WH_StateInStartParent()) {
            DWCi_MOV_WH_ChangeSysState(9);
        }
    }
}

#pragma thumb reset

/* context at sState_mov_wh.ctx (0x0208ad1c sets it) */

#pragma thumb on

BOOL DWCi_MOV_WH_StateInSetParentWEPKey(void) {
    void *a;
    s32 r;
    DWCi_MOV_WH_ChangeSysState(3);
    a = (void *)(*(DWCi_MOV_WHState *)sState_mov_wh).work->parentWEPKeyGenerator((u16 *)((u8 *)&(*(DWCi_MOV_WHState *)sState_mov_wh).work->wepKey), (const WMParentParam *)(*(DWCi_MOV_WHState *)sState_mov_wh).work);
    r = WM_SetWEPKey((s32)((void (*)(void *))DWCi_MOV_WH_StateOutSetParentWEPKey), (s32)a, (s32)((u8 *)&(*(DWCi_MOV_WHState *)sState_mov_wh).work->wepKey));
    if (r != 2) {
        DWCi_MOV_WH_SetError(r);
        DWCi_MOV_WH_ChangeSysState(9);
        return FALSE;
    }
    return TRUE;
}

void DWCi_MOV_WH_StateOutSetParentWEPKey(u8 *p0) {
    s32 t0 = *(u16 *)((u8 *)p0 + 0x2);
    if (t0 != 0) {
        DWCi_MOV_WH_SetError(t0);
        DWCi_MOV_WH_ChangeSysState(9);
        return;
    }
    s32 t1 = DWCi_MOV_WH_StateInStartParent();
    if (t1 == 0) {
        DWCi_MOV_WH_ChangeSysState(9);
    }
}

s32 DWCi_MOV_WH_StateInStartParent(void) {
    if ((u32)(*(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40) - 0x4) <= (u32)2) {
        return 1;
    }
    s32 t0 = ((s32 (*)())WM_StartParent)((u32)DWCi_MOV_WH_StateOutStartParent);
    if (t0 != 2) {
        ((s32 (*)())DWCi_MOV_WH_SetError)();
        return 0;
    }
    *(u16 *)(*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x50) = 0;
    *(u16 *)(*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x52) = 1;
    return 1;
}

void DWCi_MOV_WH_StateOutStartParent(UnkMsg_0208aec8 *msg) {
    u16 bit = 1 << msg->f10;
    s32 r;

    if (msg->f2 != 0) {
        DWCi_MOV_WH_SetError(msg->f2);
        DWCi_MOV_WH_ChangeSysState(9);
        return;
    }
    switch (msg->f8) {
    case 7:
        if ((*(DWCi_MOV_WHState *)sState_mov_wh).print) {
            (*(DWCi_MOV_WHState *)sState_mov_wh).print(0x08000000, data_0210e77c, msg->f10);
        }
        if ((*(DWCi_MOV_WHState *)sState_mov_wh).work->judgeAcceptFunc && !(*(DWCi_MOV_WHState *)sState_mov_wh).work->judgeAcceptFunc(msg)) {
            r = WM_Disconnect(0, msg->f10);
            if (r != 2) {
                DWCi_MOV_WH_SetError(r);
                DWCi_MOV_WH_ChangeSysState(9);
            }
            return;
        }
        (*(DWCi_MOV_WHState *)sState_mov_wh).work->connectBitmap |= bit;
        break;
    case 9:
        if ((*(DWCi_MOV_WHState *)sState_mov_wh).print) {
            (*(DWCi_MOV_WHState *)sState_mov_wh).print(0x08000000, data_0210e7a8, msg->f10);
        }
        (*(DWCi_MOV_WHState *)sState_mov_wh).work->connectBitmap &= (u16)~bit;
        break;
    case 0:
        if (!DWCi_MOV_WH_StateInStartParentMP()) {
            DWCi_MOV_WH_ChangeSysState(9);
        }
        break;
    default:
        if ((*(DWCi_MOV_WHState *)sState_mov_wh).print) {
            (*(DWCi_MOV_WHState *)sState_mov_wh).print(0x08000000, data_0210e7d4, msg->f8);
        }
        break;
    case 2:
        break;
    }
}

#pragma thumb reset

/* context at sState_mov_wh.ctx (0x0208ad1c sets it) */

#pragma thumb on

BOOL DWCi_MOV_WH_StateInStartParentMP(void) {
    s32 r;
    DWCi_MOV_WHWork *c;
    if ((u32)((*(DWCi_MOV_WHState *)sState_mov_wh).work->sysState - 4) <= 2) {
        return TRUE;
    }
    DWCi_MOV_WH_ChangeSysState(4);
    c = (*(DWCi_MOV_WHState *)sState_mov_wh).work;
    r = WM_StartMP(((void (*)(void *))DWCi_MOV_WH_StateOutStartParentMP), (u16 *)c->recvBuffer, (u16)c->recvBufferSize, (u16 *)c->sendBuffer, (u16)c->sendBufferSize, 1);
    if (r != 2) {
        DWCi_MOV_WH_SetError(r);
        return FALSE;
    }
    return TRUE;
}

void DWCi_MOV_WH_StateOutStartParentMP(UnkMsg_0208b010 *msg) {
    s32 r;

    if (msg->f2 != 0) {
        DWCi_MOV_WH_SetError(msg->f2);
        DWCi_MOV_WH_ChangeSysState(9);
        return;
    }
    switch (msg->f4) {
    case 10:
        if ((*(DWCi_MOV_WHState *)sState_mov_wh).work->connectMode == 2) {
            if ((*(DWCi_MOV_WHState *)sState_mov_wh).work->sysState == 4) {
                if (!DWCi_MOV_WH_StateInStartParentKeyShare()) {
                    if ((*(DWCi_MOV_WHState *)sState_mov_wh).print) {
                        (*(DWCi_MOV_WHState *)sState_mov_wh).print(0x08000000, data_0210e7f4);
                    }
                    DWCi_MOV_WH_ChangeSysState(9);
                }
                return;
            }
            if ((*(DWCi_MOV_WHState *)sState_mov_wh).work->sysState == 6) {
                return;
            }
        } else if ((*(DWCi_MOV_WHState *)sState_mov_wh).work->connectMode == 4) {
            r = ((s32 (*)(void *, s32, s32, s32, s32))WM_StartDataSharing)((u8 *)(*(DWCi_MOV_WHState *)sState_mov_wh).work + 0x13e0, 0xd, 7, 0x44, 1);
            if (r) {
                DWCi_MOV_WH_SetError(r);
                DWCi_MOV_WH_ChangeSysState(9);
                return;
            }
            DWCi_MOV_WH_ChangeSysState(5);
            return;
        }
        DWCi_MOV_WH_ChangeSysState(4);
        return;
    case 11:
        break;
    case 12:
    case 13:
    default:
        if ((*(DWCi_MOV_WHState *)sState_mov_wh).print) {
            (*(DWCi_MOV_WHState *)sState_mov_wh).print(0x08000000, data_0210e7d4, msg->f4);
        }
        break;
    }
}

s32 DWCi_MOV_WH_StateInStartParentKeyShare(void) {
    DWCi_MOV_WH_ChangeSysState(6);
    s32 t0 = ((s32 (*)())WM_StartKeySharing)((*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x1e00), 0xd);
    if (t0 != 2) {
        ((s32 (*)())DWCi_MOV_WH_SetError)();
        return 0;
    }
    return 1;
}

s32 DWCi_MOV_WH_StateInEndParentKeyShare(void) {
    s32 t0 = ((s32 (*)())WM_EndKeySharing)((*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x1e00), *(u32 *)((u8 *)sState_mov_wh + 0x4));
    if (t0 != 2) {
        ((s32 (*)())DWCi_MOV_WH_SetError)();
        return 0;
    }
    return 1;
}

s32 DWCi_MOV_WH_StateInEndParentMP(void) {
    DWCi_MOV_WH_ChangeSysState(3);
    s32 t0 = WM_EndMP((u32)DWCi_MOV_WH_StateOutEndParentMP);
    if (t0 != 2) {
        ((s32 (*)())DWCi_MOV_WH_SetError)();
        return 0;
    }
    return 1;
}

void DWCi_MOV_WH_StateOutEndParentMP(u8 *p0) {
    s32 t0 = *(u16 *)((u8 *)p0 + 0x2);
    if (t0 != 0) {
        DWCi_MOV_WH_SetError(t0);
        DWCi_MOV_WH_Reset();
        return;
    }
    s32 t1 = DWCi_MOV_WH_StateInEndParent();
    if (t1 == 0) {
        s32 t2 = *(u32 *)sState_mov_wh;
        if (t2 != 0) {
            ((s32 (*)())t2)(0x8000000, data_0210e824, t2);
        }
        DWCi_MOV_WH_Reset();
    }
}

s32 DWCi_MOV_WH_StateInEndParent(void) {
    s32 t0 = WM_EndParent((u32)DWCi_MOV_WH_StateOutEndParent);
    if (t0 != 2) {
        ((s32 (*)())DWCi_MOV_WH_SetError)();
        return 0;
    }
    return 1;
}

void DWCi_MOV_WH_StateOutEndParent(u8 *p0) {
    s32 t0 = *(u16 *)((u8 *)p0 + 0x2);
    if (t0 != 0) {
        DWCi_MOV_WH_SetError(t0);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(1);
}

s32 DWCi_MOV_WH_StateInEndChildKeyShare(void) {
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40) != 6) {
        return 0;
    }
    DWCi_MOV_WH_ChangeSysState(3);
    s32 t0 = ((s32 (*)())WM_EndKeySharing)((*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x1e00), *(u32 *)((u8 *)sState_mov_wh + 0x4));
    if (t0 != 2) {
        ((s32 (*)())DWCi_MOV_WH_SetError)();
        return 0;
    }
    return 1;
}

s32 DWCi_MOV_WH_StateInEndChildMP(void) {
    DWCi_MOV_WH_ChangeSysState(3);
    s32 t0 = WM_EndMP((u32)DWCi_MOV_WH_StateOutEndChildMP);
    if (t0 != 2) {
        ((s32 (*)())DWCi_MOV_WH_SetError)();
        return 0;
    }
    return 1;
}

void DWCi_MOV_WH_StateOutEndChildMP(u8 *p0) {
    s32 t0 = *(u16 *)((u8 *)p0 + 0x2);
    if (t0 != 0) {
        DWCi_MOV_WH_SetError(t0);
        DWCi_MOV_WH_Finalize();
        return;
    }
    s32 t1 = DWCi_MOV_WH_StateInEndChild();
    if (t1 == 0) {
        DWCi_MOV_WH_ChangeSysState(9);
    }
}

s32 DWCi_MOV_WH_StateInEndChild(void) {
    DWCi_MOV_WH_ChangeSysState(3);
    s32 t0 = WM_Disconnect((void *)(u32)DWCi_MOV_WH_StateOutEndChild, 0);
    if (t0 != 2) {
        ((s32 (*)())DWCi_MOV_WH_SetError)();
        DWCi_MOV_WH_Reset();
        return 0;
    }
    return 1;
}

void DWCi_MOV_WH_StateOutEndChild(u8 *p0) {
    s32 t0 = *(u16 *)((u8 *)p0 + 0x2);
    if (t0 != 0) {
        DWCi_MOV_WH_SetError(t0);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(1);
}

s32 DWCi_MOV_WH_StateInReset(void) {
    DWCi_MOV_WH_ChangeSysState(3);
    s32 t0 = WM_Reset((u32)DWCi_MOV_WH_StateOutReset);
    if (t0 != 2) {
        ((s32 (*)())DWCi_MOV_WH_SetError)();
        return 0;
    }
    return 1;
}

void DWCi_MOV_WH_StateOutReset(u8 *p0) {
    if (*(u16 *)((u8 *)p0 + 0x2) != 0) {
        DWCi_MOV_WH_ChangeSysState(9);
        DWCi_MOV_WH_SetError(*(u16 *)((u8 *)p0 + 0x2));
        return;
    }
    DWCi_MOV_WH_ChangeSysState(1);
}

void DWCi_MOV_WH_StateOutEnd(u8 *p0) {
    if (*(u16 *)((u8 *)p0 + 0x2) != 0) {
        DWCi_MOV_WH_ChangeSysState(0xa);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(0);
}

void DWCi_MOV_WH_SetGgid(s32 p0) {
    *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x8) = p0;
}

s32 DWCi_MOV_WH_GetBitmap(void) {
    return *(u16 *)(*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x52);
}

s32 DWCi_MOV_WH_GetSystemState(void) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40);
}

#pragma thumb reset

/* context at sState_mov_wh.ctx (0x0208ad1c sets it) */

#pragma thumb on

BOOL DWCi_MOV_WH_StartMeasureChannel(void) {
    u16 mac[3];
    s32 r;
    u32 v;
    OS_GetMacAddress((s32)mac);
    v = *(volatile u32 *)0x02fffc3c;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->rand = mac[2] + (mac[1] + (mac[0] + v));
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->rand = (*(DWCi_MOV_WHState *)sState_mov_wh).work->rand * 0x10dcd + 0x3039;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->channel = 0;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->channelBusyRatio = 0x65;
    DWCi_MOV_WH_ChangeSysState(3);
    r = DWCi_MOV_WH_StateInMeasureChannel(1);
    if (r == 0x18) {
        DWCi_MOV_WH_SetError(0x18);
        DWCi_MOV_WH_ChangeSysState(9);
        return FALSE;
    }
    if (r != 2) {
        DWCi_MOV_WH_SetError(r);
        DWCi_MOV_WH_ChangeSysState(9);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset

/* context at sState_mov_wh.ctx (0x0208ad1c sets it) */

#pragma thumb on

u16 DWCi_MOV_WH_StateInMeasureChannel(u16 ch) {
    u16 allowed = ((u16 (*)(void))WM_GetAllowedChannel)();
    if (allowed == 0x8000) {
        DWCi_MOV_WH_SetError(3);
        DWCi_MOV_WH_ChangeSysState(9);
        return 3;
    }
    if (allowed == 0) {
        DWCi_MOV_WH_SetError(0x16);
        DWCi_MOV_WH_ChangeSysState(9);
        return 0x18;
    }
    while (!((1 << (ch - 1)) & allowed)) {
        ch++;
        if (ch > 16) {
            return 0x18;
        }
    }
    return ((s32 (*)(void (*)(void *), u16))DWCi_MOV_WH_MeasureChannel)(((void (*)(void *))DWCi_MOV_WH_StateOutMeasureChannel), ch);
}

#pragma thumb reset

/* context at sState_mov_wh.ctx (0x0208ad1c sets it) */

#pragma thumb on

void DWCi_MOV_WH_StateOutMeasureChannel(UnkArg_0208b408 *arg) {
    u16 r;
    if (arg->err != 0) {
        DWCi_MOV_WH_SetError(arg->err);
        DWCi_MOV_WH_ChangeSysState(9);
        return;
    }
    if ((*(DWCi_MOV_WHState *)sState_mov_wh).print != 0) {
        (*(DWCi_MOV_WHState *)sState_mov_wh).print(0x8000000, data_0210e87c, arg->ch, arg->busy);
    }
    {
        u16 ch = arg->ch;
        u16 busy = arg->busy;
        if ((*(DWCi_MOV_WHState *)sState_mov_wh).work->channelBusyRatio > busy) {
            (*(DWCi_MOV_WHState *)sState_mov_wh).work->channelBusyRatio = busy;
            (*(DWCi_MOV_WHState *)sState_mov_wh).work->channelBitmap = 1 << (ch - 1);
        } else if ((*(DWCi_MOV_WHState *)sState_mov_wh).work->channelBusyRatio == busy) {
            (*(DWCi_MOV_WHState *)sState_mov_wh).work->channelBitmap |= (u16)(1 << (ch - 1));
        }
        r = DWCi_MOV_WH_StateInMeasureChannel(ch + 1);
        if (r == 0x18) {
            DWCi_MOV_WH_ChangeSysState(7);
        } else if (r != 2) {
            DWCi_MOV_WH_ChangeSysState(9);
        }
    }
}

void DWCi_MOV_WH_MeasureChannel(s32 p0, s32 p1) {
    ((s32 (*)())WM_MeasureChannel)(p0, 3, 0x11, p1, 0x1e);
}

s32 DWCi_MOV_WH_GetMeasureChannel(void) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40);
    if (t0 != 7) {
        ((s32 (*)())OS_Terminate)(t0);
    }
    DWCi_MOV_WH_ChangeSysState(1);
    s32 t1 = DWCi_MOV_WH_SelectChannel(*(u16 *)(*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x60));
    *(u16 *)(*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x5c) = t1;
    s32 t2 = *(u32 *)sState_mov_wh;
    if (t2 != 0) {
        ((s32 (*)())t2)(0x8000000, data_0210e894, *(u16 *)(*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x5c), t2);
    }
    return *(u16 *)(*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x5c);
}

#pragma thumb reset

/* context at sState_mov_wh.ctx (0x0208ad1c sets it) */

#pragma thumb on

s16 DWCi_MOV_WH_SelectChannel(u16 bitmap) {
    s16 last;
    s16 i;
    u16 count;
    u16 n;
    last = 0;
    count = 0;
    for (i = 0; i < 16; i++) {
        if ((1 << i) & bitmap) {
            last = i + 1;
            count++;
        }
    }
    if (count <= 1) {
        return last;
    }
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->rand = (*(DWCi_MOV_WHState *)sState_mov_wh).work->rand * 0x10dcd + 0x3039;
    n = (u16)((count * ((*(DWCi_MOV_WHState *)sState_mov_wh).work->rand & 0xff)) >> 8);
    for (i = 0; i < 16; i++) {
        if (bitmap & 1) {
            if (n == 0) {
                return i + 1;
            }
            n--;
        }
        bitmap >>= 1;
    }
    return 0;
}

#pragma thumb reset

/* context at sState_mov_wh.ctx (0x0208ad1c sets it) */

#pragma thumb on

BOOL DWCi_MOV_WH_Initialize(void) {
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->recvBufferSize = 0;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->sendBufferSize = 0;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->unk_48 = 0;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->myAid = 0;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->connectBitmap = 1;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->errCode = 0;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->parentParam.userGameInfo = 0;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->parentParam.userGameInfoLength = 0;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->judgeAcceptFunc = 0;
    switch (DWCi_MOV_WH_StateInInitialize()) {
    case FALSE:
        return FALSE;
    }
    return TRUE;
}

void DWCi_MOV_WH_IndicateHandler(u8 *p0) {
    if (*(u16 *)((u8 *)p0 + 0x2) == 8) {
        DWCi_MOV_WH_ChangeSysState(9);
        OS_Terminate();
    }
}

s32 DWCi_MOV_WH_StateInInitialize(void) {
    DWCi_MOV_WH_ChangeSysState(3);
    s32 t0 = ((s32 (*)())WM_Initialize)((*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x80), (u32)DWCi_MOV_WH_StateOutInitialize, 2);
    if (t0 != 2) {
        ((s32 (*)())DWCi_MOV_WH_SetError)();
        DWCi_MOV_WH_ChangeSysState(0xa);
        return 0;
    }
    return 1;
}

void DWCi_MOV_WH_StateOutInitialize(u8 *p0) {
    s32 t0 = *(u16 *)((u8 *)p0 + 0x2);
    if (t0 != 0) {
        ((s32 (*)())DWCi_MOV_WH_SetError)(t0);
        DWCi_MOV_WH_ChangeSysState(0xa);
        return;
    }
    s32 t1 = WM_SetIndCallback((u32)DWCi_MOV_WH_IndicateHandler);
    if (t1 != 0) {
        ((s32 (*)())DWCi_MOV_WH_SetError)();
        DWCi_MOV_WH_ChangeSysState(0xa);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(1);
}

/* The target keeps a dead `movs r0,#0` after the OS_Terminate call: the 0 of
 * an assert-style `(cond) || (panic(), 0)`. It survives only when that 0 goes
 * through one more ?: and with this pragma. The exact spelling is inferred
 * from the code generation; the original macro is unknown. */
#pragma opt_optimizecontrolflow off

static inline BOOL Panic_0208b658(void) {
    OS_Terminate();
    return FALSE;
}

static inline BOOL Fail_0208b658(void) {
    BOOL r = Panic_0208b658();
    return r ? r : FALSE;
}

s32 DWCi_MOV_WH_ParentConnect(s32 mode, u16 a, u16 b) {
    (void)((*(DWCi_MOV_WHState *)sState_mov_wh).work->sysState == 1 || Fail_0208b658());
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->recvBufferSize = 0x180;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->sendBufferSize = 0xe0;
    if ((*(DWCi_MOV_WHState *)sState_mov_wh).print) {
        (*(DWCi_MOV_WHState *)sState_mov_wh).print(0x08000000, data_0210e84c, (*(DWCi_MOV_WHState *)sState_mov_wh).work->recvBufferSize);
    }
    if ((*(DWCi_MOV_WHState *)sState_mov_wh).print) {
        (*(DWCi_MOV_WHState *)sState_mov_wh).print(0x08000000, data_0210e864, (*(DWCi_MOV_WHState *)sState_mov_wh).work->sendBufferSize);
    }
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->connectMode = mode;
    DWCi_MOV_WH_ChangeSysState(3);
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->parentParam.tgid = a;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->parentParam.channel = b;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->parentParam.beaconPeriod = WM_GetDispersionBeaconPeriod();
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->parentParam.parentMaxSize = 0xd0;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->parentParam.childMaxSize = 0x44;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->parentParam.maxEntry = 2;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->parentParam.CS_Flag = 0;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->parentParam.multiBootFlag = 0;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->parentParam.entryFlag = 1;
    (*(DWCi_MOV_WHState *)sState_mov_wh).work->parentParam.KS_Flag = (mode == 2) ? 1 : 0;
    if (mode == 0 || mode == 2 || mode == 4) {
        return DWCi_MOV_WH_StateInSetParentParam();
    }
    if ((*(DWCi_MOV_WHState *)sState_mov_wh).print) {
        (*(DWCi_MOV_WHState *)sState_mov_wh).print(0x08000000, data_0210e8ac, mode);
    }
    return 0;
}

#pragma opt_optimizecontrolflow reset

void DWCi_MOV_WH_SetJudgeAcceptFunc(s32 p0) {
    *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x4c) = p0;
}

void DWCi_MOV_WH_GetSharedDataAdr(s32 p0) {
    WM_GetSharedDataAddress((void *)(*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x13e0), (WMDataSet *)(*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x1c00), p0);
}

BOOL DWCi_MOV_WH_StepDataSharing(const void *send) {
    s32 r = ((s32 (*)(void *, const void *, void *))WM_StepDataSharing)((u8 *)(*(DWCi_MOV_WHState *)sState_mov_wh).work + 0x13e0, send, (u8 *)(*(DWCi_MOV_WHState *)sState_mov_wh).work + 0x1c00);
    if (r == 7) {
        if ((*(DWCi_MOV_WHState *)sState_mov_wh).print) {
            (*(DWCi_MOV_WHState *)sState_mov_wh).print(0x08000000, data_0210e8c8);
        }
        return FALSE;
    }
    if (r == 5) {
        if ((*(DWCi_MOV_WHState *)sState_mov_wh).print) {
            (*(DWCi_MOV_WHState *)sState_mov_wh).print(0x08000000, data_0210e8f8);
        }
        DWCi_MOV_WH_SetError(r);
        return FALSE;
    }
    if (r != 0) {
        DWCi_MOV_WH_SetError(r);
        return FALSE;
    }
    return TRUE;
}

void DWCi_MOV_WH_Reset(void) {
    s32 t0 = DWCi_MOV_WH_StateInReset();
    if (t0 == 0) {
        DWCi_MOV_WH_ChangeSysState(0xa);
    }
}

void DWCi_MOV_WH_Finalize(void) {
    s32 st = (*(DWCi_MOV_WHState *)sState_mov_wh).work->sysState;
    if (st == 1) {
        void (*cb)(u32, const char *, ...) = (*(DWCi_MOV_WHState *)sState_mov_wh).print;
        if (cb != 0) {
            cb(0x8000000, data_0210e92c);
        }
    } else {
        void (*cb)(u32, const char *, ...) = (*(DWCi_MOV_WHState *)sState_mov_wh).print;
        if (cb != 0) {
            /* "DWCi_MOV_WH_Finalize, state = %d\n" */
            cb(0x8000000, data_0210e950, st);
        }
        if ((*(DWCi_MOV_WHState *)sState_mov_wh).work->sysState != 6 && (*(DWCi_MOV_WHState *)sState_mov_wh).work->sysState != 5 && (*(DWCi_MOV_WHState *)sState_mov_wh).work->sysState != 4) {
            DWCi_MOV_WH_ChangeSysState(3);
            DWCi_MOV_WH_Reset();
            return;
        }
        DWCi_MOV_WH_ChangeSysState(3);
        switch ((*(DWCi_MOV_WHState *)sState_mov_wh).work->connectMode) {
        case 3:
            if (!DWCi_MOV_WH_StateInEndChildKeyShare()) {
                DWCi_MOV_WH_Reset();
            }
            break;
        case 1:
        case 5:
            if (!DWCi_MOV_WH_StateInEndChildMP()) {
                DWCi_MOV_WH_Reset();
            }
            break;
        case 2:
            if (!DWCi_MOV_WH_StateInEndParentKeyShare()) {
                DWCi_MOV_WH_Reset();
            }
            break;
        case 0:
        case 4:
            if (!DWCi_MOV_WH_StateInEndParentMP()) {
                DWCi_MOV_WH_Reset();
            }
            break;
        }
    }
}

s32 DWCi_MOV_WH_End(void) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)sState_mov_wh + 0x4) + 0x40);
    if (t0 != 1) {
        ((s32 (*)())OS_Terminate)(t0);
    }
    DWCi_MOV_WH_ChangeSysState(3);
    s32 t1 = WM_End((u32)DWCi_MOV_WH_StateOutEnd);
    if (t1 != 2) {
        DWCi_MOV_WH_ChangeSysState(9);
        return 0;
    }
    return 1;
}

#pragma thumb reset

