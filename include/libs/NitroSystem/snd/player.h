#ifndef LIBS_NITROSYSTEM_SND_PLAYER_H
#define LIBS_NITROSYSTEM_SND_PLAYER_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSystem/fnd/list.h"
#include "libs/NitroSystem/snd/fader.h"

typedef struct NNSFndLink NNSFndLink;
typedef struct NNSFndList NNSFndList;
typedef struct NNSSndFader NNSSndFader;
typedef struct NNSSndHandle NNSSndHandle;
typedef struct NNSSndHeap NNSSndHeap;
typedef struct NNSSndPlayer NNSSndPlayer;
typedef struct NNSSndPlayerHeap NNSSndPlayerHeap;
typedef struct NNSSndSeqPlayer NNSSndSeqPlayer;
typedef struct UnkPlayer_020c699c UnkPlayer_020c699c;
typedef struct UnkStruct_020c676c UnkStruct_020c676c;
typedef struct W44HeapList W44HeapList;
typedef struct W44Player_NNSi_SndPlayerAllocHeap W44Player_NNSi_SndPlayerAllocHeap;
typedef struct W44Player_ShutdownPlayer_player W44Player_ShutdownPlayer_player;

struct NNSSndHandle {
    /* 000 */ struct NNSSndSeqPlayer *player;
};

struct NNSSndPlayer {
    /* 000 */ NNSFndList playerList;  /* active NNSSndSeqPlayer, link offset 0x0c */
    /* 00c */ NNSFndList heapList;  /* free NNSSndPlayerHeap, link offset 0 */
    /* 018 */ u32 playableSeqCount;  /* 0x18 = 0x02126820, set from a u16 */
    /* 01c */ u32 allocatableChannels;  /* 0x1c = 0x02126824, 0 means no restriction */
    /* 020 */ u8 volume;  /* 0x20 = 0x02126828, 0..127 */
    /* 021 */ u8 pad_21[3];
};

struct NNSSndPlayerHeap {
    /* 000 */ NNSFndLink link;
    /* 008 */ struct NNSSndHeap *heap;  /* null until NNS_SndHeapCreate worked */
    /* 00c */ NNSSndSeqPlayer *player;  /* user, null while free */
    /* 010 */ u32 playerNo;  /* index in sPlayer */
    /* 014 */ u8 buffer[];  /* memory of the heap */
};

struct NNSSndSeqPlayer {
    /* 000 */ NNSSndHandle *handle;  /* (off.) handle that owns this player */
    /* 004 */ struct NNSSndPlayer *player;  /* player whose list holds it */
    /* 008 */ struct NNSSndPlayerHeap *heap;  /* heap taken by NNSi_SndPlayerAllocHeap */
    /* 00c */ NNSFndLink playerLink;  /* link in NNSSndPlayer.playerList */
    /* 014 */ NNSFndLink prioLink;  /* link in sPrioList or sFreeList */
    /* 01c */ NNSSndFader fader;
    /* 02c */ u8 state;  /* SndSeqPlayerState */
    /* 02d */ u8 startFlag;  /* ARM7 has processed the prepare command */
    /* 02e */ u8 pauseFlag;  /* only cleared here; the pause function is not linked */
    /* 02f */ u8 prepareFlag;  /* SND_StartPreparedSeq is still to be sent */
    /* 030 */ u32 commandTag;  /* tag of the prepare command, tested by SND_IsFinishedCommandTag */
    /* 034 */ u16 seqType;  /* SndSeqType */
    /* 036 */ u16 pad_36;
    /* 038 */ u16 seqNo;  /* sequence number or sequence archive number */
    /* 03a */ u16 seqArcIndex;  /* index in the sequence archive */
    /* 03c */ u8 playerNo;  /* ARM7 player number, equals the array index */
    /* 03d */ u8 prio;  /* both lists are sorted by it */
    /* 03e */ s16 volume;  /* last volume sent, in 0.1 dB */
    /* 040 */ u8 initVolume;  /* 0..127, from the sequence info */
    /* 041 */ u8 extVolume;  /* 0..127, NNS_SndPlayerSetVolume */
    /* 042 */ u8 pad_42[2];
};

