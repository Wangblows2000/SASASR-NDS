#include <nitro/types.h>

#pragma thumb on

typedef void (*DbgCb)(s32 type, s32 cat, s32 level, const char *fmt, char *ap);

typedef struct {
    DbgCb cb;
    s32 init;
} UnkStruct_02120e08;

extern UnkStruct_02120e08 gGSIDebugInstance;
extern u8 data_02120e10[];
extern u8 data_02120e28[][5];

void gsiInitializeCriticalSection(void *m);
void gsiEnterCriticalSection(void *m);
void gsiLeaveCriticalSection(void *m);
void gsiDebugCallback(s32 type, s32 cat, s32 level, const char *fmt, char *ap);

void gsDebugVaList(s32 type, s32 cat, s32 level, const char *fmt, char *ap) {
    if (gGSIDebugInstance.init == 0) {
        gGSIDebugInstance.init = 1;
        gsiInitializeCriticalSection(data_02120e10);
    }
    gsiEnterCriticalSection(data_02120e10);
    if (data_02120e28[type][cat] & level) {
        if (gGSIDebugInstance.cb != 0) {
            gGSIDebugInstance.cb(type, cat, level, fmt, ap);
        } else {
            gsiDebugCallback(type, cat, level, fmt, ap);
        }
    }
    gsiLeaveCriticalSection(data_02120e10);
}

#pragma thumb reset
