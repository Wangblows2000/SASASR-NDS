#ifndef GAME_NETWORK_WIRELESSHOSTLINK_H
#define GAME_NETWORK_WIRELESSHOSTLINK_H

#include <nitro/types.h>
#include "base.h"
#include "game/Network/NetLink.h"
#include "game/Network/WfcLink.h"

typedef struct MultibootParent MultibootParent;
typedef struct NetGameInfo NetGameInfo;
typedef struct NetLink NetLink;
typedef struct NetPacketHeader NetPacketHeader;
typedef struct UnkEvent_020480c0 UnkEvent_020480c0;
typedef struct UnkEvent_020483ac UnkEvent_020483ac;
typedef struct UnkInfo_0204783c UnkInfo_0204783c;
typedef struct UnkMsg_020472b8 UnkMsg_020472b8;
typedef struct UnkMsg_02047778 UnkMsg_02047778;
typedef struct UnkMsg_020482cc UnkMsg_020482cc;
typedef struct UnkObj_020472b8 UnkObj_020472b8;
typedef struct UnkObj_0204783c UnkObj_0204783c;
typedef struct UnkStruct_0204706c UnkStruct_0204706c;
typedef struct UnkStruct_020470d0 UnkStruct_020470d0;
typedef struct UnkStruct_wlhost UnkStruct_wlhost;
typedef struct UnkStruct_wlmsg_WirelessHostLink_OnChildrenDisconnected UnkStruct_wlmsg_WirelessHostLink_OnChildrenDisconnected;
typedef struct UnkStruct_wlmsg_WirelessHostLink_OnDisabled UnkStruct_wlmsg_WirelessHostLink_OnDisabled;
typedef struct UnkStruct_wlmsg_WirelessHostLink_OnEntrySet UnkStruct_wlmsg_WirelessHostLink_OnEntrySet;
typedef struct UnkStruct_wlmsg_WirelessHostLink_OnGameInfoSet UnkStruct_wlmsg_WirelessHostLink_OnGameInfoSet;
typedef struct UnkStruct_wlmsg_WirelessHostLink_OnIndication UnkStruct_wlmsg_WirelessHostLink_OnIndication;
typedef struct UnkStruct_wlmsg_WirelessHostLink_OnMpEnded UnkStruct_wlmsg_WirelessHostLink_OnMpEnded;
typedef struct UnkStruct_wlmsg_WirelessHostLink_OnMpFrequencySet UnkStruct_wlmsg_WirelessHostLink_OnMpFrequencySet;
typedef struct UnkStruct_wlmsg_WirelessHostLink_OnParentEnded UnkStruct_wlmsg_WirelessHostLink_OnParentEnded;
typedef struct UnkStruct_wlmsg_WirelessHostLink_OnParentParameterSet UnkStruct_wlmsg_WirelessHostLink_OnParentParameterSet;
typedef struct UnkStruct_wlmsg_WirelessHostLink_OnPoweredOff UnkStruct_wlmsg_WirelessHostLink_OnPoweredOff;
typedef struct UnkStruct_wlmsg_WirelessHostLink_OnReset UnkStruct_wlmsg_WirelessHostLink_OnReset;
typedef struct UnkStruct_wlmsg_WirelessHostLink_OnWmInitialized UnkStruct_wlmsg_WirelessHostLink_OnWmInitialized;
typedef struct UnkStruct_wlsub UnkStruct_wlsub;
typedef struct WMParentParam WMParentParam;
typedef struct WirelessHostLink WirelessHostLink;

typedef enum WirelessHostMessage {
    WIRELESS_HOST_MSG_START = 0,
    WIRELESS_HOST_MSG_START_PARENT = 1,
    WIRELESS_HOST_MSG_SHUTDOWN = 2,
    WIRELESS_HOST_MSG_CLOSE_ENTRY = 3,
    WIRELESS_HOST_MSG_OPEN_ENTRY = 4,
    WIRELESS_HOST_MSG_UPDATE_GAME_INFO = 5,
    WIRELESS_HOST_MSG_SET_MP_FREQUENCY = 6,
    WIRELESS_HOST_MSG_SEND_DATA = 7,
    WIRELESS_HOST_MSG_SEND_UNRELIABLE = 8,
    WIRELESS_HOST_MSG_SEND_RELIABLE = 9
} WirelessHostMessage;

