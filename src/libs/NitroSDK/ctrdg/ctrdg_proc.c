#include <nitro/types.h>
#include "libs/NitroSDK/ctrdg/ctrdg_proc.h"
#include "libs/NitroSDK/ctrdg/ctrdg_common.h"
#include "libs/NitroSDK/ctrdg/ctrdg_task.h"
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_spinLock.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/pxi/pxi_fifo.h"
#include "libs/NitroSDK/pxi/pxi_init.h"

typedef struct UnkState_020e0160 UnkState_020e0160;

struct UnkState_020e0160 {
    u8 _0[8];
    u32 initialized;  /* 0x08 */
    u32 fc;           /* 0x0c */
    u8 _10[8];
    u32 f18;          /* 0x18 */
};

#pragma thumb on
void CTRDG_Init(void) {
    if ((*(UnkState_020e0160 *)sWork_ctrdg_proc).initialized) {
        return;
    }
    (*(UnkState_020e0160 *)sWork_ctrdg_proc).initialized = 1;
    CTRDGi_InitCommon();
    (*(UnkState_020e0160 *)sWork_ctrdg_proc).fc = 0;
    PXI_Init();
    while (!PXI_IsCallbackReady(0xd, 1)) {
    }
    ((void (*)(u32, void *))PXI_SetFifoRecvCallback)(0xd, CTRDGi_CallbackForInitModuleInfo);
    CTRDGi_InitModuleInfo();
    ((void (*)(u32, void *))PXI_SetFifoRecvCallback)(0xd, NULL);
    ((void (*)(u32, void *))PXI_SetFifoRecvCallback)(0xd, CTRDGi_PulledOutCallback);
    (*(UnkState_020e0160 *)sWork_ctrdg_proc).f18 = 0;
    CTRDGi_InitTaskThread((s32)sTaskThread_ctrdg_proc);
    ((void (*)(u32, void *))PXI_SetFifoRecvCallback)(0x11, CTRDGi_CallbackForSetPhi);
    CTRDG_Enable(0);
}
#pragma thumb reset

typedef struct {
    u32 busy;
    u32 irq;
} UnkLock_020e01d8;

typedef struct {
    u32 speed;
    u32 phi;
} UnkSave_020e01d8;

typedef struct {
    vu16 ack;
    u16 lockId;
} UnkSync_020e01d8;

typedef struct {
    u16 makerCode;
    u8 gameCode[3];
    u8 _5;
    u16 f6;
    u32 f8;
} UnkBoot_020e01d8;

/* Fixed main RAM address, placed with the CodeWarrior absolute-address syntax:
 * a plain integer constant is rematerialised after the loop instead of kept. */
extern UnkBoot_020e01d8 hwBoot : 0x02fffc30;

#pragma thumb on
#pragma opt_rotateloops off
#pragma opt_common_subs off
void CTRDGi_InitModuleInfo(void)
{
    UnkLock_020e01d8 lock;
    UnkSave_020e01d8 save;
    u32 oldMask;
    u32 buf;
    u16 oldIme;
    s32 wait;
    int i;
    UnkBoot_020e01d8 *boot;
    u32 hdr;

    if ((*(u32 *)sWork_ctrdg_proc) != 0) {
        return;
    }
    (*(u32 *)sWork_ctrdg_proc) = 1;
    if (!(*(vu16 *)0x04000300 & 1)) {
        return;
    }
    oldMask = OS_SetIrqMask(0x40000);
    oldIme = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    CTRDGi_LockByProcessor((*(UnkSync_020e01d8 *)CTRDGi_Work).lockId, (CTRDGRomCycle *)&lock);
    wait = (*(vu16 *)0x04000204 & 0x8000) >> 15;
    CTRDGi_ChangeLatestAccessCycle((u8 *)&save);
    *(vu16 *)0x04000204 &= ~0x8000;
    buf = (u32)sHeaderBuf_ctrdg_proc;
    DC_InvalidateRange((void *)(buf + 0x80), 0x40);
    buf += 0x80;
    MIi_DmaCopy16(1, (u32)0x08000080, (u32)buf, 0x40, 1);
    *(vu16 *)0x04000204 = (u16)((*(vu16 *)0x04000204 & ~0x8000) | (wait << 15));
    CTRDGi_RestoreAccessCycle((volatile CTRDGRomCycle *)&save);
    CTRDGi_UnlockByProcessor((*(UnkSync_020e01d8 *)CTRDGi_Work).lockId, (u8 *)&lock);
    if (*(u8 *)0x02ffff9b != 0 || *(u8 *)0x02ffff9a == 0) {
        hdr = (u32)sHeaderBuf_ctrdg_proc;
        boot = &hwBoot;
        boot->makerCode = *(u16 *)(hdr + 0xbe);
        for (i = 0; i < 3; i++) {
            *(u8 *)((u32)boot + i + 2) = *(u8 *)(hdr + i + 0xb5);
        }
        boot->f6 = *(u16 *)(hdr + 0xb0);
        boot->f8 = *(u32 *)(hdr + 0xac);
        *(u8 *)0x02ffff9b = CTRDG_IsExisting() ? 1 : 0;
        *(u8 *)0x02ffff9a = 1;
    }
    MIi_CpuCopy32((void *)0xffff0020, data_0212c2c4, 0x9c);
    DC_FlushAll();
    CTRDGi_SendtoPxi((((u32)sHeaderBuf_ctrdg_proc - 0x02000000) >> 5) << 6 | 1);
    while ((*(UnkSync_020e01d8 *)CTRDGi_Work).ack != 1) {
        WaitByLoop(1);
    }
    {
        u16 prev = *(vu16 *)0x04000208;
        *(vu16 *)0x04000208 = oldIme;
        (void)prev;
    }
    OS_SetIrqMask(oldMask);
}
#pragma thumb reset
#pragma opt_rotateloops reset
#pragma opt_common_subs reset

#pragma thumb on

void CTRDGi_CallbackForInitModuleInfo(s32 p0, s32 p1) {
    if ((0x3f & (s32)p1) == 1) {
        *(u16 *)CTRDGi_Work = 1;
        return;
    }
    ((s32 (*)())OS_Terminate)((0x3f & (s32)p1), p1);
}

void CTRDGi_PulledOutCallback(u32 tag, u32 data, BOOL err) {
    if ((data & 0x3f) == 0x11) {
        if ((*(CTRDGProcWork *)sWork_ctrdg_proc).isPulledOutHandled == 0) {
            BOOL r = FALSE;
            if ((*(CTRDGProcWork *)sWork_ctrdg_proc).pulledOutCallback != NULL) {
                r = (*(CTRDGProcWork *)sWork_ctrdg_proc).pulledOutCallback();
            }
            if (r) {
                CTRDG_TerminateForPulledOut();
            }
            (*(CTRDGProcWork *)sWork_ctrdg_proc).isPulledOutHandled = 1;
        }
    } else {
        OS_Terminate();
    }
}

void CTRDG_SetPulledOutCallback(s32 p0) {
    *(u32 *)((u8 *)sWork_ctrdg_proc + 0x18) = p0;
}

void CTRDG_TerminateForPulledOut(void) {
    CTRDGi_SendtoPxi(2);
    OS_Terminate();
}

void CTRDG_SendToARM7(s32 p0) {
    PXI_SendWordByFifo(0x10, p0, 0);
}

void CTRDGi_CallbackForSetPhi(void) {
    *(u32 *)((u8 *)sWork_ctrdg_proc + 0x4) = 0;
}

#pragma thumb reset

