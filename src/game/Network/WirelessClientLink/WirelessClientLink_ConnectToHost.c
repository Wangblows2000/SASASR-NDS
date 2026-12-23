#include <nitro/types.h>

typedef struct {
    u16 type;
    u8 data[0x7ce];
} UnkEvt_020462b8;

typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 data8[0xc0];
} UnkEnt_020462b8;

typedef struct {
    u8 pad0[4];
    void *f4;
    u8 pad8[4];
    u32 fc;
    u32 f10;
    u8 pad14[0x31a8 - 0x14];
    u32 f31a8;
    u8 pad31ac[0x31bc - 0x31ac];
    u8 f31bc[0x70];
    u8 f322c;
    u8 pad322d[3];
    UnkEnt_020462b8 f3230[16];
    UnkEnt_020462b8 *f3eb0[16];
    u32 f3ef0;
    u32 f3ef4;
    u32 f3ef8;
    void *f3efc;
    u8 pad3f00[0x3f12 - 0x3f00];
    u8 f3f12;
    u8 f3f13;
    u8 pad3f14[4];
    u8 f3f18;
    u8 f3f19;
} UnkObj_020462b8;

void OS_Sleep(u32 ms);
s32 WM_ReadStatus(UnkEvt_020462b8 *e);
s32 WM_EndScan(void *cb);
s32 WM_Reset(void *cb);
s32 WM_StartConnectEx(void *cb, void *a, s32 b, s32 c, s32 d);
void NetErrorScreen_Show(s32 a);
void NetEventQueue_PushSimple(u32 q, s32 v);
void NetLink_WaitCallback(UnkObj_020462b8 *o, s32 a);
s32 NetLink_GetState(UnkObj_020462b8 *o);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void MIi_CpuClearFast(u32 v, void *dst, u32 n);
void WirelessClientLink_StartScan(UnkObj_020462b8 *o);
void WirelessClientLink_OnScanEnded(void);
void WirelessClientLink_OnConnect(void);
void WirelessClientLink_OnReset(void);

/* The byte-offset form keeps o + i * 4 as the base; o->f3eb0[i] folds the field offset into it. */
#define ENTP_020462b8(o, i) (*(UnkEnt_020462b8 **)((u8 *)(o) + (i) * 4 + 0x3eb0))

#pragma thumb on

static inline BOOL IsMode2_020462b8(void)
{
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void WirelessClientLink_ConnectToHost(UnkObj_020462b8 *o, u32 id)
{
    UnkEvt_020462b8 evt;
    s32 cnt;
    s32 r;
    u32 i;
    u32 n;
    BOOL found;

    o->f3f18 = 0;
    while (o->f3f19 != 0) {
        OS_Sleep(4);
    }
    r = WM_EndScan(WirelessClientLink_OnScanEnded);
    if (r != 3) {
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
                    if (IsMode2_020462b8()) {
                        NetErrorScreen_Show(0);
                    }
                    NetEventQueue_PushSimple(o->fc, 0xf);
                    o->f31a8 = r;
                    break;
                }
            }
            return;
        }
        NetLink_WaitCallback(o, 1);
    }
    WM_ReadStatus(&evt);
    o->f10 = 3;
    found = FALSE;
    o->f3ef8 = 0;
    o->f3ef4 = 0;
    for (i = 0; i < o->f3ef0; i++) {
        if (id == ENTP_020462b8(o, i)->f4) {
            o->f3ef8 = id;
            o->f3ef4 = i;
            MI_CpuCopy8(ENTP_020462b8(o, i)->data8, o->f3efc, 0xc0);
            MI_CpuCopy8(ENTP_020462b8(o, i)->data8 + 0x50, o->f31bc, 0x70);
            found = TRUE;
            break;
        }
    }
    if (!found) {
        o->f3f12 = 0;
        o->f3f13 = 0;
        o->f3f18 = 1;
        o->f3f13 = 0;
        MIi_CpuClearFast(0, o->f3230, sizeof(o->f3230));
        for (i = 0; i < 16; i++) {
            o->f3eb0[i] = &o->f3230[i];
        }
        o->f3ef0 = 0;
        o->f322c = 1;
        o->f10 = 2;
        WirelessClientLink_StartScan(o);
        return;
    }
    cnt = IsMode2_020462b8() ? 0x3c : 1;
    while (cnt > 0 && NetLink_GetState(o) != 4) {
        o->f3f13 = 0;
        r = WM_StartConnectEx(WirelessClientLink_OnConnect, o->f3efc, 0, 1, 0);
        if (r != 2 && o->f31a8 == 0) {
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
                if (IsMode2_020462b8()) {
                    NetErrorScreen_Show(0);
                }
                NetEventQueue_PushSimple(o->fc, 0xf);
                o->f31a8 = r;
                break;
            }
        }
        while (o->f3f13 == 0 && o->f3f12 == 0 && NetLink_GetState(o) != 4) {
            OS_Sleep(4);
        }
        if (o->f3f13 != 0 || o->f3f12 != 0) {
            cnt--;
            if (WM_Reset(WirelessClientLink_OnReset) == 2) {
                NetLink_WaitCallback(o, 1);
            }
            OS_Sleep(100);
        }
    }
    if (o->f3f13 != 0 || o->f3f12 != 0) {
        if (IsMode2_020462b8()) {
            NetErrorScreen_Show(0);
        }
        NetEventQueue_PushSimple(o->fc, 5);
    }
}

#pragma thumb reset
