#include <nitro/types.h>
#include "libs/DWC/util/util_setting_list.h"
#include "libs/DWC/util/util_ap_list.h"
#include "libs/DWC/util/util_bg.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_string.h"
#include "libs/DWC/util/util_text.h"
#include "libs/MSL/common/mem.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct UnkCtx_02084914 UnkCtx_02084914;
typedef struct UnkCtx_02084a20 UnkCtx_02084a20;
typedef struct UnkObj_0212030c_DWCUtilSettingList_GetTouchedItem UnkObj_0212030c_DWCUtilSettingList_GetTouchedItem;
typedef struct UnkRect_02084e40 UnkRect_02084e40;
typedef struct UnkStruct_0208897c_DWCUtilSettingList_IsItemEnabled UnkStruct_0208897c_DWCUtilSettingList_IsItemEnabled;
typedef struct UnkTab_020fda88 UnkTab_020fda88;

struct UnkCtx_02084a20 {
    u8 pad0[0xf5];
    u8 ff5;
    u8 ff6;
};

struct UnkCtx_02084914 {
    u8 pad0[0x40];
    u8 f40[0xc0 - 0x40];
    u8 fc0[4];
    u8 fc4[4];
    u8 fc8[4];
    u8 fcc[4];
    u8 pad_d0[0xe6 - 0xd0];
    u8 fe6_lo : 2;
    u8 fe6_hi : 6;
    u8 pad_e7[0xf0 - 0xe7];
    u8 ff0[4];
    u8 pad_f4;
    u8 ff5;
    u8 ff6;
};

struct UnkRect_02084e40 {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
};

struct UnkTab_020fda88 {
    u16 hdr;
    UnkRect_02084e40 r[4];
};

struct UnkObj_0212030c_DWCUtilSettingList_GetTouchedItem {
    u8 x0;
    u8 x1;
    u8 pad2[2];
    u16 x4;
};

struct UnkStruct_0208897c_DWCUtilSettingList_IsItemEnabled {
    u8 pad0[0xe7];
    u8 fe7;
    u8 pade8[0xf5 - 0xe8];
    u8 ff5;
    u8 ff6;
};

#pragma thumb on

void DWCUtilSettingList_DrawList(void) {
    s32 i;
    s32 k;
    s32 base;
    base = FX_DivS32(sState_util_setting_list.scrollY, 0x1d);
    DWCUtilText_Clear((u8 *)sState_util_setting_list.work->canvas, 0);
    for (i = 0, k = base; i < 5; i++, k++) {
        DWCUtilSettingList_DrawRowText(k, i);
    }
    DWCUtilBg_CopyToScreenBuffer((u16 *)sState_util_setting_list.work->backScreen + kRowScreenOffset_util_setting_list[base], 0, 0x1e, 0x13);
    for (i = 0; i < 5; i++, base++) {
        DWCUtilSettingList_DrawRowButtons(base, i);
    }
    DWCUtilBg_RequestScreenUpload();
    DWCUtilText_RequestUpload((s32)sState_util_setting_list.work->canvas);
    DWCUtilSettingList_SetSpritePositions();
}

void DWCUtilSettingList_DrawRowText(s32 a, s32 b) {
    UnkCtx_02084914 *p = (UnkCtx_02084914 *)DWCUtilConfig_GetEdited();
    s32 n;
    char buf[0x21];

    switch (a) {
    case 0:
        DWCUtilSettingList_DrawText(p->f40, b);
        return;
    case 1:
        switch (p->fe6_lo) {
        case 0:
            return;
        case 1:
            n = 0xa;
            break;
        case 2:
            n = 0x1a;
            break;
        case 3:
            n = 0x20;
            break;
        }
        if (p->fe6_hi == 1) {
            n /= 2;
        }
        MI_CpuFill8(buf, 0, 0x21);
        ((void (*)(void *, int, u32))memset)(buf, 0x2a, n);
        DWCUtilSettingList_DrawText(buf, b);
        return;
    case 3:
        if (p->ff5 == 0) {
            DWCUtilSettingList_DrawAddress(p->fc0, b);
        }
        return;
    case 4:
        if (p->ff5 == 0) {
            DWCUtilSettingList_DrawAddress(p->ff0, b);
        }
        return;
    case 5:
        if (p->ff5 == 0) {
            DWCUtilSettingList_DrawAddress(p->fc4, b);
        }
        return;
    case 7:
        if (p->ff6 == 0) {
            DWCUtilSettingList_DrawAddress(p->fc8, b);
        }
        return;
    case 8:
        if (p->ff6 == 0) {
            DWCUtilSettingList_DrawAddress(p->fcc, b);
        }
        return;
    }
}

