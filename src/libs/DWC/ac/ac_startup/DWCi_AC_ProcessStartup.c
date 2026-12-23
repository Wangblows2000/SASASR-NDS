#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
} UnkStruct_02070d1c;

s32 WCM_GetPhase(void);
BOOL DWCi_AC_BuildSearchList(s32 mode);
s32 WCM_StartupAsync(UnkStruct_02070d1c *req, void (*cb)(void *));
void DWCi_AC_WcmCallback(void *ev);
void DWCi_AC_SetError(s32 st);

u32 DWCi_AC_ProcessStartup(void) {
    UnkStruct_02070d1c req;
    s32 m = WCM_GetPhase();
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    s32 r;
    if (m == 1) {
        req.a = o[0xd0a];
        req.b = 0;
        req.c = 0;
        req.d = 0;
        DWCi_AC_BuildSearchList(0);
        r = WCM_StartupAsync(&req, DWCi_AC_WcmCallback);
        if (r == 1 || r >= 4) {
            DWCi_AC_SetError(1);
            return 0x11;
        }
    } else {
        return 1;
    }
    return 2;
}

#pragma thumb reset