struct WirelessHostLink {
    /* 000 */ NetLink base;
    /* 31a8 */ s32 wmError;
    /* 31ac */ s32 measuredChannel;
    /* 31b0 */ s32 bestChannel;
    /* 31b4 */ s32 bestBusyRatio;  /* percent, lowest so far, starts at 101 */
    /* 31b8 */ s32 pendingSends;
    /* 31bc */ void *recvBuffer;  /* 400; second argument of WM_StartMP in seg15 */
    /* 31c0 */ void *sendBuffer;  /* 400; fourth argument of WM_StartMP */
    /* 31c4 */ void *wmWork;  /* f00 */
    /* 31c8 */ NetGameInfo *gameInfo;  /* 70 */
    /* 31cc */ WMParentParam *parentParam;  /* 40 */
    /* 31d0 */ u8 unk_31d0;  /* 1 at parent start, child connect and disconnect, 0 after WM_SetGameInfo; no reader */
    /* 31d1 */ u8 isGameInfoPending;
    /* 31d2 */ u8 isParentStarted;
    /* 31d3 */ u8 isEntryOpen;
    /* 31d4 */ u8 isShuttingDown;
    /* 31d5 */ u8 isFinished;
    /* 31d6 */ u8 isWmInited;
    /* 31d7 */ u8 isShutdownWhenEmpty;  /* shut down when the last client leaves */
    /* 31d8 */ u8 isMpFrequencyPending;
    /* 31d9 */ u8 mpFrequency;
    /* 31da */ u8 pad_31da[0x2];
    /* 31dc */ MultibootParent *multibootParent;  /* from NetManager+14 (seg13) */
    /* 31e0 */ u8 pad_31e0[0x4];
};

struct UnkStruct_wlsub {
    u8 pad0[0xd8];
    u32 unkd8;
};

struct UnkMsg_020472b8 {
    u16 f0;
    u16 f2;
    NetPacketHeader hdr;
};

struct UnkObj_020472b8 {
    u8 pad0[4];
    void *f4;
    u8 pad8[4];
    u32 fc;
    u32 f10;
    u8 pad14[0x3194 - 0x14];
    u8 f3194[0x31a8 - 0x3194];
    u32 f31a8;
    u8 pad31ac[0x31b8 - 0x31ac];
    u32 f31b8;
    u8 pad31bc[0x31c8 - 0x31bc];
    u32 f31c8;
    WMParentParam *f31cc;
    u8 f31d0;
    u8 f31d1;
    u8 f31d2;
    u8 f31d3;
    u8 f31d4;
    u8 pad31d5[3];
    u8 f31d8;
    u8 f31d9;
};

struct UnkStruct_wlhost {
    u32 vt;
    u32 h;
    u32 f8;
    u32 fc;
    s32 f10;
    u8 pad14[0x3190 - 0x14];
    u32 f3190;
    u8 sub[0x31a8 - 0x3194];
    u32 f31a8;
    s32 f31ac;
    s32 f31b0;
    s32 f31b4;
    u32 f31b8;
    u32 f31bc;
    u32 f31c0;
    u32 f31c4;
    u32 f31c8;
    u32 f31cc;
    u8 f31d0;
    u8 f31d1;
    u8 f31d2;
    u8 f31d3;
    u8 f31d4;
    u8 f31d5;
    u8 f31d6;
    u8 f31d7;
    u8 f31d8;
    u8 pad31d9[3];
    u32 f31dc;
};

struct UnkEvent_020480c0 {
    u8 pad0[2];
    u16 err;
    u8 pad4[4];
    u16 type;
    u8 fa[6];
    u16 f10;
};

