#ifndef GAME_NETWORK_WIRELESSCLIENTLINK_H
#define GAME_NETWORK_WIRELESSCLIENTLINK_H

#include <nitro/types.h>
#include "base.h"
#include "game/Menu/FrontEnd.h"
#include "game/Network/NetLink.h"
#include "libs/DWC/ac/ac_callback.h"

typedef struct NetGameInfo NetGameInfo;
typedef struct NetLink NetLink;
typedef struct NetPacketHeader NetPacketHeader;
typedef struct UnkBss_020466b4 UnkBss_020466b4;
typedef struct UnkEnt_020462b8 UnkEnt_020462b8;
typedef struct UnkEvt_02045798 UnkEvt_02045798;
typedef struct UnkHdr_02045798 UnkHdr_02045798;
typedef struct UnkInfo_02046c30 UnkInfo_02046c30;
typedef struct UnkMsg_020465d8 UnkMsg_020465d8;
typedef struct UnkMsg_020466b4 UnkMsg_020466b4;
typedef struct UnkMsg_0204695c UnkMsg_0204695c;
typedef struct UnkMsg_02046b08 UnkMsg_02046b08;
typedef struct UnkObj_02045798 UnkObj_02045798;
typedef struct UnkObj_020462b8 UnkObj_020462b8;
typedef struct UnkPkt_02045798 UnkPkt_02045798;
typedef struct UnkStruct_020454f4 UnkStruct_020454f4;
typedef struct UnkStruct_wlbss UnkStruct_wlbss;
typedef struct UnkStruct_wlchild UnkStruct_wlchild;
typedef struct UnkStruct_wlmsg_WirelessClientLink_OnDisabled UnkStruct_wlmsg_WirelessClientLink_OnDisabled;
typedef struct UnkStruct_wlmsg_WirelessClientLink_OnDisconnectDone UnkStruct_wlmsg_WirelessClientLink_OnDisconnectDone;
typedef struct UnkStruct_wlmsg_WirelessClientLink_OnMpEnded UnkStruct_wlmsg_WirelessClientLink_OnMpEnded;
typedef struct UnkStruct_wlmsg_WirelessClientLink_OnPoweredOff UnkStruct_wlmsg_WirelessClientLink_OnPoweredOff;
typedef struct UnkStruct_wlmsg_WirelessClientLink_OnReset UnkStruct_wlmsg_WirelessClientLink_OnReset;
typedef struct UnkStruct_wlmsg_WirelessClientLink_OnScanEnded UnkStruct_wlmsg_WirelessClientLink_OnScanEnded;
typedef struct UnkStruct_wlmsg_WirelessClientLink_OnWmInitialized UnkStruct_wlmsg_WirelessClientLink_OnWmInitialized;
typedef struct WMBssDesc WMBssDesc;
typedef struct WirelessClientLink WirelessClientLink;
typedef struct WirelessHostEntry WirelessHostEntry;

typedef enum WirelessClientMessage {
    WIRELESS_CLIENT_MSG_INIT = 0,
    WIRELESS_CLIENT_MSG_SHUTDOWN = 1,
    WIRELESS_CLIENT_MSG_RESTART_SCAN = 2,
    WIRELESS_CLIENT_MSG_CONNECT = 3,
    WIRELESS_CLIENT_MSG_DISCONNECT = 4,
    WIRELESS_CLIENT_MSG_SEND_DATA = 5,
    WIRELESS_CLIENT_MSG_SEND_UNRELIABLE = 7,
    WIRELESS_CLIENT_MSG_SEND_RELIABLE = 8
} WirelessClientMessage;

struct WirelessHostEntry {
    /* 000 */ u32 lastSeenFrame;  /* dropped after 900 frames */
    /* 004 */ s32 id;
    /* 008 */ WMBssDesc bss;  /* size c0: +04 BSSID, +44 ggid, +48 tgid, +4b attribute (bit 0 entry open, bit 1 multiboot), +50 NetGameInfo */
};

