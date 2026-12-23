#include <nitro/types.h>
#include "libs/DWC/match/dwc_match.h"
#include "libs/DWC/common/dwc_common.h"
#include "libs/GameSpy/serverbrowsing/sb_server.h"
#include "libs/GameSpy/serverbrowsing/sb_serverbrowsing.h"

#pragma thumb on

void DWCi_OnSBServerAdded(void) {
}

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_EvaluateServers(BOOL a0) {
    BOOL changed = FALSE;
    s32 i = 0;
    for (; i < ((s32 (*)(u32))ServerBrowserCount)(F32(0x5e0)); i++) {
        u32 h = ((u32 (*)(u32, s32))ServerBrowserGetServer)(F32(0x5e0), i);
        if (F8(0x15) == 0) {
            BOOL removed;
            u32 key = SBServerGetIntValue((void *)h, data_0210ec44, 0);
            removed = FALSE;
            if (DWCi_NodeInfoList_GetByProfileId(key) != NULL) {
                ((void (*)(u32, u32))ServerBrowserRemoveServer)(F32(0x5e0), h);
                i--;
                removed = TRUE;
            }
            if (removed) {
                continue;
            }
        }
        if (F32(0x780) != 0) {
            s32 n = ((s32(*)(s32, u32))F32(0x780))(i, F32(0x784));
            if (n > 0) {
                if (n > 0x7fffff) {
                    n = 0x7fffff;
                }
                SBServerAddIntKeyValue((void *)h, data_0210ed5c, DWCi_GetMathRand32(0x100) | (n << 8));
            } else {
                ((void (*)(u32, u32))ServerBrowserRemoveServer)(F32(0x5e0), h);
                i--;
                changed = TRUE;
            }
        } else {
            SBServerAddIntKeyValue((void *)h, data_0210ed5c, DWCi_GetMathRand32(0x80));
        }
    }
    if (a0 && ((s32 (*)(u32))ServerBrowserCount)(F32(0x5e0)) != 0) {
        ServerBrowserSort((UnkStruct_020b327c *)F32(0x5e0), 0, data_0210ed5c, 0);
    }
    if (changed && ((s32 (*)(u32))ServerBrowserCount)(F32(0x5e0)) == 0) {
        return FALSE;
    }
    return TRUE;
}

void DWCi_RandomizeServers(void) {
    u32 acc[6];
    s32 max = 0;
    s32 sum = 0;
    s32 i;
    u32 rnd;
    if (((s32 (*)(u32))ServerBrowserCount)(F32(0x5e0)) > 1) {
        for (i = 0; i < ((s32 (*)(u32))ServerBrowserCount)(F32(0x5e0)); i++) {
            s32 v = SBServerGetIntValue((void *)((u32 (*)(u32, s32))ServerBrowserGetServer)(F32(0x5e0), i), data_0210ed5c, -1);
            if (v > max) {
                max = v;
            }
            sum += kServerWeights_dwc_match[i];
        }
        rnd = DWCi_GetMathRand32(100);
        for (i = 0; i < ((s32 (*)(u32))ServerBrowserCount)(F32(0x5e0)); i++) {
            if (i == ((s32 (*)(u32))ServerBrowserCount)(F32(0x5e0)) - 1) {
                break;
            }
            acc[i] = (i > 0 ? acc[i - 1] : 0) + kServerWeights_dwc_match[i] * 100 / sum;
            if (rnd < acc[i]) {
                break;
            }
        }
        if (max < 0x7fffffff) {
            max++;
        }
        SBServerAddIntKeyValue((void *)((u32 (*)(u32, s32))ServerBrowserGetServer)(F32(0x5e0), i), data_0210ed5c, max);
        ServerBrowserSort((UnkStruct_020b327c *)F32(0x5e0), 0, data_0210ed5c, 0);
    }
}

#pragma thumb reset

