#include <nitro/types.h>

typedef struct {
    u64 id;
    u8 unk8[0xc];
} UnkStruct_0208010c;

extern const char data_0210dcac[];
extern const char data_0210dccc[];
extern const char data_0210dce0[];

void *DWCUtilText_CreateBgCanvas(s32 a, s32 b);
void OS_GetMacAddress(u8 *mac);
int OS_SNPrintf(void *dst, u32 n, const char *fmt, ...);
void DWCUtilString_ToUtf16(u16 *dst, const char *src, u32 n);
void DWCUtilText_DrawTextRect(void *w, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, u16 *str);
void DWCUtilText_RequestUpload(void *w);
void DWCi_BM_GetWiFiInfo(UnkStruct_0208010c *p);

#pragma thumb on
void DWCUtilInfo_DrawSystemInfo(void)
{
    UnkStruct_0208010c info;
    u32 d[4];
    u16 wbuf[21];
    char buf[20];
    u8 mac[6];
    void *win;
    u64 id;
    int i;

    win = DWCUtilText_CreateBgCanvas(0, 0);
    OS_GetMacAddress(mac);
    OS_SNPrintf(buf, 0x14, data_0210dcac, mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    DWCUtilString_ToUtf16(wbuf, buf, 0x14);
    DWCUtilText_DrawTextRect(win, 8, 0x40, 0xf0, 0x1c, 2, 0x480, wbuf);
    DWCi_BM_GetWiFiInfo(&info);
    id = info.id;
    if (id != 0) {
        d[3] = (u32)(id % 10 * 1000);
        id /= 10;
        for (i = 0; i < 3; i++) {
            d[2 - i] = (u32)(id % 10000);
            id /= 10000;
        }
        OS_SNPrintf(buf, 0x14, data_0210dccc, d[0], d[1], d[2], d[3]);
        DWCUtilString_ToUtf16(wbuf, buf, 0x14);
    } else {
        OS_SNPrintf(buf, 0x14, data_0210dce0);
        DWCUtilString_ToUtf16(wbuf, buf, 0x14);
    }
    DWCUtilText_DrawTextRect(win, 8, 0x78, 0xf0, 0x1c, 2, 0x480, wbuf);
    DWCUtilText_RequestUpload(win);
}
#pragma thumb reset