struct UnkStruct_020c676c { u8 pad[0x34]; u16 mode; u16 pad36; u16 x; u16 y; u8 id; u8 pad3d[3]; u8 b40; u8 b41; };

struct W44Player_NNSi_SndPlayerAllocHeap {
    struct W44Player_NNSi_SndPlayerAllocHeap **handle;
    struct W44HeapList *list;
    NNSSndSeqPlayer *node;
    u8 padc[0x2c - 0xc];
    u8 active;
    u8 pad2d[0x3c - 0x2d];
    u8 id;
    u8 prio;
    u8 pad3e[0x44 - 0x3e];
};

struct W44HeapList {
    u8 list0[8];
    u16 count;
    u16 padA;
    u8 list1[0xc];
    u32 max;
    u32 f1c;
    u8 prio;
    u8 pad21[3];
};

struct UnkPlayer_020c699c {
    void *handle;
    u8 pad4[0x3d - 4];
    u8 prio;
};

struct W44Player_ShutdownPlayer_player {
    struct W44Player_ShutdownPlayer_player **handle;
    struct W44HeapList *list;
    NNSSndPlayerHeap *node;
    u8 padc[0x2c - 0xc];
    u8 active;
    u8 pad2d[0x3c - 0x2d];
    u8 id;
    u8 prio;
    u8 pad3e[0x44 - 0x3e];
};

#ifdef __cplusplus
extern "C" {
#endif

extern const s16 SNDi_DecibelTable[];
extern u8 sFreeList[];
extern u8 sPrioList[];
extern NNSSndSeqPlayer sSeqPlayer[];
extern u8 sPlayer[];
extern u8 data_02126820[];
extern u8 data_02126824[];
extern u8 data_02126828[];

void NNS_SndPlayerSetPlayerVolume(s32 p0, s32 p1);
void NNS_SndPlayerSetPlayableSeqCount(s32 p0, s32 p1);
void NNS_SndPlayerSetAllocatableChannel(s32 p0, s32 p1);
BOOL NNS_SndPlayerCreateHeap(u32 idx, void *heap, u32 size);
void NNS_SndPlayerStopSeq(u8 *p0, s32 p1);
void NNS_SndPlayerStopSeqAll(u32 arg);
void NNS_SndHandleInit(u8 *p0);
void NNS_SndHandleReleaseSeq(UnkStruct_020c676c *volatile *h);
void NNS_SndPlayerSetVolume(UnkStruct_020c676c *volatile *h, u8 v);
void NNS_SndPlayerSetInitialVolume(UnkStruct_020c676c *volatile *h, u8 v);
void NNS_SndPlayerSetChannelPriority(UnkStruct_020c676c *volatile *h, s32 a);
void NNS_SndPlayerSetTrackPitch(UnkStruct_020c676c *volatile *h, s32 a, s32 b);
void NNS_SndPlayerSetTempoRatio(UnkStruct_020c676c *volatile *h, s32 a);
void NNS_SndPlayerSetSeqNo(UnkStruct_020c676c *volatile *h, u16 x);
void NNS_SndPlayerSetSeqArcNo(UnkStruct_020c676c *volatile *h, u16 x, u16 y);
void NNSi_SndPlayerInit(void);
void NNSi_SndPlayerMain(void);
UnkPlayer_020c699c *NNSi_SndPlayerAllocSeqPlayer(UnkPlayer_020c699c **handle, int idx, int prio);
void NNSi_SndPlayerFreeSeqPlayer(s32 p0);
void NNSi_SndPlayerStartSeq(u8 *p0, s32 p1, s32 p2, s32 p3);
void NNSi_SndPlayerStopSeq(s32 p0, s32 p1);
void *NNSi_SndPlayerAllocHeap(int idx, W44Player_NNSi_SndPlayerAllocHeap *player);
void InitPlayer(u8 *p0);
void InsertPlayerList(NNSFndList *h, NNSSndSeqPlayer *p);
void InsertPrioList(NNSSndSeqPlayer *p);
void ForceStopSeq(s32 p0);
s32 AllocSeqPlayer(s32 p0);
void ShutdownPlayer_player(W44Player_ShutdownPlayer_player *p);
void PlayerHeapDisposeCallback(u8 *p0);
void SetPlayerPriority(u8 *p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_SND_PLAYER_H */
