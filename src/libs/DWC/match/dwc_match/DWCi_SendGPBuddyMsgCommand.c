#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
} UnkHandle_020950a8;

extern char data_0210ed30[];
extern char data_0210ed38[];
extern char data_0210ed40[];

s32 OS_SNPrintf(char *dst, u32 size, const char *fmt, ...);
s32 strlen(const char *s);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void gpSendBuddyMessageA(s32 a, u32 b, char *buf);

void DWCi_SendGPBuddyMsgCommand(s32 a, u8 type, u32 c, const char *str) {
    char buf[0x200];
    char *p;
    s32 n = OS_SNPrintf(buf, 0x200, data_0210ed30, data_0210ed38, 0x5a, data_0210ed40);
    buf[n] = type;
    p = &(buf + 1)[n]; /* base first: buf[n + 1] adds n before the base */
    *p = 0;
    if (str != NULL) {
        s32 len = strlen(str);
        MI_CpuCopy8(str, p, len);
        p[len] = 0;
    }
    gpSendBuddyMessageA(a, c, buf);
}

#pragma thumb reset
