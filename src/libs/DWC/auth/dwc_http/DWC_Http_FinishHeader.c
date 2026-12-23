#include <nitro/types.h>

#pragma thumb on

extern char data_0210c378[];
extern char data_0210c384[];
extern char data_0210c38c[];
extern char data_0210c394[];
extern char data_0210c398[];
BOOL DWC_Http_Add_HeaderItem(u8 *o, const char *key, const char *val);
char *strstr(const char *s, const char *sub);
s32 strlen(const char *s);
s32 OS_SNPrintf(char *buf, u32 n, const char *fmt, ...);

BOOL DWC_Http_FinishHeader(u8 *o) {
    char buf[8];
    s32 v;
    if (DWC_Http_Add_HeaderItem(o, data_0210c378, data_0210c384)) {
        return TRUE;
    }
    v = strlen(strstr(*(char **)(o + 0x1a34), data_0210c38c) + 4);
    if (v != 0) {
        OS_SNPrintf(buf, 7, data_0210c394, v);
        if (DWC_Http_Add_HeaderItem(o, data_0210c398, buf)) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset
