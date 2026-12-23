#include <nitro/types.h>
#include "base.h"

typedef struct UnkEnt_02082688 UnkEnt_02082688;
typedef struct UnkStruct_02082688 UnkStruct_02082688;
typedef struct UnkStruct_021202f8 UnkStruct_021202f8;

struct UnkEnt_02082688 {
    u8 name[0x2a];
};

struct UnkStruct_02082688 {
    UnkEnt_02082688 *x0;
    void *x4;
    void *x8;
    void *xc;
    u8 pad10[0x41];
    u8 x51;
};

struct UnkStruct_021202f8 {
    u8 x0;
    u8 pad1[3];
    UnkStruct_02082688 *x4;
};

#pragma thumb on

extern UnkStruct_021202f8 sState_util_ap_list;

s32 DWCUtilString_GetLength(const u8 *s, s32 max);
void MI_CpuFill8(void *dst, s32 v, u32 n);
void DWCUtilText_DrawFixedPitch(void *win, s32 x, s32 y, s32 a, s32 b, u16 *str, s32 c);

void DWCUtilApList_DrawName(s32 idx, s32 row) {
    u16 wbuf[17];
    s32 y;
    s32 len;
    s32 i;
    s32 n;

    len = DWCUtilString_GetLength(sState_util_ap_list.x4->x0[idx].name, 0x20);
    y = row * 0x1c;
    if (idx >= sState_util_ap_list.x4->x51) {
        return;
    }
    if (len <= 0x10) {
        y += 6;
    }
    MI_CpuFill8(wbuf, 0, 0x22);
    n = (len <= 0x10) ? len : 0x10;
    for (i = 0; i < n; i++) {
        wbuf[i] = sState_util_ap_list.x4->x0[idx].name[i];
    }
    DWCUtilText_DrawFixedPitch(sState_util_ap_list.x4->xc, 10, y, 2, 10, wbuf, 1);
    if (len > 0x10) {
        MI_CpuFill8(wbuf, 0, 0x22);
        len -= 0x10;
        for (i = 0; i < len; i++) {
            wbuf[i] = sState_util_ap_list.x4->x0[idx].name[0x10 + i];
        }
        y += 0xc;
        DWCUtilText_DrawFixedPitch(sState_util_ap_list.x4->xc, 10, y, 2, 10, wbuf, 1);
    }
}

#pragma thumb reset
