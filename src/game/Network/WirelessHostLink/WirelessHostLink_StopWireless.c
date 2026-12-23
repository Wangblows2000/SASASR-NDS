#include <nitro/types.h>
#include <w55/wlhost.h>

#pragma thumb on

typedef struct {
    u16 state;
    u8 pad[2000 - 2];
} UnkStruct_02047af0;

s32 MultibootParent_GetState(u32 h);
void OS_WaitVBlankIntr(void);
void NetSession_RemoveAllPlayers(u32 h);
u32 WM_GetConnectedAIDs(void);
s32 WM_ReadStatus(void *p);
s32 WM_EndMP(void (*cb)(void));
s32 WM_DisconnectChildren(void (*cb)(void), u32 a);
s32 WM_EndParent(void (*cb)(void));
s32 WM_PowerOff(void (*cb)(void));
s32 WM_Disable(void (*cb)(void));
s32 WM_Reset(void (*cb)(void));
void OS_Sleep(u32 ms);
void OS_Terminate(void);
void NetLink_WaitCallback(void *p, u32 a);
void WM_Finish(void);
void WirelessHostLink_OnMpEnded(void);
void WirelessHostLink_OnChildrenDisconnected(void);
void WirelessHostLink_OnParentEnded(void);
void WirelessHostLink_OnPoweredOff(void);
void WirelessHostLink_OnDisabled(void);
void WirelessHostLink_OnReset(void);

void WirelessHostLink_StopWireless(UnkStruct_wlhost *p) {
    UnkStruct_02047af0 st;
    s32 r;
    s32 i;

    if (p->f31dc != 0) {
        while (MultibootParent_GetState(p->f31dc)) {
            OS_WaitVBlankIntr();
        }
    }
    NetSession_RemoveAllPlayers(p->h);
    WM_GetConnectedAIDs();
    st.state = 0;
    WM_ReadStatus(&st);
    p->f31d4 = 1;
    if (st.state != 0) {
        do {
            switch (st.state) {
            case 9:
                if (WM_GetConnectedAIDs()) {
                    r = WM_DisconnectChildren(WirelessHostLink_OnChildrenDisconnected, WM_GetConnectedAIDs());
                } else {
                    r = WM_EndMP(WirelessHostLink_OnMpEnded);
                }
                break;
            case 7:
                if (WM_GetConnectedAIDs()) {
                    r = WM_DisconnectChildren(WirelessHostLink_OnChildrenDisconnected, WM_GetConnectedAIDs());
                } else {
                    r = WM_EndParent(WirelessHostLink_OnParentEnded);
                }
                break;
            case 2:
                r = WM_PowerOff(WirelessHostLink_OnPoweredOff);
                break;
            case 1:
                r = WM_Disable(WirelessHostLink_OnDisabled);
                break;
            default:
                r = WM_Reset(WirelessHostLink_OnReset);
                break;
            }
            if (r != 2) {
                LatchHostError(p, r);
                i = 0;
                while (r == 8) {
                    OS_Sleep(500);
                    r = WM_Reset(WirelessHostLink_OnReset);
                    if (++i > 10) {
                        OS_Terminate();
                    }
                }
                if (r != 2) {
                    r = WM_Reset(WirelessHostLink_OnReset);
                }
            }
            if (r == 2) {
                NetLink_WaitCallback(p, 1);
            } else {
                OS_Sleep(160);
            }
            st.state = 0;
            if (WM_ReadStatus(&st) != 0) {
                break;
            }
        } while (st.state != 0);
    }
    if (st.state == 0) {
        p->f31d6 = 0;
        WM_Finish();
    }
    p->f31d5 = 1;
}

#pragma thumb reset
