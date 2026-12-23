#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    void *win;      /* 0x0c */
    u8 pad10[0x41];
    u8 f51;         /* 0x51 */
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 sState_util_ap_list;
s32 FX_DivS32(s32 a, s32 b);
void DWCUtilText_Clear(void *w, s32 a);
void DWCUtilApList_DrawName(s32 idx, s32 slot);
void DWCUtilApList_SetRowIcons(s32 idx, s32 slot);
void DWCUtilText_RequestUpload(void *w);
void DWCUtilApList_SetIconPositions(void);

void DWCUtilApList_DrawList(void) {
    s32 n;
    s32 i;
    s32 base;
    s32 j;
    base = FX_DivS32(sState_util_ap_list.f2, 0x1c);
    n = sState_util_ap_list.obj->f51;
    DWCUtilText_Clear(sState_util_ap_list.obj->win, 0);
    if (n > 5) {
        n = 5;
    }
    for (i = 0, j = base; i < n; i++, j++) {
        DWCUtilApList_DrawName(j, i);
    }
    for (i = 0; i < n; i++, base++) {
        DWCUtilApList_SetRowIcons(base, i);
    }
    DWCUtilText_RequestUpload(sState_util_ap_list.obj->win);
    DWCUtilApList_SetIconPositions();
}

#pragma thumb reset
