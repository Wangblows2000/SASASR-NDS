#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s8 f0;
    s8 f1;
    u8 f2;
    u8 f3;
    void *f4;
} UnkStruct_02120334;

typedef struct {
    u16 v[4];
} UnkEnt_020fdcc4;

extern UnkStruct_02120334 sWork_util_select_method;
extern s8 kCursorMoves_util_select_method[][4][4];
extern UnkEnt_020fdcc4 kItemCursorRects_util_select_method[][4];
extern UnkEnt_020fdcc4 data_020fdcc8[][4];
extern UnkEnt_020fdcc4 data_020fdcc6[][4];
extern UnkEnt_020fdcc4 data_020fdcca[][4];
s32 DWCUtil_HasOption(s32 a);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtilCursor_ShowBox(s32 a, s32 b, s32 c, s32 d);

void DWCUtilSelectMethod_MoveCursor(s32 col) {
    s32 cur = sWork_util_select_method.f1;
    s32 v = kCursorMoves_util_select_method[DWCUtil_HasOption(1)][cur][col];
    if (v == -1) {
        return;
    }
    if (v == 0) {
        sWork_util_select_method.f0 = cur;
    }
    if (v == -2) {
        sWork_util_select_method.f1 = sWork_util_select_method.f0;
    } else {
        sWork_util_select_method.f1 = v;
    }
    DWCUtilSound_PlaySe(8);
    DWCUtilCursor_ShowBox(kItemCursorRects_util_select_method[DWCUtil_HasOption(1)][sWork_util_select_method.f1].v[0], data_020fdcc8[DWCUtil_HasOption(1)][sWork_util_select_method.f1].v[0],
                  data_020fdcc6[DWCUtil_HasOption(1)][sWork_util_select_method.f1].v[0], data_020fdcca[DWCUtil_HasOption(1)][sWork_util_select_method.f1].v[0]);
}

#pragma thumb reset
