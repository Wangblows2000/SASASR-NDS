#include <nitro/types.h>
#include "libs/DWC/util/mov_mbp.h"
#include "libs/DWC/util/mov_wh.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/mb/mb_common.h"
#include "libs/NitroSDK/mb/mb_parent.h"
#include "libs/NitroSDK/mb/mb_wm.h"
#include "libs/NitroSDK/mb/types.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

typedef struct UnkMb_w29 UnkMb_w29;
typedef struct UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback;

struct UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
    MBPChildInfo ent[15];  /* 0x0e */
    u8 pad[0x1b140 - 0xe - 15 * 0x1e];
    u32 f1b140;
    u32 f1b144;
};

struct UnkMb_w29 {
    u8 f0[0x2c];
    u8 f2c[0x1b144 - 0x2c];
    void *f1b144;
};

#pragma thumb on

void DWCi_MOV_MBP_SetWork(s32 p0) {
    *(u32 *)((u8 *)&sWork_mov_mbp) = p0;
    DWCi_MOV_WH_SetWork(((u8 *)p0 + 0x1b160));
    *(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_mov_mbp) + 0x1b140) = 0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_mov_mbp) + 0x1b144) = 0;
}

void DWCi_MOV_MBP_Init(s32 a, s32 b) {
    MBUserInfo g;
    u8 *owner = (u8 *)0x02fffc80;
    g.favoriteColor = 1;
    g.nameLength = owner[0x1a];
    MI_CpuCopy8(owner + 6, g.name, 0x14);
    g.playerNo = 0;
    {
        UnkStruct_0212037c_DWCi_MOV_MBP_Init z = {0, 0, 0, 0, 0, 0, 0};
        *sWork_mov_mbp = z;
    }
    *(void **)((u8 *)sWork_mov_mbp + 0x1b140) = (u8 *)sWork_mov_mbp + 0x10040;
    if (MB_Init(*(void **)((u8 *)sWork_mov_mbp + 0x1b140), &g, a, b, 2) != 0) {
        OS_Terminate();
    }
    MB_SetParentCommParam(0x100, 1);
    MB_CommSetParentStateCallback((s32)DWCi_MOV_MBP_ParentStateCallback);
    DWCi_MOV_MBP_ChangeState(1);
}

void DWCi_MOV_MBP_Start(s32 p0, s32 p1) {
    DWCi_MOV_MBP_ChangeState(2);
    s32 t0 = ((s32 (*)())MB_StartParentFromIdle)(p1);
    if (t0 != 0) {
        DWCi_MOV_MBP_ChangeState(7);
        return;
    }
    s32 t1 = DWCi_MOV_MBP_RegistFile((u32 *)p0);
    if (t1 == 0) {
        OS_Terminate();
    }
}

BOOL DWCi_MOV_MBP_RegistFile(u32 *p) {
    FSFile file;
    FSFile *fp;
    BOOL ret = FALSE;
    if (*p == 0) {
        fp = NULL;
    } else {
        fp = &file;
        FS_InitFile((UnkStruct_020cb280 *)fp);
        if (!((BOOL (*)(FSFile *, u32))FS_OpenFile)(fp, *p)) {
            return FALSE;
        }
    }
    if (MB_GetSegmentLength(fp)) {
        (*(UnkMb_w29 * *)&sWork_mov_mbp)->f1b144 = (*(UnkMb_w29 * *)&sWork_mov_mbp)->f2c;
        if ((*(UnkMb_w29 * *)&sWork_mov_mbp)->f1b144 != NULL && MB_ReadSegment(fp, (*(UnkMb_w29 * *)&sWork_mov_mbp)->f1b144, 0x10000) &&
            MB_RegisterFile((u8 *)p, (*(UnkMb_w29 * *)&sWork_mov_mbp)->f1b144)) {
            ret = TRUE;
        }
    }
    if (fp == &file) {
        FS_CloseFile((s32)&file);
    }
    return ret;
}

void DWCi_MOV_MBP_AcceptChild(u16 aid) {
    if (MB_CommResponseRequest(aid, 1) == 0) {
        u16 mask = ~(1 << aid);
        u32 e = OS_DisableInterrupts();
        sWork_mov_mbp->f2 &= mask;
        sWork_mov_mbp->f4 &= mask;
        sWork_mov_mbp->f6 &= mask;
        sWork_mov_mbp->f8 &= mask;
        sWork_mov_mbp->fa &= mask;
        sWork_mov_mbp->fc &= mask;
        OS_RestoreInterrupts(e);
        MB_DisconnectChild(aid);
    }
}

