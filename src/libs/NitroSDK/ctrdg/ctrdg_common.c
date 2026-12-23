#include <nitro/types.h>
#include "libs/NitroSDK/ctrdg/ctrdg_common.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_protectionRegion.h"
#include "libs/NitroSDK/os/os_spinLock.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/pxi/pxi_fifo.h"

typedef struct UnkCartInfo_020dff74 UnkCartInfo_020dff74;
typedef struct UnkState_020dff74 UnkState_020dff74;

struct UnkCartInfo_020dff74 {
    u16 maker;
    u16 _2;
    u8 _4;
    struct {
        u8 detectable : 1;
        u8 pulledOut : 1;
        u8 rest : 6;
    } f5;
    u16 _6;
    u32 gameCode;     /* 0x08 */
};

struct UnkState_020dff74 {
    u8 _0[6];
    u16 lockId;
};

#pragma thumb on

s32 CTRDG_IsBitID(s32 p0) {
    s32 t0 = CTRDG_IsExisting();
    if (t0 != 0) {
        s32 t1 = CTRDGi_IsBitIDAtInit(p0);
        if (t1 != 0) {
            return 1;
        }
    }
    return 0;
}

s32 CTRDGi_IsBitIDAtInit(s32 p0) {
    s32 t0 = *(u16 *)0x2fffc30;
    s32 v1 = 0;
    if (t0 != 0xffff) {
        s32 v2 = v1;
        if (t0 != 0) {
            s32 v3 = v2;
            if (((s32)p0 & ~*(u8 *)0x2fffc30) != 0) {
                v3 = 1;
            }
            v2 = v3;
        }
        v1 = v2;
    }
    return v1;
}

#pragma thumb reset

#define CART_INFO ((UnkCartInfo_020dff74 *)0x02fffc30)

#pragma thumb on
BOOL CTRDG_IsExisting(void) {
    BOOL ret = TRUE;
    CTRDGLockByProc lock;
    CTRDGRomCycle save;
    u8 fixed;
    UnkCartInfo_020dff74 *info = CART_INFO;
    CTRDGHeader *rom = (CTRDGHeader *)0x08000000;

    if (!CTRDGi_IsExistingAtInit()) {
        return FALSE;
    }
    if (info->f5.pulledOut == 1) {
        return FALSE;
    }
    CTRDGi_LockByProcessor((*(UnkState_020dff74 *)&CTRDGi_EnableFlag).lockId, (CTRDGRomCycle *)&lock);
    CTRDGi_ChangeLatestAccessCycle((u8 *)&save);
    fixed = rom->isRomCode;
    if ((fixed == 0x96 && info->maker != rom->moduleID) ||
        (fixed != 0x96 && info->maker != *(vu16 *)0x0801fffe) ||
        (info->gameCode != rom->gameCode && info->f5.detectable)) {
        info->f5.pulledOut = 1;
        ret = FALSE;
    }
    CTRDGi_RestoreAccessCycle(&save);
    CTRDGi_UnlockByProcessor((*(UnkState_020dff74 *)&CTRDGi_EnableFlag).lockId, (u8 *)&lock);
    return ret;
}

void CTRDGi_ChangeLatestAccessCycle(u8 *p0) {
    *(u32 *)p0 = ((s32)(*(volatile u16 *)0x4000204 & 0xc) >> 2);
    *(u32 *)((u8 *)p0 + 0x4) = ((s32)(0x10 & *(volatile u16 *)0x4000204) >> 4);
    *(volatile u16 *)0x4000204 = ((*(volatile u16 *)0x4000204 & ~0xc) | 0xc);
    *(volatile u16 *)0x4000204 = (*(volatile u16 *)0x4000204 & ~0x10);
}

void CTRDGi_RestoreAccessCycle(volatile CTRDGRomCycle *p) {
    u32 v;

    v = p->c1;
    *(vu16 *)0x04000204 = (u16)((*(vu16 *)0x04000204 & ~0xc) | (v << 2));
    v = p->c2;
    *(vu16 *)0x04000204 = (u16)((*(vu16 *)0x04000204 & ~0x10) | (v << 4));
}

void CTRDGi_LockByProcessor(u16 id, CTRDGRomCycle *l) {
    for (;;) {
        l->c2 = OS_DisableInterrupts();
        if ((l->c1 = OS_ReadOwnerOfLockWord((void *)0x02ffffe8) & 0x40) != 0) {
            break;
        }
        if (((s32 (*)(u16))OS_TryLockCartridge)(id) == 0) {
            break;
        }
        OS_RestoreInterrupts(l->c2);
        WaitByLoop(1);
    }
}

void CTRDGi_UnlockByProcessor(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)p1;
    if (t0 == 0) {
        ((s32 (*)())OS_UnLockCartridge_veneer)(p0, t0);
    }
    OS_RestoreInterrupts(*(u32 *)((u8 *)p1 + 0x4));
}

void CTRDGi_SendtoPxi(u32 data) {
    while (PXI_SendWordByFifo(0xd, data, 0) != 0) {
        WaitByLoop(1);
    }
}

void CTRDG_Enable(u32 enable) {
    u32 e = OS_DisableInterrupts();

    CTRDGi_EnableFlag = enable;
    if (CTRDGi_IsExistingAtInit()) {
        OS_SetDPermissionsForProtectionRegion(0xf000, enable ? 0x1000 : 0x5000);
        if (enable) {
            DC_FlushAll();
            DC_WaitWriteBufferEmpty();
            OS_DisableICacheForProtectionRegion(8);
            OS_DisableDCacheForProtectionRegion(8);
            OS_DisableWriteBufferForProtectionRegion(8);
        } else {
            OS_EnableICacheForProtectionRegion(8);
            OS_EnableDCacheForProtectionRegion(8);
            OS_EnableWriteBufferForProtectionRegion(8);
        }
    }
    OS_RestoreInterrupts(e);
}
#pragma thumb reset

