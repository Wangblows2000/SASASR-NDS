#ifndef GAME_NETWORK_MULTIBOOTPARENT_H
#define GAME_NETWORK_MULTIBOOTPARENT_H

#include <nitro/types.h>
#include "base.h"
#include "game/Network/WfcLink.h"
#include "libs/NitroSDK/mb/types.h"

typedef struct MBUserInfo MBUserInfo;
typedef struct MultibootChildInfo MultibootChildInfo;
typedef struct MultibootChildMasks MultibootChildMasks;
typedef struct MultibootParent MultibootParent;
typedef struct NetHeap NetHeap;
typedef struct NetPacketFriendData NetPacketFriendData;
typedef struct NetPacketHeader NetPacketHeader;
typedef struct UnkArg_020408e8 UnkArg_020408e8;
typedef struct UnkStruct_02040d84 UnkStruct_02040d84;

typedef enum MultibootState {
    MULTIBOOT_STATE_STOP = 0,
    MULTIBOOT_STATE_IDLE = 1,
    MULTIBOOT_STATE_ENTRY = 2,
    MULTIBOOT_STATE_DATA_SENDING = 3,
    MULTIBOOT_STATE_REBOOTING = 4,
    MULTIBOOT_STATE_COMPLETE = 5,
    MULTIBOOT_STATE_CANCEL = 6,
    MULTIBOOT_STATE_ERROR = 7
} MultibootState;

typedef enum MultibootChildState {
    MULTIBOOT_CHILD_NONE = 0,
    MULTIBOOT_CHILD_CONNECTING = 1,
    MULTIBOOT_CHILD_REQUEST = 2,
    MULTIBOOT_CHILD_ENTRY = 3,
    MULTIBOOT_CHILD_DOWNLOADING = 4,
    MULTIBOOT_CHILD_BOOTABLE = 5,
    MULTIBOOT_CHILD_REBOOT = 6
} MultibootChildState;

struct MultibootChildInfo {
    /* 000 */ MBUserInfo user;  /* from MB_CommGetChildUser */
    /* 016 */ u8 macAddress[6];
    /* 01c */ u16 playerNo;  /* aid */
};

struct MultibootChildMasks {
    /* 000 */ u16 state;  /* MultibootState */
    /* 002 */ u16 connected;
    /* 004 */ u16 requested;
    /* 006 */ u16 entry;  /* accepted, waits for the download */
    /* 008 */ u16 downloading;
    /* 00a */ u16 bootable;
    /* 00c */ u16 rebooting;
};

struct MultibootParent {
    /* 000 */ MultibootChildMasks masks;
    /* 00e */ MultibootChildInfo children[1];  /* index child - 1; only one child is allowed */
    /* 02c */ void *work;  /* MB work, b100 bytes from the net heap */
    /* 030 */ void *segment;  /* boot segment, 10000 bytes from heap 2 */
    /* 034 */ NetHeap *heap;
    /* 038 */ u16 tgid;  /* the wireless host uses tgid + 1 (WirelessHostLink_StartWireless) */
    /* 03a */ u16 pad_3a;
};

struct NetPacketFriendData {
    /* 000 */ NetPacketHeader header;
    /* 004 */ u8 friendData[12];
};

struct UnkStruct_02040d84 {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
};

struct UnkArg_020408e8 {
    u32 f0;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kMultibootGameInfo;
extern u8 sMultibootParent[];
extern u64 sMultibootVolatileCounter;
extern u16 sMultibootTitle[];
extern u16 sMultibootIntroduction[];

MultibootParent *MultibootParent_ctor(MultibootParent *o, s32 heap);
s32 MultibootParent_dtor(u8 *p0);
void MultibootParent_Init(MultibootParent *o, u32 a1, u16 a2, const u16 *s1, const u16 *s2, const u16 *nick, u32 nickLen);
void MultibootParent_ParentStateCallback(s32 p0, s32 p1, s32 p2);
BOOL MultibootParent_RegisterFile(MultibootParent *p, UnkArg_020408e8 *a);
void MultibootParent_KickChild(MultibootParent *p, u32 ch);
void MultibootParent_StartDownloadAll(MultibootParent *p);
void MultibootParent_Cancel(u8 *p0);
void MultibootParent_OnParentState(MultibootParent *p, u16 aid, u32 event, NetPacketFriendData *arg);
s32 MultibootParent_GetState(u8 *p0);
s32 MultibootParent_GetChildState(UnkStruct_02040d84 *p, u32 ch);
MultibootChildInfo *MultibootParent_GetChildInfo(MultibootParent *p, s32 i);
BOOL MultibootParent_HasChildWithMacAddress(MultibootParent *p, const u8 *mac);
BOOL MultibootParent_Update(MultibootParent *p, u32 arg);
void MultibootParent_SendVolatileData(s32 a);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_MULTIBOOTPARENT_H */