void DWCi_MOV_MBP_KickChild(u16 aid) {
    if (MB_CommResponseRequest(aid, 0) == 0) {
        u16 mask = ~(1 << aid);
        u32 e = OS_DisableInterrupts();
        sWork_mov_mbp->f2 &= mask;
        sWork_mov_mbp->f4 &= mask;
        sWork_mov_mbp->f6 &= mask;
        sWork_mov_mbp->f8 &= mask;
        sWork_mov_mbp->fa &= mask;
        sWork_mov_mbp->fc &= mask;
        OS_RestoreInterrupts(e);
        MB_DisconnectChild(aid);
    } else {
        u32 e = OS_DisableInterrupts();
        sWork_mov_mbp->f4 &= (u16)~(1 << aid);
        sWork_mov_mbp->f2 &= (u16)~(1 << aid);
        OS_RestoreInterrupts(e);
    }
}

void DWCi_MOV_MBP_StartDownload(u16 aid) {
    if (MB_CommResponseRequest(aid, 2) == 0) {
        u16 mask = ~(1 << aid);
        u32 e = OS_DisableInterrupts();
        sWork_mov_mbp->f2 &= mask;
        sWork_mov_mbp->f4 &= mask;
        sWork_mov_mbp->f6 &= mask;
        sWork_mov_mbp->f8 &= mask;
        sWork_mov_mbp->fa &= mask;
        sWork_mov_mbp->fc &= mask;
        OS_RestoreInterrupts(e);
        MB_DisconnectChild(aid);
    } else {
        u32 e = OS_DisableInterrupts();
        s32 bit = 1 << aid;
        sWork_mov_mbp->f6 &= (u16)~bit;
        sWork_mov_mbp->f8 |= (u16)bit;
        OS_RestoreInterrupts(e);
    }
}

void DWCi_MOV_MBP_StartDownloadAll(void) {
    u16 aid;
    DWCi_MOV_MBP_ChangeState(3);
    for (aid = 1; aid < 16; aid++) {
        s32 bit = 1 << aid;
        if ((sWork_mov_mbp->f2 & bit) && !(sWork_mov_mbp->f4 & bit)) {
            if (!(sWork_mov_mbp->f6 & bit)) {
                u16 mask = ~bit;
                u32 e = OS_DisableInterrupts();
                sWork_mov_mbp->f2 &= mask;
                sWork_mov_mbp->f4 &= mask;
                sWork_mov_mbp->f6 &= mask;
                sWork_mov_mbp->f8 &= mask;
                sWork_mov_mbp->fa &= mask;
                sWork_mov_mbp->fc &= mask;
                OS_RestoreInterrupts(e);
                MB_DisconnectChild(aid);
            } else {
                DWCi_MOV_MBP_StartDownload(aid);
            }
        }
    }
}

BOOL DWCi_MOV_MBP_IsBootableAll(void) {
    u16 aid;
    if (sWork_mov_mbp->f2 == 0) {
        return FALSE;
    }
    for (aid = 1; aid < 16; aid++) {
        if ((sWork_mov_mbp->f2 & (1 << aid)) && !MB_CommIsBootable(aid)) {
            return FALSE;
        }
    }
    return TRUE;
}

void DWCi_MOV_MBP_StartRebootAll(void) {
    u16 pending = 0;
    u16 aid;
    for (aid = 1; aid < 16; aid++) {
        s32 bit = 1 << aid;
        if (sWork_mov_mbp->fa & bit) {
            if (MB_CommResponseRequest(aid, 3) == 0) {
                u16 mask = ~bit;
                u32 e = OS_DisableInterrupts();
                sWork_mov_mbp->f2 &= mask;
                sWork_mov_mbp->f4 &= mask;
                sWork_mov_mbp->f6 &= mask;
                sWork_mov_mbp->f8 &= mask;
                sWork_mov_mbp->fa &= mask;
                sWork_mov_mbp->fc &= mask;
                OS_RestoreInterrupts(e);
                MB_DisconnectChild(aid);
            } else {
                pending |= (u16)bit;
            }
        }
    }
    if (pending == 0) {
        DWCi_MOV_MBP_ChangeState(7);
    } else {
        DWCi_MOV_MBP_ChangeState(4);
    }
}

