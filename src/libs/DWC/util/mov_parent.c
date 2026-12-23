#include <nitro/types.h>
#include "libs/DWC/util/mov_parent.h"
#include "libs/DWC/bm/dwc_backup.h"
#include "libs/DWC/util/mov_mbp.h"
#include "libs/DWC/util/mov_wh.h"
#include "libs/DWC/util/util_config.h"
#include "libs/NitroSDK/mb/mb_parent.h"
#include "libs/NitroSDK/mb/mb_wm.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroSDK/wm/wm_sync.h"

typedef struct UnkEnt_0208c220 UnkEnt_0208c220;
typedef struct UnkWork63_02120388 UnkWork63_02120388;
typedef struct UnkWork_0208c220 UnkWork_0208c220;

struct UnkWork63_02120388 {
    u8 pad0[0x100];
    u8 f100[2][0x44];   /* 0x100 */
    u8 pad188[0x200 - 0x188];
    u16 f200;           /* 0x200 */
    u16 f202;
    u32 f204;           /* 0x204 */
    u32 f208[2];        /* 0x208 */
    u8 pad210[0x648 - 0x210];
    u16 f648;           /* 0x648 */
    u16 f64a;           /* 0x64a */
    u8 f64c[0xa50 - 0x64c];
    u8 fa50[0x40];      /* 0xa50 */
    u8 fa90;            /* 0xa90 */
    u8 fa91;            /* 0xa91 */
    u8 fa92;            /* 0xa92 */
    u8 fa93;            /* 0xa93 */
    u8 pada94[4];
    u32 fa98;           /* 0xa98 */
    u32 fa9c;           /* 0xa9c */
    u8 padaa0[4];
    void *faa4;         /* 0xaa4 */
    u8 padaa8[4];
    u8 faac;            /* 0xaac */
    u8 padaad[3];
    u8 *fab0;           /* 0xab0 */
    u32 fab4[5];        /* 0xab4 */
    u32 fac8;           /* 0xac8 */
    u8 facc;            /* 0xacc */
    u8 padacd[0xb00 - 0xacd];
    u8 fb00[1];         /* 0xb00 */
};

struct UnkEnt_0208c220 {
    u16 f0;
    u8 pad2[0x42];
};

struct UnkWork_0208c220 {
    u8 pad0[0x100];
    UnkEnt_0208c220 ents[3];
    u8 pad1cc[0x200 - 0x1cc];
    u16 f200;
    u16 f202;
    u8 pad204[4];
    u32 f208[16];
    u8 pad248[0xa93 - 0x248];
    u8 fa93;
    u32 fa94;
};

#pragma thumb on

void DWCi_MOV_ParentInit(UnkWork_02120388_DWCi_MOV_ParentInit *work, const UnkParam_0208b8c8 *param) {
    sWork_mov_parent = (UnkWork_02120388_DWCi_MOV_ParentUpdateDataSharing *)work;
    DWCi_MOV_MBP_SetWork((s32)work->fb00);
    sWork_mov_parent->f648 = 0;
    sWork_mov_parent->f64a = 0;
    sWork_mov_parent->fa90 = 1;
    sWork_mov_parent->fa91 = 1;
    sWork_mov_parent->fa9c = 0;
    DWCi_MOV_ParentClearBuffers();
    sWork_mov_parent->fab4[0] = param->v[0];
    sWork_mov_parent->fab4[1] = param->v[1];
    sWork_mov_parent->fab4[2] = param->v[2];
    sWork_mov_parent->fab4[3] = param->v[3];
    sWork_mov_parent->fab4[4] = param->v[4];
    sWork_mov_parent->fab4[5] = param->v[5];
    sWork_mov_parent->fa92 = param->b18;
    sWork_mov_parent->facc = 2;
    OS_GetTick();
    DWCi_BACKUPlRead((s32)sWork_mov_parent->f64c);
    OS_GetTick();
    sWork_mov_parent->faa4 = (void *)DWCUtilConfig_GetData();
}

#pragma thumb reset

/* work area pointed to by sWork_mov_parent (set by DWCi_MOV_ParentInit) */

#pragma thumb on

