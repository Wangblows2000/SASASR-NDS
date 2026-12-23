#include <nitro/types.h>

typedef struct {
    u8 f0[0x20];
    u8 f20[0x20];
    u32 f40;
    u16 f44;
    u8 f46[10];
} UnkOut_0206fe40;

typedef struct {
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
} UnkEnt_0206fe40;

typedef struct {
    UnkOut_0206fe40 *out;
    u64 tick;
    UnkEnt_0206fe40 ent[16];
    s32 best;
} UnkWork_0206fe40;

typedef struct {
    UnkWork_0206fe40 *w;
    void *f4;
    s32 state;
} UnkCtx_0206fe40;

extern UnkCtx_0206fe40 sSpotScan_ac_spotscan;
s32 WDS_Initialize(void *w, void (*cb)(void), void *arg);
s32 WDS_StartScan(void (*cb)(void));
s32 WDS_EndScan(void (*cb)(void));
s32 WDS_End(void (*cb)(void));
s32 WDS_GetApInfoAll(UnkEnt_0206fe40 *e);
BOOL DWCi_SpotScan_IsPrintable(u8 *p);
u64 OS_GetTick(void);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void DWCi_SpotScan_OnInitialized(void);
void DWCi_SpotScan_OnScanned(void);
void DWCi_SpotScan_OnScanEnded(void);
void DWCi_SpotScan_OnEnded(void);
void DWCi_SpotScan_OnFailed(void);

#pragma thumb on
s32 DWCi_SpotScan_Process(void) {
    s32 ret;
    if (sSpotScan_ac_spotscan.f4 == NULL || sSpotScan_ac_spotscan.w == NULL) {
        return 3;
    }
    ret = 1;
    switch (sSpotScan_ac_spotscan.state) {
    case 0:
        sSpotScan_ac_spotscan.state = 1;
        if (WDS_Initialize(sSpotScan_ac_spotscan.f4, DWCi_SpotScan_OnInitialized, NULL) != 0) {
            sSpotScan_ac_spotscan.state = 11;
        }
        break;
    case 2:
        sSpotScan_ac_spotscan.state = 3;
        if (WDS_StartScan(DWCi_SpotScan_OnScanned) == 0) {
            if (sSpotScan_ac_spotscan.w->tick == 0) {
                sSpotScan_ac_spotscan.w->tick = OS_GetTick();
            }
        } else {
            sSpotScan_ac_spotscan.state = 10;
        }
        break;
    case 4:
        if (((OS_GetTick() - sSpotScan_ac_spotscan.w->tick) * 64) / 0x82ea < 3000) {
            sSpotScan_ac_spotscan.state = 2;
        } else {
            sSpotScan_ac_spotscan.state = 5;
        }
        break;
    case 5:
        sSpotScan_ac_spotscan.state = 6;
        if (WDS_EndScan(DWCi_SpotScan_OnScanEnded) != 0) {
            sSpotScan_ac_spotscan.state = 10;
        }
        break;
    case 7: {
        s32 i;
        u16 best;
        if (WDS_GetApInfoAll(sSpotScan_ac_spotscan.w->ent) != 0) {
            sSpotScan_ac_spotscan.state = 10;
        }
        i = 0;
        sSpotScan_ac_spotscan.w->best = -1;
        best = 0;
        for (; i < 16; i++) {
            if (sSpotScan_ac_spotscan.w->ent[i].f0 != 0 && (sSpotScan_ac_spotscan.w->ent[i].f6c & 2) && sSpotScan_ac_spotscan.w->ent[i].f6b <= 3 &&
                DWCi_SpotScan_IsPrintable(sSpotScan_ac_spotscan.w->ent[i].f26)) {
                if (sSpotScan_ac_spotscan.w->ent[i].f4 >= best) {
                    sSpotScan_ac_spotscan.w->best = i;
                    best = sSpotScan_ac_spotscan.w->ent[i].f4;
                }
            }
        }
        sSpotScan_ac_spotscan.state = 8;
        if (WDS_End(DWCi_SpotScan_OnEnded) != 0) {
            sSpotScan_ac_spotscan.state = 11;
        }
        break;
    }
    case 9:
        if (sSpotScan_ac_spotscan.w->best >= 0) {
            MI_CpuCopy8(sSpotScan_ac_spotscan.w->ent[sSpotScan_ac_spotscan.w->best].f6, sSpotScan_ac_spotscan.w->out->f0, 0x20);
            MI_CpuCopy8(sSpotScan_ac_spotscan.w->ent[sSpotScan_ac_spotscan.w->best].f4a, sSpotScan_ac_spotscan.w->out->f20, 0x20);
            sSpotScan_ac_spotscan.w->out->f40 = sSpotScan_ac_spotscan.w->ent[sSpotScan_ac_spotscan.w->best].f6b;
            sSpotScan_ac_spotscan.w->out->f44 = sSpotScan_ac_spotscan.w->ent[sSpotScan_ac_spotscan.w->best].f72;
            MI_CpuCopy8(sSpotScan_ac_spotscan.w->ent[sSpotScan_ac_spotscan.w->best].f26, sSpotScan_ac_spotscan.w->out->f46, 10);
            ret = 2;
        } else {
            sSpotScan_ac_spotscan.state = 11;
        }
        break;
    case 10:
        sSpotScan_ac_spotscan.state = 8;
        if (WDS_End(DWCi_SpotScan_OnFailed) != 0) {
            sSpotScan_ac_spotscan.state = 11;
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
#pragma thumb reset