struct WirelessClientLink {
    /* 000 */ NetLink base;
    /* 31a8 */ s32 wmError;  /* first error, 0 = none */
    /* 31ac */ void *wmWork;  /* f00 */
    /* 31b0 */ void *scanBuffer;  /* 400 */
    /* 31b4 */ void *recvBuffer;
    /* 31b8 */ void *sendBuffer;
    /* 31bc */ NetGameInfo hostGameInfo;  /* last beacon of the host we are connected to */
    /* 322c */ u8 isHostsChanged;
    /* 322d */ u8 pad_322d[0x3];
    /* 3230 */ WirelessHostEntry hosts[16];
    /* 3eb0 */ WirelessHostEntry *hostList[16];  /* used entries first */
    /* 3ef0 */ s32 hostCount;
    /* 3ef4 */ s32 selectedHostIndex;  /* index in hostList, set with selectedHostId; the iterator belongs to the caller */
    /* 3ef8 */ s32 selectedHostId;
    /* 3efc */ WMBssDesc *connectBss;  /* c0 */
    /* 3f00 */ s32 lastHostId;  /* starts at the frame counter */
    /* 3f04 */ s32 aid;  /* own id */
    /* 3f08 */ s32 pendingSends;
    /* 3f0c */ u32 unk_3f0c;  /* 1 */
    /* 3f10 */ u16 parentTgid;  /* download-play child: boot tgid + 1 */
    /* 3f12 */ u8 isDisconnected;
    /* 3f13 */ u8 hasConnectFailed;
    /* 3f14 */ u8 isShuttingDown;
    /* 3f15 */ u8 isFinished;
    /* 3f16 */ u8 isWmInited;
    /* 3f17 */ u8 isTgidFiltered;
    /* 3f18 */ u8 isScanRepeated;
    /* 3f19 */ u8 isScanPending;
};

struct UnkStruct_wlbss {
    u32 f0;
    u32 f4;
    u8 f8[0xc0];
};

struct UnkStruct_wlchild {
    u32 vt;
    u32 h;
    u32 f8;
    u32 fc;
    s32 f10;
    u8 pad14[0x3190 - 0x14];
    u32 f3190;
    u8 sub[0x31a8 - 0x3194];
    u32 f31a8;
    u32 f31ac;
    u32 f31b0;
    u32 f31b4;
    u32 f31b8;
    u8 f31bc[0x70];
    u8 f322c;
    u8 pad322d[3];
    UnkStruct_wlbss buf[16];
    UnkStruct_wlbss *ptrs[16];
    u32 f3ef0;
    u8 pad3ef4[8];
    u32 f3efc;
    u32 f3f00;
    u32 f3f04;
    u32 f3f08;
    u32 f3f0c;
    u16 f3f10;
    u8 f3f12;
    u8 f3f13;
    u8 f3f14;
    u8 f3f15;
    u8 f3f16;
    u8 f3f17;
    u8 f3f18;
    u8 f3f19;
};

struct UnkInfo_02046c30 {
    u8 pad0[4];
    u8 mac[6];
    u8 pada[0x44 - 0xa];
    u32 f44;
    u16 f48;
};

struct UnkEnt_020462b8 {
    u8 pad0[4];
    u32 f4;
    u8 data8[0xc0];
};

struct UnkObj_020462b8 {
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
};

struct UnkMsg_0204695c {
    u16 f0;
    u16 f2;
    u8 pad4[4];
    u16 f8;
    u16 fa;
};

struct UnkHdr_02045798 {
    u32 type : 8;
    u32 a : 4;
    u32 b : 4;
    u32 size : 16;
};

struct UnkPkt_02045798 {
    UnkHdr_02045798 hdr;
    u8 data[1];
};

struct UnkEvt_02045798 {
    u16 len;
    u16 type;
    UnkPkt_02045798 pkt;
};

struct UnkObj_02045798 {
    u8 pad0[4];
    void *f4;
    u8 pad8[4];
    u32 fc;
    u32 f10;
    u8 pad14[0x3194 - 0x14];
    u8 heap[0x31a8 - 0x3194];
    u32 f31a8;
    u8 pad31ac[0x322c - 0x31ac];
    u8 f322c;
    u8 pad322d[3];
    u8 buf[16][0xc8];
    u8 *bufp[16];
    u32 f3ef0;
    u8 pad3ef4[0x3f04 - 0x3ef4];
    u32 f3f04;
    s32 f3f08;
    u8 pad3f0c[0x3f12 - 0x3f0c];
    u8 f3f12;
    u8 f3f13;
    u8 f3f14;
    u8 pad3f15[3];
    u8 f3f18;
};

struct UnkBss_020466b4 {
    u16 f0;
    u8 pad2[0x3c - 2];
    u16 f3c;
    u8 pad3e[2];
    u16 f40;
    u8 pad42[2];
    u32 f44;
    u16 f48;
    u8 f4a;
};

struct UnkMsg_020466b4 {
    u16 f0;
    u16 f2;
    u8 pad4[4];
    u16 f8;
    u8 pada[4];
    u16 fe;
    UnkBss_020466b4 *f10[1];
};

struct UnkStruct_wlmsg_WirelessClientLink_OnDisabled {
    u16 unk0;
    u16 code;
};

struct UnkStruct_wlmsg_WirelessClientLink_OnDisconnectDone {
    u16 unk0;
    u16 code;
};

struct UnkMsg_020465d8 {
    u8 pad0[2];
    u16 code;
    u16 type;
    u8 pad6[0x1c - 6];
    u8 data[0x70];
};

struct UnkStruct_wlmsg_WirelessClientLink_OnMpEnded {
    u16 unk0;
    u16 code;
};

struct UnkMsg_02046b08 {
    u8 pad0[2];
    u16 code;
    u16 type;
};

