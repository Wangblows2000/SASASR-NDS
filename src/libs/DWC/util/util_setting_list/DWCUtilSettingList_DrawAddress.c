#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x8];
    void *f8;
    u8 padc[0x14 - 0xc];
    void *f14;
} UnkSub_0212030c;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    u8 pad6[2];
    UnkSub_0212030c *f8;
} UnkObj_0212030c;

extern UnkObj_0212030c sState_util_setting_list;
extern char data_0210dfac[];
void OS_SNPrintf(char *buf, s32 n, const char *fmt, ...);
void DWCUtilString_ToUtf16(u16 *dst, const char *src, s32 n);
void DWCUtilText_DrawFixedPitch(void *w, s32 a, s32 b, s32 c, s32 d, u16 *s, s32 e);

void DWCUtilSettingList_DrawAddress(const u8 *p, s32 row) {
    u16 wbuf[0x10];
    char buf[0x10];
    OS_SNPrintf(buf, 0x10, data_0210dfac, p[0], p[1], p[2], p[3]);
    DWCUtilString_ToUtf16(wbuf, buf, 0x10);
    DWCUtilText_DrawFixedPitch(sState_util_setting_list.f8->f14, 0x5f, row * 0x1d + 8, 2, 7, wbuf, 1);
}

#pragma thumb reset
