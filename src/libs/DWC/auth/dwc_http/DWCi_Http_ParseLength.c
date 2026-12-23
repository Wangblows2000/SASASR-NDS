#include <nitro/types.h>

#pragma thumb on

extern char data_0210c38c[];
extern char data_0210c3a8[];
extern char data_0210c3bc[];
char *strstr(const char *s, const char *sub);
s32 strlen(const char *s);
s32 atoi(const char *s);
void OS_LockMutex(void *p);
void OS_UnlockMutex(void *p);

BOOL DWCi_Http_ParseLength(u8 *o) {
    char **buf = (char **)(o + 0x1a44);
    char *s = buf[0];
    char *q;
    s32 len;
    char *p;
    char c;
    if (strstr(s, data_0210c38c) == NULL) {
        return FALSE;
    }
    s = strstr(s, data_0210c38c) + 4;
    OS_LockMutex(o + 0x1a54);
    *(s32 *)(o + 0x1a70) = buf[1] - s;
    OS_UnlockMutex(o + 0x1a54);
    p = strstr(buf[0], data_0210c3a8);
    if (p == NULL) {
        return TRUE;
    }
    len = strlen(data_0210c3a8);
    q = strstr(p + len, data_0210c3bc);
    c = *q;
    *q = 0;
    OS_LockMutex(o + 0x1a54);
    *(s32 *)(o + 0x1a6c) = atoi(p + len);
    OS_UnlockMutex(o + 0x1a54);
    *q = c;
    return TRUE;
}

#pragma thumb reset
