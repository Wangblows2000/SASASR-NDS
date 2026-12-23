#include <nitro/types.h>

#pragma thumb on

extern char data_02113604[];
s32 OS_SPrintf(char *dst, const char *fmt, ...);
void SBServerAddKeyValue(void *c, const char *key, const char *val);

void SBServerAddIntKeyValue(void *c, const char *key, s32 v) {
    char tmp[0x14];
    OS_SPrintf(tmp, data_02113604, v);
    SBServerAddKeyValue(c, key, tmp);
}

#pragma thumb reset
