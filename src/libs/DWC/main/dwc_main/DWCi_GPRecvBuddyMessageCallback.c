#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

extern char data_0210ebd0[];
extern char data_0210ebd8[];
u32 strlen(const char *);
s32 memcmp(const char *, const char *, u32);
char *strchr(const char *, s32);
char *strncpy(char *, const char *, u32);
s32 strtoul(const char *s, char **end, s32 base);
void DWCi_ProcessGPMatchCommand(u32, u32, char *);

void DWCi_GPRecvBuddyMessageCallback(u32 a0, u32 *a1) {
    char buf[12] = {0};
    char *s = (char *)a1[2];
    u32 n;
    UnkCtx_02120454 *p;
    if (memcmp(s, data_0210ebd0, strlen(data_0210ebd0)) != 0) {
        return;
    }
    s += strlen(data_0210ebd0);
    n = strchr(s, 'v') - s;
    strncpy(buf, s, n);
    if (n > 10) {
        return;
    }
    if (strtoul(buf, NULL, 10) != 0x5a) {
        return;
    }
    s += n + 1;
    if (memcmp(s, data_0210ebd8, strlen(data_0210ebd8)) != 0) {
        return;
    }
    p = sWork_dwc_main.p;
    if (p->state == 4 ||
        (p->state == 5 && (((u8 *)p)[0x364] == 2 || ((volatile u8 *)p)[0x364] == 3))) {
        DWCi_ProcessGPMatchCommand(a0, a1[0], s + strlen(data_0210ebd8));
    }
}

#pragma thumb reset
