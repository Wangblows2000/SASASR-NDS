#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x14];
    void *f14;
} UnkSub_02084bfc;

typedef struct {
    u8 pad0[0x8];
    UnkSub_02084bfc *f8;
} UnkObj_02084bfc;

extern UnkObj_02084bfc sState_util_setting_list;

void MI_CpuFill8(void *dst, s32 v, u32 n);
s32 DWCUtilString_GetLength(const u8 *s, s32 max);
void DWCUtilText_DrawFixedPitch(void *win, s32 x, s32 y, s32 a, s32 b, u16 *str, s32 c);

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
    DWCUtilText_DrawFixedPitch(sState_util_setting_list.f8->f14, 0x48, y, 2, 8, buf, 1);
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
        DWCUtilText_DrawFixedPitch(sState_util_setting_list.f8->f14, 0x48, y, 2, 8, buf, 1);
    }
}

#pragma thumb reset
