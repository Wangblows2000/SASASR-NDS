#include <nitro/types.h>
#include <w28/w28.h>

#pragma thumb on

typedef struct {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
} UnkRec_020fdb00;

typedef struct {
    u8 v[14];
} UnkTab_020fdb34;

extern UnkTab_020fdb34 kItemCursorShape_util_setting_list;
extern UnkRec_020fdb00 kCursorRects_util_setting_list[];
void DWCUtilCursor_ShowPair(s32 mode, s32 a, s32 c, s32 b);

void DWCUtilSettingList_DrawCursor(void) {
    UnkTab_020fdb34 tab = kItemCursorShape_util_setting_list;
    UnkRec_020fdb00 r;
    s32 v = tab.v[sState_util_setting_list.f0];
    if (v >= 3) {
        DWCUtilCursor_ShowPair(3, kCursorRects_util_setting_list[v].a, kCursorRects_util_setting_list[v].c, kCursorRects_util_setting_list[v].b);
        return;
    }
    r = kCursorRects_util_setting_list[v];
    r.b += (u16)(sState_util_setting_list.f2 * 0x1d);
    DWCUtilCursor_ShowPair(1, r.a, r.c, r.b);
}

#pragma thumb reset
