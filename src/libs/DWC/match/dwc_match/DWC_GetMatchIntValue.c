#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x5e0];
    void *unk5E0;
} UnkStruct_020996c0;

BOOL DWCi_IsError(void);
UnkStruct_020996c0 *DWCi_GetMatchCnt(void);
void *ServerBrowserGetServer(void *a, s32 b);
s32 SBServerGetIntValue(void *p, s32 b, s32 c);

s32 DWC_GetMatchIntValue(s32 a, s32 b, s32 c) {
    void *p;
    if (DWCi_GetMatchCnt() == NULL || DWCi_IsError()) {
        return c;
    }
    p = ServerBrowserGetServer(DWCi_GetMatchCnt()->unk5E0, a);
    if (p != NULL) {
        c = SBServerGetIntValue(p, b, c);
    }
    return c;
}

#pragma thumb reset
