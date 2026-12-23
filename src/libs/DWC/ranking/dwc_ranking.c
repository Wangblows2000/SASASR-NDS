#include <nitro/types.h>
#include "libs/DWC/ranking/dwc_ranking.h"
#include "libs/DWC/auth/dwc_auth.h"
#include "libs/DWC/base/dwc_account.h"
#include "libs/DWC/base/dwc_error.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/DWC/ranking/dwc_ranksession.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"

typedef struct UnkInfo_0208f26c UnkInfo_0208f26c;
typedef struct UnkStruct_02120414_DWC_RnkGetScoreAsync UnkStruct_02120414_DWC_RnkGetScoreAsync;
typedef struct UnkStruct_02120414_DWC_RnkInitialize UnkStruct_02120414_DWC_RnkInitialize;
typedef struct UnkStruct_02120414_DWC_RnkPutScoreAsync UnkStruct_02120414_DWC_RnkPutScoreAsync;

struct UnkStruct_02120414_DWC_RnkGetScoreAsync {
    s32 state;
    u32 f4;
};

struct UnkStruct_02120414_DWC_RnkInitialize {
    s32 state;
    u32 unk4;
};

struct UnkStruct_02120414_DWC_RnkPutScoreAsync {
    s32 state;
    u32 unk4;
};

struct UnkInfo_0208f26c {
    u32 size;
    u32 type;
    u8 *data;
};

#pragma thumb on

s32 DWCi_RnkGetResponse(DWCRnkResponse *out) {
    u32 n;
    u32 *p;
    if (DWCi_IsError()) {
        return 1;
    }
    if (sWork_dwc_ranking != 4) {
        return 0x11;
    }
    p = ((u32 * (*)(u32 *))DWCi_RankingSessionGetResponse)(&n);
    if (n == 0) {
        return 0x12;
    }
    out->size = n;
    out->mode = *p;
    out->data = p + 1;
    return 0;
}

s32 DWC_RnkInitialize(u32 a0, UnkStruct_0208efd8 *a1) {
    if (DWCi_IsError()) {
        return 1;
    }
    if ((*(UnkStruct_02120414_DWC_RnkInitialize *)&sWork_dwc_ranking).state != 0) {
        return 3;
    }
    if (!DWC_CheckUserData((UnkStruct_020751f8 *)a1) || !DWC_CheckHasProfile((u8 *)a1)) {
        return 6;
    }
    (*(UnkStruct_02120414_DWC_RnkInitialize *)&sWork_dwc_ranking).unk4 = a1->unk1C;
    DWCi_RankingSessionInitialize(DWC_Auth_GetServerType() == 1 ? TRUE : FALSE, (u8 *)a0);
    (*(UnkStruct_02120414_DWC_RnkInitialize *)&sWork_dwc_ranking).state = 1;
    return 0;
}

s32 DWC_RnkShutdown(void) {
    DWCi_RankingSessionShutdown();
    *(u32 *)((u8 *)&sWork_dwc_ranking) = 0;
    return 0;
}

s32 DWC_RnkPutScoreAsync(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    if (DWCi_IsError()) {
        return 1;
    }
    if ((*(UnkStruct_02120414_DWC_RnkPutScoreAsync *)&sWork_dwc_ranking).state != 1 && (*(UnkStruct_02120414_DWC_RnkPutScoreAsync *)&sWork_dwc_ranking).state != 4) {
        return 7;
    }
    if (a0 > 1000 || a4 > 764) {
        return 2;
    }
    if (a3 == 0 && a4 != 0) {
        return 2;
    }
    switch (DWCi_RankingSessionPutAsync(a0, (*(UnkStruct_02120414_DWC_RnkPutScoreAsync *)&sWork_dwc_ranking).unk4, a1, a2, (const void *)a3, a4)) {
    case 3:
        return 8;
    case 2:
        return 9;
    }
    (*(UnkStruct_02120414_DWC_RnkPutScoreAsync *)&sWork_dwc_ranking).state = 2;
    DWCi_RnkCheckTimeout(-1);
    return 0;
}

