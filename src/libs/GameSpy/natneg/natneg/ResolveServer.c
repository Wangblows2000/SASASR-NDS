#include <nitro/types.h>

#pragma thumb on

extern char data_02111934[];
extern char __GSIACGamename[];
int OS_SNPrintf(char *, s32, const char *, ...);
s32 NameToIp(const char *);

s32 ResolveServer(const char *name, s32 arg) {
    char buf[0x40];
    if (name == NULL) {
        name = buf;
        OS_SNPrintf(buf, 0x40, data_02111934, __GSIACGamename, arg);
    }
    return NameToIp(name);
}

#pragma thumb reset
