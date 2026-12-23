#include <nitro/types.h>

typedef struct {
    u16 type;
    u8 data[0x7ce];
} UnkEvt_02045df8;

typedef struct {
    u8 pad0[4];
    void *f4;
    u8 pad8[4];
    u32 fc;
    u8 pad10[0x31a8 - 0x10];
    u32 f31a8;
    u8 pad31ac[0x3f14 - 0x31ac];
    u8 f3f14;
    u8 f3f15;
    u8 f3f16;
    u8 pad3f17;
    u8 f3f18;
    u8 f3f19;
} UnkObj_02045df8;

void NetSession_RemoveAllPlayers(void *g);
void OS_Sleep(u32 ms);
s32 WM_ReadStatus(UnkEvt_02045df8 *e);
s32 WM_EndMP(void *cb);
s32 WM_Disconnect(void *cb, s32 a);
s32 WM_EndScan(void *cb);
s32 WM_PowerOff(void *cb);
s32 WM_Disable(void *cb);
s32 WM_Reset(void *cb);
void NetErrorScreen_Show(s32 a);
void NetEventQueue_PushSimple(u32 q, s32 v);
void OS_YieldThread(void);
void OS_Terminate(void);
void NetLink_WaitCallback(UnkObj_02045df8 *o, s32 a);
void WM_Finish(void);
void WirelessClientLink_OnMpEnded(void);
void WirelessClientLink_OnDisconnectDone(void);
void WirelessClientLink_OnScanEnded(void);
void WirelessClientLink_OnPoweredOff(void);
void WirelessClientLink_OnDisabled(void);
void WirelessClientLink_OnReset(void);

#pragma thumb on

static inline BOOL IsMode2_02045df8(void)
{
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void WirelessClientLink_StopWireless(UnkObj_02045df8 *o, s32 wait)
{
    UnkEvt_02045df8 evt;
    s32 r;
    s32 n;

    o->f3f18 = 0;
    NetSession_RemoveAllPlayers(o->f4);
    while (o->f3f19 != 0) {
        OS_Sleep(0x10);
    }
    evt.type = 0;
    WM_ReadStatus(&evt);
    o->f3f14 = 1;
    while (evt.type != 0) {
        switch (evt.type) {
        case 10:
            r = WM_EndMP(WirelessClientLink_OnMpEnded);
            break;
        case 8:
            r = WM_Disconnect(WirelessClientLink_OnDisconnectDone, 0);
            break;
        case 5:
            r = WM_EndScan(WirelessClientLink_OnScanEnded);
            break;
        case 2:
            r = WM_PowerOff(WirelessClientLink_OnPoweredOff);
            break;
        case 1:
            r = WM_Disable(WirelessClientLink_OnDisabled);
            break;
        case 0:
        case 3:
        case 4:
        case 6:
        case 7:
        case 9:
        default:
            r = WM_Reset(WirelessClientLink_OnReset);
            break;
        }
        if (r != 2) {
            if (o->f31a8 == 0) {
                switch (r) {
                case 0:
                case 2:
                case 5:
                case 7:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    break;
                default:
                    if (IsMode2_02045df8()) {
                        NetErrorScreen_Show(0);
                    }
                    NetEventQueue_PushSimple(o->fc, 0xf);
                    o->f31a8 = r;
                    break;
                }
            }
            n = 0;
            while (r == 8) {
                if (wait) {
                    OS_Sleep(500);
                } else {
                    OS_YieldThread();
                }
                r = WM_Reset(WirelessClientLink_OnReset);
                n++;
                if (n > 10 && !IsMode2_02045df8()) {
                    OS_Terminate();
                }
            }
            if (r != 2) {
                r = WM_Reset(WirelessClientLink_OnReset);
            }
        }
        if (r == 2) {
            NetLink_WaitCallback(o, wait);
        } else if (wait) {
            OS_Sleep(0xa0);
        } else {
            OS_YieldThread();
        }
        evt.type = 0;
        if (WM_ReadStatus(&evt) != 0) {
            break;
        }
    }
    if (evt.type == 0) {
        WM_Finish();
        o->f3f16 = 0;
    }
    o->f3f15 = 1;
}

#pragma thumb reset