BOOL DWCi_MOV_ParentRequestEnd(void) {
    u8 st = sWork_mov_parent->fa90;
    if (st == 1 || st == 0x14 || st == 0x17 || st == 0x1a || st == 0x1d) {
        sWork_mov_parent->fa90 = 0x22;
        sWork_mov_parent->faac = 0;
        return TRUE;
    }
    if (st == 4 || st == 5 || st == 6 || st == 0xd) {
        if (st == 4 && sWork_mov_parent->fa98 < 6) {
            return FALSE;
        }
        MB_EndToIdle();
        sWork_mov_parent->fa90 = 0x10;
        sWork_mov_parent->faac = 2;
        return TRUE;
    }
    if (st == 9 || st == 10) {
        sWork_mov_parent->fa90 = 0x20;
        return TRUE;
    }
    if (st == 0xc) {
        sWork_mov_parent->fa90 = 0x22;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

/* work area pointed to by sWork_mov_parent (set by DWCi_MOV_ParentInit) */

#pragma thumb on

void DWCi_MOV_ParentResetSession(void) {
    DWCi_MOV_WH_SetGgid(sWork_mov_parent->fac8);
    sWork_mov_parent->fa90 = 1;
    sWork_mov_parent->f648 = WM_GetNextTgid();
    MI_CpuCopy8(sWork_mov_parent->faa4, sWork_mov_parent->fa50, 0x40);
    sWork_mov_parent->fa93 = 0;
    sWork_mov_parent->f204 = 0;
    sWork_mov_parent->f648++;
}

#pragma thumb reset

/* work area pointed to by sWork_mov_parent (set by DWCi_MOV_ParentInit) */

#pragma thumb on

BOOL DWCi_MOV_ParentStart(void) {
    switch (sWork_mov_parent->fa90) {
    case 1:
    case 0x1a:
    case 0x1d:
        DWCi_MOV_ParentResetSession();
        DWCi_MOV_WH_Initialize();
        sWork_mov_parent->fa90 = 2;
        return TRUE;
    }
    return FALSE;
}

s32 DWCi_MOV_ParentAcceptChild(void) {
    s32 t0 = *(u32 *)((u8 *)&sWork_mov_parent);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_mov_parent) + 0xa90) == 5) {
        *(u8 *)((u8 *)t0 + 0xa90) = 6;
        ((s32 (*)())DWCi_MOV_MBP_StartDownloadAll)(0xa90, 6, t0);
        return 1;
    }
    return 0;
}

#pragma thumb reset

/* work area pointed to by sWork_mov_parent (layout compatible with include/w30/work.h) */

#pragma thumb on
void DWCi_MOV_ParentUpdate(void)
{
    u32 n;
    switch (sWork_mov_parent->fa90) {
    case 0:
        break;
    case 1:
        if (sWork_mov_parent->faac == 1) {
            sWork_mov_parent->faac = 0;
            DWCi_MOV_ParentStart();
        } else if (sWork_mov_parent->faac == 2) {
            sWork_mov_parent->faac = 0;
            sWork_mov_parent->fa90 = 0x22;
        }
        break;
    case 2:
        DWCi_MOV_ParentUpdateMeasureChannel();
        break;
    case 3:
        DWCi_MOV_ParentStartMultiboot();
        sWork_mov_parent->fa90 = 4;
        break;
    case 4:
        sWork_mov_parent->fa98++;
        DWCi_MOV_ParentUpdateMultiboot();
        break;
    case 5:
    case 6:
        DWCi_MOV_ParentUpdateMultiboot();
        break;
    case 7:
        DWCi_MOV_ParentPrepareDataSharing();
        break;
    case 8:
    case 9:
    case 10:
        DWCi_MOV_ParentUpdateDataSharing();
        break;
    case 11:
        DWCi_MOV_ParentSetCompleted();
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    case 16:
        sWork_mov_parent->fa9c = 0;
        sWork_mov_parent->fa90 = 0x11;
        break;
    case 17:
        if (sWork_mov_parent->fa9c++ > 0x1e) {
            DWCi_MOV_ParentEndWireless();
        }
        break;
    case 18:
        MB_EndToIdle();
        sWork_mov_parent->fa9c = 0;
        sWork_mov_parent->fa90 = 0x16;
        break;
    case 19:
        if (sWork_mov_parent->fa9c++ > 0x1e && DWCi_MOV_WH_GetSystemState() == TRUE) {
            DWCi_MOV_WH_End();
            sWork_mov_parent->fa90 = 0x14;
        }
        break;
    case 20:
        break;
    case 21:
        DWCi_MOV_WH_Finalize();
        sWork_mov_parent->fa9c = 0;
        sWork_mov_parent->fa90 = 0x16;
        break;
    case 22:
        if (sWork_mov_parent->fa9c++ > 0x1e && DWCi_MOV_WH_GetSystemState() == TRUE) {
            DWCi_MOV_WH_End();
            sWork_mov_parent->fa90 = 0x17;
        }
        break;
    case 23:
        break;
    case 24:
        DWCi_MOV_WH_Finalize();
        sWork_mov_parent->fa9c = 0;
        sWork_mov_parent->fa90 = 0x19;
        break;
    case 25:
        if (sWork_mov_parent->fa9c++ > 0x1e && DWCi_MOV_WH_GetSystemState() == TRUE) {
            DWCi_MOV_WH_End();
            sWork_mov_parent->fa90 = 0x1a;
        }
        break;
    case 26:
        break;
    case 27:
        DWCi_MOV_WH_Finalize();
        sWork_mov_parent->fa9c = 0;
        sWork_mov_parent->fa90 = 0x1c;
        break;
    case 28:
        if (sWork_mov_parent->fa9c++ > 0x1e) {
            if (DWCi_MOV_WH_GetSystemState() == TRUE) {
                DWCi_MOV_WH_End();
                sWork_mov_parent->fa90 = 0x1d;
            } else {
                n = sWork_mov_parent->fa9c;
                if (n % 0x1e == 1 && n > 0x37) {
                    DWCi_MOV_WH_Finalize();
                }
            }
        }
        break;
    case 29:
        break;
    case 31:
        break;
    case 32:
        DWCi_MOV_WH_Finalize();
        sWork_mov_parent->fa9c = 0;
        sWork_mov_parent->fa90 = 0x21;
        break;
    case 33:
        if (sWork_mov_parent->fa9c++ > 0x1e && DWCi_MOV_WH_GetSystemState() == TRUE) {
            DWCi_MOV_WH_End();
            sWork_mov_parent->fa90 = 0x22;
        }
        break;
    case 34:
        break;
    case 30:
        DWCi_MOV_WH_Finalize();
        break;
    }
}

