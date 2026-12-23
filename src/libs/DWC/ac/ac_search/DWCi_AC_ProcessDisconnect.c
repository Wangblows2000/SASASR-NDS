#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

typedef struct {
    u8 lo : 4;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
} UnkBits_020700d4;

s32 WCM_GetPhase(void);
void DWCi_AC_StartSearch(s32 v);
void WCM_EndSearchAsync(void);
void WCM_DisconnectAsync(void);
void WCM_TerminateAsync(void);
void DWCi_AC_SetError(s32 st);

u32 DWCi_AC_ProcessDisconnect(void) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    u32 r = 9;
    switch (WCM_GetPhase()) {
    case 3:
        r = o[0xd0e];
        if (((UnkBits_020700d4 *)(o + 0xd0c))->b6 == 1) {
            (o + o[0xd13] * 4)[0x444] = 0;
            r = 7;
        } else if (r >= 3 && r <= 5) {
            DWCi_AC_StartSearch(r);
        }
        break;
    case 6:
        WCM_EndSearchAsync();
        break;
    case 9:
        WCM_DisconnectAsync();
        break;
    case 12:
        WCM_TerminateAsync();
        DWCi_AC_SetError(4);
        r = 0x11;
        break;
    case 11:
        DWCi_AC_SetError(0);
        r = 0x11;
        break;
    }
    return r;
}

#pragma thumb reset
