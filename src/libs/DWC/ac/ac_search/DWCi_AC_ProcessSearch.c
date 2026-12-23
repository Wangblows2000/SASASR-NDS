#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

u32 DWCi_AC_GetState(void);
s32 WCM_GetPhase(void);
u32 WCM_GetAllowedChannel(void);
u32 DWCi_AC_StartFirstSearch(u8 *o);
u32 DWCi_AC_SelectAp(u8 *o, u32 st);
u32 DWCi_AC_ProcessBroadcastSearch(u8 *o);
u32 DWCi_AC_ProcessDirectedSearch(u8 *o);
u32 DWCi_AC_ProcessHiddenSearch(u8 *o);
void DWCi_AC_SetError(s32 st);

u32 DWCi_AC_ProcessSearch(void) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    u32 st = DWCi_AC_GetState();
    s32 m = WCM_GetPhase();
    if (st == 2 && m == 3) {
        u32 v = WCM_GetAllowedChannel();
        s32 i;
        for (i = 0; i <= 12; i++) {
            if ((0x1000 >> i) & v) {
                break;
            }
        }
        *(u16 *)(o + 0xd1e) = 13 - i;
        *(u16 *)(o + 0xd22) = 300;
        *(u16 *)(o + 0xd24) = 150;
        st = DWCi_AC_StartFirstSearch(o);
    } else if (st == 6) {
        st = DWCi_AC_SelectAp(o, st);
    } else if (m == 3 || m == 6) {
        st = DWCi_AC_SelectAp(o, st);
        if (st == 7) {
        } else if (st == 3) {
            st = DWCi_AC_ProcessBroadcastSearch(o);
        } else if (st == 4) {
            st = DWCi_AC_ProcessDirectedSearch(o);
        } else if (st == 5) {
            st = DWCi_AC_ProcessHiddenSearch(o);
        }
    } else if (m == 11) {
        DWCi_AC_SetError(0);
        return 0x11;
    } else if (m > 11) {
        DWCi_AC_SetError(4);
        return 0x11;
    }
    return st;
}

#pragma thumb reset