s32 DWC_RnkGetScoreAsync(s32 mode, u32 size, void *p, UnkCfg_0208f0d4 *cfg) {
    s32 r;

    if (DWCi_IsError()) {
        return 1;
    }
    if ((*(UnkStruct_02120414_DWC_RnkGetScoreAsync *)&sWork_dwc_ranking).state != 1 && (*(UnkStruct_02120414_DWC_RnkGetScoreAsync *)&sWork_dwc_ranking).state != 4) {
        return 10;
    }
    if (size > 1000 || cfg == 0) {
        return 2;
    }
    switch (mode) {
    case 0:
        if (cfg->f0 != 8) {
            return 2;
        }
        if (cfg->f4 != 0 && cfg->f4 != 1) {
            return 2;
        }
        break;
    case 1:
        if (cfg->f0 != 12) {
            return 2;
        }
        if (cfg->f4 != 0 && cfg->f4 != 1) {
            return 2;
        }
        if (cfg->f8 > 30 || cfg->f8 == 0) {
            return 2;
        }
        break;
    case 2:
    case 4:
    case 5:
        if (cfg->f0 != 12) {
            return 2;
        }
        if (cfg->f4 != 0 && cfg->f4 != 1) {
            return 2;
        }
        if (cfg->f8 > 30 || cfg->f8 <= 1) {
            return 2;
        }
        break;
    case 3:
        if (cfg->f0 != 0x10c) {
            return 2;
        }
        if (cfg->f4 != 0 && cfg->f4 != 1) {
            return 2;
        }
        if (cfg->f8 > 65 || cfg->f8 <= 1) {
            return 2;
        }
        break;
    }
    r = DWCi_RankingSessionGetAsync(mode, size, (*(UnkStruct_02120414_DWC_RnkGetScoreAsync *)&sWork_dwc_ranking).f4, (u32)p, (const UnkMsg_0208f4dc *)cfg);
    switch (r) {
    case 3:
        return 11;
    case 2:
        return 12;
    }
    (*(UnkStruct_02120414_DWC_RnkGetScoreAsync *)&sWork_dwc_ranking).state = 3;
    DWCi_RnkCheckTimeout(-1);
    return 0;
}

s32 DWC_RnkProcess(void) {
    s32 *st = &sWork_dwc_ranking;
    if (DWCi_IsError()) {
        return 1;
    }
    if (*st == 5) {
        return 0xf;
    }
    if (*st != 2 && *st != 3) {
        return 0xe;
    }
    switch (((s32 (*)(void))DWCi_RankingSessionProcess)()) {
    case 1:
        *st = 6;
        break;
    case 0:
        *st = 6;
        break;
    case 2:
    case 3:
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        if (DWCi_RnkCheckTimeout(30000)) {
            DWCi_RankingSessionCancel();
            *st = 5;
            DWCi_SetError(7, 0xfffe80ea);
            return 0xf;
        }
        break;
    case 8:
        *st = 4;
        break;
    }
    return 0;
}

s32 DWC_RnkResGetRow(DWCRnkData *out, u32 idx) {
    UnkInfo_0208f26c info;
    s32 r;
    DWCRnkData *p;
    u8 *end;
    if (DWCi_IsError()) {
        return 1;
    }
    r = DWCi_RnkGetResponse((DWCRnkResponse *)&info);
    if (r != 0) {
        return r;
    }
    switch (info.type) {
    case 0:
        return 0x10;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    if (out == 0) {
        return 2;
    }
    if (idx >= *(u32 *)info.data) {
        return 2;
    }
    p = (DWCRnkData *)(info.data + 8);
    while (idx--) {
        p = (DWCRnkData *)((u8 *)p + 0x18 + p->size);
    }
    end = (u8 *)p + 0x18 + p->size;
    if (end > info.data + info.size) {
        return 2;
    }
    *out = *p;
    out->userData = (u8 *)p + 0x18;
    return 0;
}

s32 DWC_RnkResGetRowCount(u32 *out) {
    DWCRnkResponse info;
    s32 r;
    if (DWCi_IsError()) {
        return 1;
    }
    r = DWCi_RnkGetResponse(&info);
    if (r != 0) {
        return r;
    }
    if (out == 0) {
        return 2;
    }
    switch (info.mode) {
    case 0:
        return 0x10;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    *out = *info.data;
    return 0;
}

s32 DWC_RnkResGetOrder(u32 *out) {
    DWCRnkResponse info;
    s32 r;
    if (DWCi_IsError()) {
        return 1;
    }
    r = DWCi_RnkGetResponse(&info);
    if (r != 0) {
        return r;
    }
    if (out == 0) {
        return 2;
    }
    if (info.mode != 0) {
        return 0x10;
    }
    *out = *info.data;
    return 0;
}

s32 DWC_RnkResGetTotal(u32 *out) {
    DWCRnkResponse info;
    s32 r;
    u32 v;
    if (DWCi_IsError()) {
        return 1;
    }
    r = DWCi_RnkGetResponse(&info);
    if (r != 0) {
        return r;
    }
    if (out == 0) {
        return 2;
    }
    v = info.data[1];
    *out = v;
    if (info.mode == 3) {
        *out = v + 1;
    }
    return 0;
}

BOOL DWCi_RnkCheckTimeout(u32 ms) {
    BOOL r;
    u64 e;
    if (ms == 0xffffffff) {
        (*(DWCRnkWork *)&sWork_dwc_ranking).startTick = OS_GetTick();
        return TRUE;
    }
    e = _ll_udiv((OS_GetTick() - (*(DWCRnkWork *)&sWork_dwc_ranking).startTick) << 6, 0x82ea);
    r = FALSE;
    if (ms < e) {
        r = TRUE;
    }
    return r;
}

#pragma thumb reset