void DWCi_MOV_MBP_Cancel(void) {
    DWCi_MOV_MBP_ChangeState(6);
    MB_EndToIdle();
}

void DWCi_MOV_MBP_CheckAllReboot(void) {
    u32 t0 = *(u32 *)((u8 *)&sWork_mov_mbp);
    u16 t1 = *(u16 *)t0;
    if (t1 == 4) {
        u16 t2 = *(u16 *)((u8 *)t0 + 0x2);
        u16 t3 = *(u16 *)((u8 *)t0 + 0xc);
        if (t2 == t3) {
            ((s32 (*)())MB_EndToIdle)(t3, t2, t0);
        }
    }
}

void DWCi_MOV_MBP_ParentStateCallback(u16 aid, s32 ev, UnkArg_0208a9c0 *arg) {
    switch (ev) {
    case 1:
    case 4:
    case 5:
    case 6:
    case 8:
    case 11:
        break;
    case 2:
        if (DWCi_MOV_MBP_GetState() == 2) {
            UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback *p = (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp);
            u32 e = OS_DisableInterrupts();
            p->f2 |= (u16)(1 << aid);
            OS_RestoreInterrupts(e);
            {
                u8 *d = (*(UnkMac_0208a9c0 *)&(*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->ent[aid - 1].macAddress).b;
                d[0] = arg->mac.b[0];
                d[1] = arg->mac.b[1];
                d[2] = arg->mac.b[2];
                d[3] = arg->mac.b[3];
                d[4] = arg->mac.b[4];
                d[5] = arg->mac.b[5];
            }
            (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->ent[aid - 1].playerNo = aid;
        }
        break;
    case 3:
        if (DWCi_MOV_MBP_GetChildState(aid) != 6) {
            u16 mask = ~(1 << aid);
            u32 e = OS_DisableInterrupts();
            (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->f2 &= mask;
            (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->f4 &= mask;
            (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->f6 &= mask;
            (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->f8 &= mask;
            (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->fa &= mask;
            (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->fc &= mask;
            OS_RestoreInterrupts(e);
            DWCi_MOV_MBP_CheckAllReboot();
        }
        break;
    case 10:
        if (DWCi_MOV_MBP_GetState() != 2) {
            DWCi_MOV_MBP_KickChild(aid);
        } else {
            void *src;
            (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->f4 |= (u16)(1 << aid);
            DWCi_MOV_MBP_AcceptChild(aid);
            src = MB_CommGetChildUser(aid);
            if (src) {
                MI_CpuCopy8(src, ((u8 *)&(*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->ent[aid - 1].user), 0x16);
            }
        }
        break;
    case 14:
        (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->f4 &= (u16)~(1 << aid);
        (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->f6 |= (u16)(1 << aid);
        if (DWCi_MOV_MBP_GetState() == 3) {
            DWCi_MOV_MBP_StartDownload(aid);
        }
        break;
    case 7:
        (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->f8 &= (u16)~(1 << aid);
        (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->fa |= (u16)(1 << aid);
        break;
    case 9:
        (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->fa &= (u16)~(1 << aid);
        (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->fc |= (u16)(1 << aid);
        DWCi_MOV_MBP_CheckAllReboot();
        break;
    case 12:
        if (DWCi_MOV_MBP_GetState() == 4) {
            DWCi_MOV_MBP_ChangeState(5);
        } else {
            DWCi_MOV_MBP_ChangeState(0);
        }
        if ((*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->f1b144) {
            (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->f1b144 = 0;
        }
        if ((*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->f1b140) {
            (*(UnkStruct_0212037c_DWCi_MOV_MBP_ParentStateCallback * *)&sWork_mov_mbp)->f1b140 = 0;
        }
        break;
    case 13:
        switch (arg->f0) {
        case 8:
            break;
        case 1:
        case 2:
        case 9:
            DWCi_MOV_MBP_ChangeState(7);
            break;
        }
        break;
    default:
        OS_Terminate();
        break;
    }
}

void DWCi_MOV_MBP_ChangeState(s32 p0) {
    *(u16 *)*(u32 *)((u8 *)&sWork_mov_mbp) = p0;
}

s32 DWCi_MOV_MBP_GetState(void) {
    return *(u16 *)*(u32 *)((u8 *)&sWork_mov_mbp);
}

#pragma thumb reset