struct UnkEvent_020483ac {
    u8 pad0[2];
    u16 err;
    u16 type;
    u16 port;
    u8 pad8[4];
    NetPacketHeader *data;
    u16 size;
    u16 aid;
};

struct UnkMsg_02047778 {
    u8 pad0[2];
    u16 code;
    u8 pad4[4];
    u16 f8;
    u16 fa;
};

struct UnkStruct_wlmsg_WirelessHostLink_OnChildrenDisconnected {
    u16 unk0;
    u16 code;
};

struct UnkStruct_wlmsg_WirelessHostLink_OnDisabled {
    u16 unk0;
    u16 code;
};

struct UnkStruct_wlmsg_WirelessHostLink_OnEntrySet {
    u16 unk0;
    u16 code;
};

struct UnkStruct_wlmsg_WirelessHostLink_OnGameInfoSet {
    u16 unk0;
    u16 code;
};

struct UnkStruct_wlmsg_WirelessHostLink_OnIndication {
    u16 unk0;
    u16 code;
    u16 sub;
};

struct UnkStruct_wlmsg_WirelessHostLink_OnMpEnded {
    u16 unk0;
    u16 code;
};

struct UnkMsg_020482cc {
    u8 pad0[2];
    u16 code;
    u16 type;
};

struct UnkStruct_wlmsg_WirelessHostLink_OnMpFrequencySet {
    u16 unk0;
    u16 code;
};

struct UnkStruct_wlmsg_WirelessHostLink_OnParentEnded {
    u16 unk0;
    u16 code;
};

struct UnkStruct_wlmsg_WirelessHostLink_OnParentParameterSet {
    u16 unk0;
    u16 code;
};

struct UnkStruct_wlmsg_WirelessHostLink_OnPoweredOff {
    u16 unk0;
    u16 code;
};

struct UnkStruct_wlmsg_WirelessHostLink_OnReset {
    u16 unk0;
    u16 code;
};

struct UnkStruct_wlmsg_WirelessHostLink_OnWmInitialized {
    u16 unk0;
    u16 code;
};

struct UnkInfo_0204783c {
    u8 pad0[0x38];
    u16 f38;
};

struct UnkObj_0204783c {
    u8 pad0[0xc];
    u32 fc;
    u32 f10;
    u8 pad14[0x3190 - 0x14];
    void *f3190;
    u8 pad3194[0x31a8 - 0x3194];
    u32 f31a8;
    s32 f31ac;
    u32 f31b0;
    u32 f31b4;
    u8 pad31b8[0x31c4 - 0x31b8];
    u32 f31c4;
    u32 f31c8;
    WMParentParam *f31cc;
    u8 pad31d0[0x31d6 - 0x31d0];
    u8 f31d6;
    u8 pad31d7[0x31dc - 0x31d7];
    UnkInfo_0204783c *f31dc;
};

struct UnkStruct_020470d0 {
    void *vtbl;
    u8 pad4[4];
    u32 unk8;
    u8 padc[0x3194 - 0xc];
    u8 unk3194[0x31bc - 0x3194];
    u32 unk31bc;
    u32 unk31c0;
    u32 unk31c4;
    u32 unk31c8;
    u32 unk31cc;
};