void DWCUtilSettingList_DrawRowButtons(s32 a, s32 b) {
    UnkCtx_02084a20 *p = (UnkCtx_02084a20 *)DWCUtilConfig_GetEdited();
    s32 x;
    s32 y;
    s32 c;
    s32 z;

    switch (a) {
    case 0:
    case 1:
        x = 0;
        y = 0;
        if (!DWCUtilSettingList_IsItemEnabled(0)) {
            y = 2;
        }
        break;
    case 2:
        z = 0;
        y = 0;
        if (p->ff5) {
            x = 1;
            c = 4;
        } else {
            x = 2;
            c = 3;
        }
        if (sState_util_setting_list.work->pressTimers[0]) {
            y = 1;
        }
        if (sState_util_setting_list.work->pressTimers[1]) {
            z = 1;
        }
        DWCUtilSettingList_SetButtonSprite(c, z, b);
        break;
    case 3:
    case 4:
    case 5:
        x = 0;
        if (p->ff5) {
            y = 2;
        } else {
            y = 0;
        }
        break;
    case 6:
        z = 0;
        y = 0;
        if (p->ff6) {
            x = 1;
            c = 4;
        } else {
            if (p->ff5 == 0) {
                y = 2;
            }
            x = 2;
            c = 3;
        }
        if (sState_util_setting_list.work->pressTimers[2]) {
            y = 1;
        }
        if (sState_util_setting_list.work->pressTimers[3]) {
            z = 1;
        }
        DWCUtilSettingList_SetButtonSprite(c, z, b);
        break;
    case 7:
    case 8:
        x = 0;
        if (p->ff6) {
            y = 2;
        } else {
            y = 0;
        }
        break;
    default:
        x = 0;
        y = 2;
        break;
    }
    DWCUtilSettingList_SetButtonSprite(x, y, b);
}

BOOL DWCUtilSettingList_IsItemEnabled(s32 a) {
    UnkStruct_0208897c_DWCUtilSettingList_IsItemEnabled *s = (UnkStruct_0208897c_DWCUtilSettingList_IsItemEnabled *)DWCUtilConfig_GetEdited();
    BOOL ret = TRUE;
    switch (a) {
    case 7:
        if (s->ff5 == 0) {
            ret = FALSE;
        }
        break;
    case 0:
    case 1:
        if (s->fe7 == 1 || s->fe7 == 2) {
            ret = FALSE;
        }
        break;
    case 2:
    case 3:
    case 8:
        break;
    case 4:
    case 5:
    case 6:
        if (s->ff5 != 0) {
            ret = FALSE;
        }
        break;
    case 9:
    case 10:
        if (s->ff6 != 0) {
            ret = FALSE;
        }
        break;
    }
    return ret;
}

static inline void SetX(u32 *p, u32 lo, u32 hi) { *p = (*p & 0xfe00ff00) | (lo & 0xff) | ((hi << 23) >> 7); }

