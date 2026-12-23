#include <nitro/types.h>
#include "libs/DWC/ac/ac_spotscan.h"
#include "libs/DWC/base/dwc_connectinet.h"
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/DWC/wds/wds.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"

typedef struct UnkCtx_0206fe40 UnkCtx_0206fe40;
typedef struct UnkEnt_0206fe40 UnkEnt_0206fe40;
typedef struct UnkWork_0206fe40 UnkWork_0206fe40;

struct UnkEnt_0206fe40 {
    u32 f0;
    u16 f4;
    u8 f6[0x20];
    u8 f26[0x24];
    u8 f4a[0x21];
    u8 f6b;
    u8 f6c;
    u8 pad6d[5];
    u16 f72;
    u8 pad74[4];
};

struct UnkWork_0206fe40 {
    SpotAp *out;
    u64 tick;
    UnkEnt_0206fe40 ent[16];
    s32 best;
};

struct UnkCtx_0206fe40 {
    UnkWork_0206fe40 *w;
    void *f4;
    s32 state;
};

#pragma thumb on

s32 DWCi_SpotScan_Start(s32 p0) {
    s32 t0 = WDS_GetWorkAreaSize();
    s32 t1 = ((s32 (*)())DWC_Alloc)(1, t0);
    *(u32 *)((u8 *)((u8 *)&sSpotScan_ac_spotscan) + 0x4) = t1;
    s32 t2 = ((s32 (*)())DWC_Alloc)(1, 0x790);
    *(u32 *)((u8 *)&sSpotScan_ac_spotscan) = t2;
    MI_CpuFill8((void *)t2, 0, 0x790);
    *(u32 *)*(u32 *)((u8 *)&sSpotScan_ac_spotscan) = p0;
    *(u32 *)((u8 *)((u8 *)&sSpotScan_ac_spotscan) + 0x8) = 0;
    return 1;
}

s32 DWCi_SpotScan_Process(void) {
    s32 ret;
    if ((*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).f4 == NULL || (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w == NULL) {
        return 3;
    }
    ret = 1;
    switch ((*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).state) {
    case 0:
        (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).state = 1;
        if (WDS_Initialize((*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).f4, DWCi_SpotScan_OnInitialized, NULL) != 0) {
            (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).state = 11;
        }
        break;
    case 2:
        (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).state = 3;
        if (WDS_StartScan(DWCi_SpotScan_OnScanned) == 0) {
            if ((*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->tick == 0) {
                (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->tick = OS_GetTick();
            }
        } else {
            (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).state = 10;
        }
        break;
    case 4:
        if (((OS_GetTick() - (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->tick) * 64) / 0x82ea < 3000) {
            (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).state = 2;
        } else {
            (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).state = 5;
        }
        break;
    case 5:
        (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).state = 6;
        if (WDS_EndScan((s32)DWCi_SpotScan_OnScanEnded) != 0) {
            (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).state = 10;
        }
        break;
    case 7: {
        s32 i;
        u16 best;
        if (WDS_GetApInfoAll((UnkOut_0206e170 *)(*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->ent) != 0) {
            (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).state = 10;
        }
        i = 0;
        (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->best = -1;
        best = 0;
        for (; i < 16; i++) {
            if ((*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->ent[i].f0 != 0 && ((*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->ent[i].f6c & 2) && (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->ent[i].f6b <= 3 &&
                DWCi_SpotScan_IsPrintable((*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->ent[i].f26)) {
                if ((*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->ent[i].f4 >= best) {
                    (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->best = i;
                    best = (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->ent[i].f4;
                }
            }
        }
        (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).state = 8;
        if (WDS_End((s32)DWCi_SpotScan_OnEnded) != 0) {
            (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).state = 11;
        }
        break;
    }
    case 9:
        if ((*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->best >= 0) {
            MI_CpuCopy8((*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->ent[(*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->best].f6, (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->out->ssid, 0x20);
            MI_CpuCopy8((*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->ent[(*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->best].f4a, (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->out->wepKey, 0x20);
            (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->out->wepMode = (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->ent[(*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->best].f6b;
            (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->out->unk_44 = (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->ent[(*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->best].f72;
            MI_CpuCopy8((*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->ent[(*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->best].f26, (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).w->out->spotInfo, 10);
            ret = 2;
        } else {
            (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).state = 11;
        }
        break;
    case 10:
        (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).state = 8;
        if (WDS_End((s32)DWCi_SpotScan_OnFailed) != 0) {
            (*(UnkCtx_0206fe40 *)&sSpotScan_ac_spotscan).state = 11;
        }
        break;
    case 11:
        ret = 3;
        break;
    case 1:
    case 3:
    case 6:
    case 8:
        break;
    }
    return ret;
}

void DWCi_SpotScan_Abort(void) {
    if (*(u32 *)((u8 *)((u8 *)&sSpotScan_ac_spotscan) + 0x8) == 4) {
        *(u32 *)((u8 *)((u8 *)&sSpotScan_ac_spotscan) + 0x8) = 5;
    }
}

void DWCi_SpotScan_Free(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sSpotScan_ac_spotscan) + 0x4);
    if (t0 != 0) {
        ((s32 (*)())DWC_Free)(1, t0, 0);
        *(u32 *)((u8 *)((u8 *)&sSpotScan_ac_spotscan) + 0x4) = 0;
    }
    s32 t1 = *(u32 *)((u8 *)&sSpotScan_ac_spotscan);
    if (t1 != 0) {
        ((s32 (*)())DWC_Free)(1, t1, 0);
        *(u32 *)((u8 *)&sSpotScan_ac_spotscan) = 0;
    }
}

BOOL DWCi_SpotScan_IsPrintable(const u8 *s) {
    s32 i;
    for (i = 0; i < 10; i++) {
        if (s[i] < 0x20 || s[i] > 0x7e) {
            return FALSE;
        }
    }
    return TRUE;
}

void DWCi_SpotScan_OnInitialized(void) {
    *(u32 *)((u8 *)((u8 *)&sSpotScan_ac_spotscan) + 0x8) = 2;
}

void DWCi_SpotScan_OnScanned(void) {
    *(u32 *)((u8 *)((u8 *)&sSpotScan_ac_spotscan) + 0x8) = 4;
}

void DWCi_SpotScan_OnScanEnded(void) {
    *(u32 *)((u8 *)((u8 *)&sSpotScan_ac_spotscan) + 0x8) = 7;
}

void DWCi_SpotScan_OnEnded(void) {
    *(u32 *)((u8 *)((u8 *)&sSpotScan_ac_spotscan) + 0x8) = 9;
}

void DWCi_SpotScan_OnFailed(void) {
    *(u32 *)((u8 *)((u8 *)&sSpotScan_ac_spotscan) + 0x8) = 0xb;
}

#pragma thumb reset