void DWCi_MOV_ParentGetState(u8 *p0, u8 *p1) {
    *(u8 *)p0 = *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_mov_parent) + 0xa90);
    s32 v0 = *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_mov_parent) + 0xa91);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_mov_parent) + 0xa90) != *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_mov_parent) + 0xa91)) {
        v0 = 1;
    } else {
        v0 = 0;
    }
    *(u8 *)p1 = v0;
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_mov_parent) + 0xa91) = *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_mov_parent) + 0xa90);
}

void DWCi_MOV_ParentGetChildUser(void) {
    MB_CommGetChildUser(1);
}

#pragma thumb reset

/* work area pointed to by sWork_mov_parent (set by DWCi_MOV_ParentInit) */

#pragma thumb on

void DWCi_MOV_ParentUpdateMeasureChannel(void) {
    switch (DWCi_MOV_WH_GetSystemState()) {
    case 1:
        DWCi_MOV_WH_StartMeasureChannel();
        break;
    case 7:
        sWork_mov_parent->f64a = DWCi_MOV_WH_GetMeasureChannel();
        sWork_mov_parent->fa98 = 0;
        sWork_mov_parent->fa90 = 3;
        break;
    case 0:
        sWork_mov_parent->fa98 = 0;
        sWork_mov_parent->fa90 = 3;
        break;
    case 9:
        DWCi_MOV_WH_Reset();
        break;
    case 3:
        break;
    case 2:
    case 4:
    case 5:
    case 6:
    case 8:
    default:
        OS_Terminate();
        break;
    }
}

void DWCi_MOV_ParentStartMultiboot(void) {
    ((s32 (*)())DWCi_MOV_MBP_Init)(*(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_mov_parent) + 0xac8), *(u16 *)((u8 *)*(u32 *)((u8 *)&sWork_mov_parent) + 0x648), *(u32 *)((u8 *)&sWork_mov_parent));
}

#pragma thumb reset

/* work area pointed to by sWork_mov_parent (set by DWCi_MOV_ParentInit) */

#pragma thumb on