void DWCUtilSettingList_SetButtonSprite(s32 a, s32 b, s32 idx) {
    u16 tab[5];
    u32 **e;
    tab[0] = 0xcc;
    tab[1] = 0xc0;
    tab[2] = 0xc0;
    tab[3] = 0x8f;
    tab[4] = 0x8f;
    e = (u32 **)&sState_util_setting_list.work->rowOam[idx];
    if ((u32)(a - 1) <= 1) {
        if (DWCUtilSettingList_GetRowAt(idx) == 2) {
            e = (u32 **)&sState_util_setting_list.work->autoIpYesOam;
        } else {
            e = (u32 **)&sState_util_setting_list.work->autoDnsYesOam;
        }
    }
    if (kButtonImages_util_setting_list[a][b] != 0) {
        DWCUtilCell_CopyToOam(0, kButtonImages_util_setting_list[a][b], (u8 *)*e);
        SetX(*e, 0, tab[a]);
        *(u16 *)((u8 *)*e + 4) = (*(u16 *)((u8 *)*e + 4) & 0xfffff3ff) | 0xc00;
    } else {
        SetX(*e, 0, 0x100);
    }
}

void DWCUtilSettingList_DrawText(const u8 *s, s32 row) {
    s32 len;
    s32 i;
    s32 n;
    s32 y;
    u16 buf[0x11];

    MI_CpuFill8(buf, 0, 0x22);
    len = DWCUtilString_GetLength(s, 0x20);
    n = len;
    if (len > 0x10) {
        n = 0x10;
    }
    for (i = 0; i < n; i++) {
        if (s[i] == ' ') {
            buf[i] = 0xe01d;
        } else {
            buf[i] = s[i];
        }
    }
    y = row * 0x1d + 2;
    if (len <= 0x10) {
        y += 5;
    }
    DWCUtilText_DrawFixedPitch(sState_util_setting_list.work->canvas, 0x48, y, 2, 8, buf, 1);
    if (len > 0x10) {
        MI_CpuFill8(buf, 0, 0x22);
        len -= 0x10;
        for (i = 0; i < len; i++) {
            if (s[i + 0x10] == ' ') {
                buf[i] = 0xe01d;
            } else {
                buf[i] = s[i + 0x10];
            }
        }
        y += 0xc;
        DWCUtilText_DrawFixedPitch(sState_util_setting_list.work->canvas, 0x48, y, 2, 8, buf, 1);
    }
}

void DWCUtilSettingList_DrawAddress(const u8 *p, s32 row) {
    u16 wbuf[0x10];
    char buf[0x10];
    OS_SNPrintf(buf, 0x10, data_0210dfac, p[0], p[1], p[2], p[3]);
    DWCUtilString_ToUtf16(wbuf, buf, 0x10);
    DWCUtilText_DrawFixedPitch(sState_util_setting_list.work->canvas, 0x5f, row * 0x1d + 8, 2, 7, wbuf, 1);
}

static inline void GetObjPos_02084d24(const u32 *oam, u32 *x, u32 *y) {
    *x = (*oam & 0x01ff0000) >> 16;
    *y = *oam & 0xff;
}

static inline void SetObjPos_02084d24(u32 *oam, s32 x, s32 y) {
    *oam = (*oam & 0xfe00ff00) | (u8)y | ((u32)(x << 23) >> 7);
}

void DWCUtilSettingList_SetSpritePositions(void) {
    s32 q = FX_DivS32(sState_util_setting_list.scrollY, 0x1d);
    s32 r = 0x34 - FX_ModS32(sState_util_setting_list.scrollY, 0x1d);
    s32 yy;
    s32 i;
    int x;
    int y;

    if (sState_util_setting_list.work->typeOam != NULL) {
        x = q == 0 ? 0x26 : 0x100;
        SetObjPos_02084d24((u32 *)sState_util_setting_list.work->typeOam, x, r);
    }
    for (i = 0, yy = r; i < 5; i++, yy += 0x1d) {
        GetObjPos_02084d24((const u32 *)sState_util_setting_list.work->rowOam[i], (u32 *)&x, (u32 *)&y);
        SetObjPos_02084d24((u32 *)sState_util_setting_list.work->rowOam[i], x, yy);
    }
    if (q <= 2) {
        GetObjPos_02084d24((const u32 *)sState_util_setting_list.work->autoIpYesOam, (u32 *)&x, (u32 *)&y);
        SetObjPos_02084d24((u32 *)sState_util_setting_list.work->autoIpYesOam, x, r + (2 - q) * 0x1d);
    } else {
        SetObjPos_02084d24((u32 *)sState_util_setting_list.work->autoIpYesOam, 0x100, 0);
    }
    if (q >= 2 && q <= 6) {
        GetObjPos_02084d24((const u32 *)sState_util_setting_list.work->autoDnsYesOam, (u32 *)&x, (u32 *)&y);
        SetObjPos_02084d24((u32 *)sState_util_setting_list.work->autoDnsYesOam, x, r + (6 - q) * 0x1d);
    } else {
        SetObjPos_02084d24((u32 *)sState_util_setting_list.work->autoDnsYesOam, 0x100, 0);
    }
    sState_util_setting_list.work->needsBgUpdate = 1;
}

