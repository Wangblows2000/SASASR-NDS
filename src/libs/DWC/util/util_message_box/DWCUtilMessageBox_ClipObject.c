#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilObj_GetOamCount(u32 h);
void DWCUtilObj_GetPosition(u32 h, s32 a, s32 *y, s32 *x);
void DWCUtilObj_SetEffect(u32 h, s32 i, s32 v, s32 w);

void DWCUtilMessageBox_ClipObject(u32 h, s32 lim) {
    s32 y;
    s32 x;
    s32 n = DWCUtilObj_GetOamCount(h);
    s32 i;
    s32 v;
    for (i = 0; i < n; i++) {
        DWCUtilObj_GetPosition(h, i, &y, &x);
        if (x >= lim && x < 0xc0) {
            v = 0;
        } else {
            v = 0x200;
        }
        DWCUtilObj_SetEffect(h, i, v, 0);
    }
}

#pragma thumb reset