void DWCi_MOV_ParentUpdateMultiboot(void) {
    switch (DWCi_MOV_MBP_GetState()) {
    case 1:
        DWCi_MOV_MBP_Start((s32)sWork_mov_parent->fab4, sWork_mov_parent->f64a);
        return;
    case 2:
        if (DWCi_MOV_MBP_GetChildBmp(2)) {
            sWork_mov_parent->fa90 = 5;
            return;
        }
        if (DWCi_MOV_MBP_GetChildBmp(3) || DWCi_MOV_MBP_GetChildBmp(4)) {
            sWork_mov_parent->fa90 = 6;
            return;
        }
        if (sWork_mov_parent->fa90 == 5 && !DWCi_MOV_MBP_GetChildBmp(2)) {
            sWork_mov_parent->fa90 = 13;
        }
        return;
    case 3:
        if (DWCi_MOV_MBP_IsBootableAll()) {
            DWCi_MOV_MBP_StartRebootAll();
            return;
        }
        if ((u8)(sWork_mov_parent->fa90 + 250) <= 1 && !DWCi_MOV_MBP_GetChildBmp(3)) {
            sWork_mov_parent->fa90 = 18;
        }
        return;
    case 5:
        sWork_mov_parent->fa90 = 7;
        return;
    case 7:
        DWCi_MOV_MBP_Cancel();
        sWork_mov_parent->fa90 = 1;
        return;
    case 0:
        switch (DWCi_MOV_WH_GetSystemState()) {
        case 1:
            DWCi_MOV_WH_End();
            return;
        case 0:
            sWork_mov_parent->fa90 = 0x1f;
            return;
        case 3:
            return;
        default:
            sWork_mov_parent->fa90 = 0x1f;
            return;
        }
    }
}

void DWCi_MOV_ParentPrepareDataSharing(void) {
    DWCi_MOV_ParentClearBuffers();
    DWCi_MOV_WH_SetJudgeAcceptFunc((u32)DWCi_MOV_ParentJudgeAcceptChild);
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_mov_parent) + 0xa90) = 8;
}

#pragma thumb reset

/* work area pointed to by sWork_mov_parent (set by DWCi_MOV_ParentInit) */

#pragma thumb on

#define W sWork_mov_parent
#define F200(w) (*(u16 *)((u8 *)(w) + 0x200))

void DWCi_MOV_ParentUpdateDataSharing(void) {
    switch (DWCi_MOV_WH_GetSystemState()) {
    case 1:
        DWCi_MOV_WH_ParentConnect(4, (u16)(W->f648 + 1), W->f64a);
        return;
    case 4:
    case 5:
    case 6:
        DWCi_MOV_ParentExchangeData(0, F200(W), (u8 *)W->faa4 + (F200(W) % 16) * 64);
        DWCi_MOV_ParentProcessReceivedData();
        if (W->fa90 == 0x1b) {
            return;
        }
        if (W->f204 > 0x1e0) {
            W->fa90 = 0x1b;
            return;
        }
        if (DWCi_MOV_ParentGetChildCommand() == 0x10 || DWCi_MOV_ParentGetChildCommand() == 0x20) {
            DWCi_MOV_ParentGetChildCommand();
            W->fa90 = 10;
        } else if (DWCi_MOV_ParentGetChildCommand() == 0x40) {
            W->fa90 = 11;
        } else if (DWCi_MOV_ParentGetChildCommand() == 0xff) {
            W->fa90 = 0x1b;
        } else if (DWCi_MOV_ParentGetChildCommand() == 0x50) {
            W->fa90 = 0x15;
        } else if (DWCi_MOV_ParentGetChildCommand() == 0x60) {
            W->fa90 = 0x18;
        } else if (DWCi_MOV_ParentGetChildCommand() == 0x70) {
            W->fa90 = 0x1b;
        } else if (DWCi_MOV_ParentGetChildCommand() == 0) {
            W->fa90 = 8;
        } else if (DWCi_MOV_ParentGetChildCommand() == 0xbd) {
            W->fa90 = 9;
        } else {
            W->fa90 = 0x1f;
        }
        return;
    }
}

void DWCi_MOV_ParentSetCompleted(void) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_mov_parent) + 0xa90) = 0xc;
}

s32 DWCi_MOV_ParentEndWireless(void) {
    s32 t0 = DWCi_MOV_WH_GetSystemState();
    if (t0 == 1) {
        DWCi_MOV_WH_End();
        *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_mov_parent) + 0xa90) = 1;
        return 1;
    }
    return 0;
}

s32 DWCi_MOV_ParentJudgeAcceptChild(s32 p0) {
    s32 t0 = DWCi_MOV_MBP_GetPlayerNo(((u8 *)p0 + 0xa));
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = (s32)DWCi_MOV_MBP_GetChildInfo(t0);
    *(u32 *)((u8 *)(*(u32 *)((u8 *)&sWork_mov_parent) + ((t0 - 0x1) << 2)) + 0xaa0) = t1;
    return 1;
}