struct UnkStruct_wlmsg_WirelessClientLink_OnPoweredOff {
    u16 unk0;
    u16 code;
};

struct UnkStruct_wlmsg_WirelessClientLink_OnReset {
    u16 unk0;
    u16 code;
};

struct UnkStruct_wlmsg_WirelessClientLink_OnScanEnded {
    u16 unk0;
    u16 code;
};

struct UnkStruct_wlmsg_WirelessClientLink_OnWmInitialized {
    u16 unk0;
    u16 code;
};

struct UnkStruct_020454f4 {
    void *vtbl;
    u8 pad4[4];
    u32 unk8;
    u8 padc[0x3194 - 0xc];
    u8 unk3194[0x31ac - 0x3194];
    u32 unk31ac;
    u32 unk31b0;
    u32 unk31b4;
    u32 unk31b8;
    u8 pad31bc[0x3efc - 0x31bc];
    u32 unk3efc;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sNetSendDelay;
extern u8 WirelessClientLink_vtable[];
extern u8 data_021082a0;
extern u8 data_021082b0;
extern WirelessClientLink *gWirelessClientLink;

WirelessClientLink *WirelessClientLink_ctor(WirelessClientLink *p, u32 a, u32 b, u32 c);
UnkStruct_020454f4 *WirelessClientLink_dtor(UnkStruct_020454f4 *o);
UnkStruct_020454f4 *WirelessClientLink_deletingDtor(UnkStruct_020454f4 *o);
s32 WirelessClientLink_GetLinkLevel(s32 p0);
s32 WirelessClientLink_IsFinished(s32 p0);
void WirelessClientLink_RequestInit(s32 p0);
void WirelessClientLink_Shutdown(s32 p0);
void WirelessClientLink_RequestConnect(s32 p0, s32 p1);
void WirelessClientLink_RequestDisconnect(s32 p0);
void WirelessClientLink_SendData(void *o, const void *src, u32 size, u32 x);
void WirelessClientLink_SendPacket(s32 p0, u8 *p1, s32 p2, s32 p3);
BOOL WirelessClientLink_GetFirstHost(WirelessClientLink *o, u32 *idx, void *buf, u32 *out4, u8 *outA, u8 *outB);
BOOL WirelessClientLink_GetNextHost(WirelessClientLink *o, u32 *idx, void *buf, u32 *out4, u8 *outA, u8 *outB);
void WirelessClientLink_HandleMessage(UnkObj_02045798 *o, const UnkEvt_02045798 *e);
void WirelessClientLink_Update(WirelessClientLink *o);
BOOL WirelessClientLink_InitWm(WirelessClientLink *p);
void WirelessClientLink_OnWmInitialized(UnkStruct_wlmsg_WirelessClientLink_OnWmInitialized *msg);
void WirelessClientLink_StopWireless(WirelessClientLink *o, s32 wait);
void WirelessClientLink_OnMpEnded(UnkStruct_wlmsg_WirelessClientLink_OnMpEnded *msg);
void WirelessClientLink_OnDisconnectDone(UnkStruct_wlmsg_WirelessClientLink_OnDisconnectDone *msg);
void WirelessClientLink_OnScanEnded(UnkStruct_wlmsg_WirelessClientLink_OnScanEnded *msg);
void WirelessClientLink_OnPoweredOff(UnkStruct_wlmsg_WirelessClientLink_OnPoweredOff *msg);
void WirelessClientLink_OnDisabled(UnkStruct_wlmsg_WirelessClientLink_OnDisabled *msg);
void WirelessClientLink_OnReset(UnkStruct_wlmsg_WirelessClientLink_OnReset *msg);
void WirelessClientLink_ConnectToHost(UnkObj_020462b8 *o, u32 id);
void WirelessClientLink_OnConnect(s32 p0);
void WirelessClientLink_OnDataSent(u8 *p0);
void WirelessClientLink_OnIndication(UnkMsg_020465d8 *m);
void WirelessClientLink_HandleScan(WirelessClientLink *o, UnkMsg_020466b4 *m);
void WirelessClientLink_HandleConnect(WirelessClientLink *o, UnkMsg_0204695c *m);
void WirelessClientLink_OnMpEvent(UnkMsg_02046b08 *m);
void WirelessClientLink_OnPortReceive(u8 *p0);
s32 WirelessClientLink_GetWmError(s32 p0);
void WirelessClientLink_AddHost(UnkStruct_wlchild *p, UnkInfo_02046c30 *info, u32 a);
void WirelessClientLink_StartScan(WirelessClientLink *p);
void WirelessClientLink_OnScan(s32 p0);
BOOL WirelessClientLink_Transmit(WirelessClientLink *p, NetPacketHeader *m, u32 flag);
void WirelessClientLink_ForceError(WirelessClientLink *g);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_WIRELESSCLIENTLINK_H */