s32 DWCUtilSettingList_GetTouchedItem(void) {
    UnkRect_02084e40 r;
    s32 idx;
    s32 i;
    s32 off;

    if (!DWCUtilInput_IsTouchPressed(kDWCUtilScreenRect)) {
        return 0xe;
    }
    idx = FX_DivS32((*(UnkObj_0212030c_DWCUtilSettingList_GetTouchedItem *)&sState_util_setting_list).x4, 0x1d);
    r = (*(UnkTab_020fda88 *)kButtonPalettes_util_setting_list).r[1];
    for (i = 0; i < 4; i++, idx++) {
        if (idx != 2 && idx != 6 && DWCUtilInput_IsTouchPressedPosSize((const UnkRect_0208db08 *)&r)) {
            return kRowToItem_util_setting_list[idx];
        }
        r.y += 0x1d;
    }
    idx = FX_DivS32((*(UnkObj_0212030c_DWCUtilSettingList_GetTouchedItem *)&sState_util_setting_list).x4, 0x1d);
    for (i = 0; i < 4; i++, idx++) {
        if (idx == 2) {
            r = (*(UnkTab_020fda88 *)kButtonPalettes_util_setting_list).r[3];
            off = i * 0x1d;
            r.y += (u16)off;
            if (DWCUtilInput_IsTouchPressedPosSize((const UnkRect_0208db08 *)&r)) {
                return 2;
            }
            r = (*(UnkTab_020fda88 *)kButtonPalettes_util_setting_list).r[2];
            r.y += (u16)off;
            if (DWCUtilInput_IsTouchPressedPosSize((const UnkRect_0208db08 *)&r)) {
                return 3;
            }
            break;
        }
    }
    idx = FX_DivS32((*(UnkObj_0212030c_DWCUtilSettingList_GetTouchedItem *)&sState_util_setting_list).x4, 0x1d);
    for (i = 0; i < 4; i++, idx++) {
        if (idx == 6) {
            r = (*(UnkTab_020fda88 *)kButtonPalettes_util_setting_list).r[3];
            off = i * 0x1d;
            r.y += (u16)off;
            if (DWCUtilInput_IsTouchPressedPosSize((const UnkRect_0208db08 *)&r)) {
                return 7;
            }
            r = (*(UnkTab_020fda88 *)kButtonPalettes_util_setting_list).r[2];
            r.y += (u16)off;
            if (DWCUtilInput_IsTouchPressedPosSize((const UnkRect_0208db08 *)&r)) {
                return 8;
            }
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (DWCUtilInput_IsTouchPressed(kFixedButtonRects_util_setting_list[i])) {
            return i + 0xb;
        }
    }
    return 0xe;
}

#pragma thumb reset

/* menu/name-entry context at sState_util_setting_list (0x02084xxx-0x02085xxx) */

#pragma thumb on

s32 DWCUtilSettingList_FindVisibleRow(s32 a) {
    s32 base = FX_DivS32(sState_util_setting_list.scrollY, 0x1d);
    s32 i;
    for (i = 0; i < 4; i++, base++) {
        if (base == a) {
            return i;
        }
    }
    return -1;
}

s32 DWCUtilSettingList_GetRowAt(s32 p0) {
    s32 t0 = FX_DivS32(*(u16 *)((u8 *)((u8 *)&sState_util_setting_list) + 0x4), 0x1d);
    return (t0 + (s32)p0);
}

#pragma thumb reset