void DWCi_MOV_ParentClearBuffers(void) {
    MI_CpuFill8((void *)(*(u32 *)((u8 *)&sWork_mov_parent) + 0x100), 0, 0x100);
    MI_CpuFill8((void *)*(u32 *)((u8 *)&sWork_mov_parent), 0, 0x100);
    *(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_mov_parent) + 0xab0) = *(u32 *)((u8 *)&sWork_mov_parent);
}

#pragma thumb reset

/* work area pointed to by sWork_mov_parent (layout compatible with include/w30/work.h) */

#pragma thumb on

void DWCi_MOV_ParentExchangeData(u16 a, u16 b, void *src) {
    u16 i;
    if ((*(UnkWork63_02120388 * *)&sWork_mov_parent)->fa93 == 1) {
        *(u16 *)(*(UnkWork63_02120388 * *)&sWork_mov_parent)->fab0 = a;
        ((u16 *)(*(UnkWork63_02120388 * *)&sWork_mov_parent)->fab0)[1] = b;
        MI_CpuCopy8(src, (*(UnkWork63_02120388 * *)&sWork_mov_parent)->fab0 + 4, 0x40);
    } else {
        (*(UnkWork63_02120388 * *)&sWork_mov_parent)->f204++;
        *(u16 *)(*(UnkWork63_02120388 * *)&sWork_mov_parent)->fab0 = 0xbc;
        (*(UnkWork63_02120388 * *)&sWork_mov_parent)->fab0[4] = (*(UnkWork63_02120388 * *)&sWork_mov_parent)->fa92;
    }
    if (DWCi_MOV_WH_GetSystemState() == 5) {
        if (!DWCi_MOV_WH_StepDataSharing((*(UnkWork63_02120388 * *)&sWork_mov_parent))) {
            (*(UnkWork63_02120388 * *)&sWork_mov_parent)->f204 += 4;
            return;
        }
        if ((*(UnkWork63_02120388 * *)&sWork_mov_parent)->fa93 == 0) {
            (*(UnkWork63_02120388 * *)&sWork_mov_parent)->f204++;
        } else {
            (*(UnkWork63_02120388 * *)&sWork_mov_parent)->f204 = 0;
            if (DWCi_MOV_WH_GetBitmap() != 3) {
                (*(UnkWork63_02120388 * *)&sWork_mov_parent)->fa90 = 0x1b;
                return;
            }
        }
        for (i = 0; i < 2; i++) {
            void *p = ((void * (*)(u16))DWCi_MOV_WH_GetSharedDataAdr)(i);
            if (p) {
                MI_CpuCopy8(p, (*(UnkWork63_02120388 * *)&sWork_mov_parent)->f100[i], 0x44);
                (*(UnkWork63_02120388 * *)&sWork_mov_parent)->f208[i] = 1;
            } else {
                (*(UnkWork63_02120388 * *)&sWork_mov_parent)->f208[i] = 0;
            }
        }
    }
}

void DWCi_MOV_ParentProcessReceivedData(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if ((*(UnkWork_0208c220 * *)&sWork_mov_parent)->f208[i] != 0) {
            UnkEnt_0208c220 *e = &(*(UnkWork_0208c220 * *)&sWork_mov_parent)->ents[i];
            if (i == 1) {
                if ((*(UnkWork_0208c220 * *)&sWork_mov_parent)->fa93 == 1) {
                    if (e->f0 != 0x10) {
                        return;
                    }
                    (*(UnkWork_0208c220 * *)&sWork_mov_parent)->fa94++;
                    if (!((*(UnkWork_0208c220 * *)&sWork_mov_parent)->fa94 & 1)) {
                        (*(UnkWork_0208c220 * *)&sWork_mov_parent)->f200++;
                        if ((*(UnkWork_0208c220 * *)&sWork_mov_parent)->f200 >= 0x24) {
                            (*(UnkWork_0208c220 * *)&sWork_mov_parent)->f200 = 0;
                        }
                    }
                } else {
                    (*(UnkWork_0208c220 * *)&sWork_mov_parent)->f202 = 0xbc;
                    if (e->f0 == 0xbd) {
                        (*(UnkWork_0208c220 * *)&sWork_mov_parent)->fa93 = 1;
                        (*(UnkWork_0208c220 * *)&sWork_mov_parent)->f200 = 0;
                        (*(UnkWork_0208c220 * *)&sWork_mov_parent)->fa94 = 0;
                    }
                }
            }
        }
    }
}

s32 DWCi_MOV_ParentGetChildCommand(void) {
    return *(u16 *)((u8 *)*(u32 *)((u8 *)&sWork_mov_parent) + 0x144);
}

#pragma thumb reset

