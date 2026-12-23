#include <nitro/types.h>

#pragma thumb on

extern char data_0210ed44[];
extern char data_0210ed50[];
extern char data_0210ed10[];
extern char data_0210ed04[];
extern char data_0210ec44[];

s32 SBServerGetIntValue(void *p, const char *key, s32 def);

s32 DWCi_CheckServerKeys(void *p) {
    if (SBServerGetIntValue(p, data_0210ed44, -1) == -1) {
        return 0;
    }
    if (SBServerGetIntValue(p, data_0210ed50, -1) == -1) {
        return 0;
    }
    if (SBServerGetIntValue(p, data_0210ed10, -1) == -1) {
        return 0;
    }
    if (SBServerGetIntValue(p, data_0210ed04, -1) == -1) {
        return 0;
    }
    return SBServerGetIntValue(p, data_0210ec44, 0);
}

#pragma thumb reset