struct UnkStruct_0204706c {
    void *vtbl;
    u8 pad4[4];
    u32 unk8;
    u8 padc[0x3194 - 0xc];
    u8 unk3194[0x31bc - 0x3194];
    u32 unk31bc;
    u32 unk31c0;
    u32 unk31c4;
    u32 unk31c8;
    u32 unk31cc;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 WirelessHostLink_vtable[];
extern WirelessHostLink *gWirelessHostLink;

WirelessHostLink *WirelessHostLink_ctor(WirelessHostLink *p, u32 a, u32 b, u32 c);
UnkStruct_0204706c *WirelessHostLink_dtor(UnkStruct_0204706c *o);
UnkStruct_020470d0 *WirelessHostLink_deletingDtor(UnkStruct_020470d0 *o);
s32 WirelessHostLink_GetLinkLevel(s32 p0);
s32 WirelessHostLink_IsFinished(s32 p0);
void WirelessHostLink_RequestInit(s32 p0, s32 p1, s32 p2);
void WirelessHostLink_RequestStartParent(s32 p0);
void WirelessHostLink_Shutdown(s32 p0);
void WirelessHostLink_RequestCloseEntry(s32 p0);
void WirelessHostLink_RequestOpenEntry(s32 p0);
s32 WirelessHostLink_GetGameInfo(s32 p0);
void WirelessHostLink_RequestUpdateGameInfo(s32 p0);
void WirelessHostLink_RequestSetMpFrequency(s32 p0, s32 p1);
void WirelessHostLink_SendData(void *o, const void *src, u32 size, u32 x);
void WirelessHostLink_SendPacket(s32 p0, u8 *p1, s32 p2, s32 p3);
s32 WirelessHostLink_IsEntryClosed(s32 p0);
void WirelessHostLink_HandleMessage(UnkObj_020472b8 *o, UnkMsg_020472b8 *m);
void WirelessHostLink_Update(WirelessHostLink *o);
void WirelessHostLink_OnWmInitialized(UnkStruct_wlmsg_WirelessHostLink_OnWmInitialized *msg);
void WirelessHostLink_OnChannelMeasured(UnkMsg_02047778 *m);
void WirelessHostLink_StartWireless(UnkObj_0204783c *o, BOOL a1, u16 a2);
void WirelessHostLink_OnParentParameterSet(UnkStruct_wlmsg_WirelessHostLink_OnParentParameterSet *msg);
void WirelessHostLink_OnParentEvent(s32 p0);
void WirelessHostLink_StopWireless(WirelessHostLink *p);
void WirelessHostLink_OnChildrenDisconnected(UnkStruct_wlmsg_WirelessHostLink_OnChildrenDisconnected *msg);
void WirelessHostLink_OnMpEnded(UnkStruct_wlmsg_WirelessHostLink_OnMpEnded *msg);
void WirelessHostLink_OnParentEnded(UnkStruct_wlmsg_WirelessHostLink_OnParentEnded *msg);
void WirelessHostLink_OnPoweredOff(UnkStruct_wlmsg_WirelessHostLink_OnPoweredOff *msg);
void WirelessHostLink_OnDisabled(UnkStruct_wlmsg_WirelessHostLink_OnDisabled *msg);
void WirelessHostLink_OnReset(UnkStruct_wlmsg_WirelessHostLink_OnReset *msg);
void WirelessHostLink_OnEntrySet(UnkStruct_wlmsg_WirelessHostLink_OnEntrySet *msg);
void WirelessHostLink_OnGameInfoSet(UnkStruct_wlmsg_WirelessHostLink_OnGameInfoSet *msg);
void WirelessHostLink_OnMpFrequencySet(UnkStruct_wlmsg_WirelessHostLink_OnMpFrequencySet *msg);
void WirelessHostLink_OnDataSent(u8 *p0);
void WirelessHostLink_OnIndication(UnkStruct_wlmsg_WirelessHostLink_OnIndication *msg);
void WirelessHostLink_HandleParentEvent(UnkStruct_wlhost *p, UnkEvent_020480c0 *ev);
void WirelessHostLink_OnMpEvent(UnkMsg_020482cc *m);
void WirelessHostLink_OnPortReceive(s32 p0);
void WirelessHostLink_HandlePortReceive(UnkStruct_wlhost *p, UnkEvent_020483ac *ev);
s32 WirelessHostLink_GetWmError(s32 p0);
BOOL WirelessHostLink_Transmit(UnkStruct_wlhost *p, NetPacketHeader *m, u32 flag);
void WirelessHostLink_ForceError(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_WIRELESSHOSTLINK_H */
