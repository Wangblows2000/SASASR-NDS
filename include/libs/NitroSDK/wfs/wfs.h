#ifndef LIBS_NITROSDK_WFS_WFS_H
#define LIBS_NITROSDK_WFS_WFS_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkCtx_020486e4 UnkCtx_020486e4;
typedef struct UnkEvent_020486e4 UnkEvent_020486e4;
typedef struct UnkStruct_020485e8 UnkStruct_020485e8;
typedef struct UnkStruct_02048634 UnkStruct_02048634;
typedef struct UnkStruct_02048634_s UnkStruct_02048634_s;
typedef struct UnkStruct_02117860 UnkStruct_02117860;
typedef struct UnkStruct_02117ca0 UnkStruct_02117ca0;
typedef struct UnkStruct_02117e20 UnkStruct_02117e20;
typedef struct WFSiPacket WFSiPacket;
typedef struct WFSiPeer WFSiPeer;

struct WFSiPacket {
    /* 000 */ void *buffer;
    /* 004 */ s32 size;
    /* 008 */ u32 mask;
};

struct WFSiPeer {
    /* 000 */ u32 aid;
    /* 004 */ u8 mac[6];
};

struct UnkStruct_02117860 {
    u32 unk0;
    void (*cb)(u32);
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 rest : 26;
    UnkStruct_02117860 *self;
    u8 *(*alloc)(UnkStruct_02117860 *, u32, u32);
    void (*free)(UnkStruct_02117860 *, void *);
    void *(*heapAlloc)(u32, u32, u32);
    u32 heapArg;
    void (*fn20)(void *, u32, void *);
    void *unk24;
    void *unk28;
    void *unk2c;
    u8 pad30[0x3c - 0x30];
    u32 unk3c;
    u8 pad40[0x5c8 - 0x40];
    u16 unk5c8;
};

struct UnkStruct_02117e20 {
    u8 pad0[8];
    u16 unk8;
};

struct UnkStruct_020485e8 {
    u8 pad0[0x18];
    u8 *(*alloc)(u32, u32, u32);
    u32 unk1c;
};

struct UnkStruct_02117ca0 {
    u8 pad0[0x34];
    u16 unk34;
    u16 unk36;
};

struct UnkCtx_020486e4 {
    u8 pad0[8];
    u32 b0 : 1;
    u32 ready : 1;
    u32 b2 : 1;
    u32 active : 1;
    u32 busy : 1;
    u8 padc[0x20 - 0xc];
    void (*cb)(u32 arg, s32 kind, void *info);
    u32 arg;
    u8 pad28[0x3c - 0x28];
    u32 port;
    u8 buf[0x474 - 0x40];
    u16 f474;
    u16 f476;
    u8 pad478[0x5c8 - 0x478];
    u16 f5c8;
};

struct UnkEvent_020486e4 {
    u8 pad0[4];
    u16 type;
    u8 pad6[0xc - 6];
    u32 data;
    u16 size;
    u16 aid;
    u8 mac[6];
    u8 pad1a[2];
    UnkCtx_020486e4 *ctx;
};

struct UnkStruct_02048634_s {
    u8 pad0[8];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 rest : 27;
    u8 padc[0x20 - 0xc];
    void (*fn20)(u32, u32, WFSiPacket *);
    u32 unk24;
    u8 pad28[0x3c - 0x28];
    u32 unk3c;
    u8 data40[0x474 - 0x40];
    u16 unk474;
    u16 unk476;
    u8 pad478[0x5c8 - 0x478];
    u16 unk5c8;
};

struct UnkStruct_02048634 {
    u8 pad0[0x20];
    UnkStruct_02048634_s *s;
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkStruct_02117860 sWFSiWork;
extern u8 data_0211786c[];
extern UnkStruct_02117ca0 data_02117ca0;
extern u8 data_02117d80[];
extern UnkStruct_02117e20 data_02117e20;

u8 *WFSi_AllocAligned(UnkStruct_020485e8 *a, u32 size, u32 align);
void WFSi_FreeAligned(u8 *p0, s32 p1);
void WFSi_SendCallback(UnkStruct_02048634 *a);
void WFSi_PortCallback(UnkEvent_020486e4 *ev);
void WFSi_InitCommon(void (*cb)(u32), void *(*heapAlloc)(u32, u32, u32), u32 heapArg, u32 d, u32 size, void (*f)(void *, u32, void *));
void func_020488a4(void);
void WFSi_ParentEventHandler(u32 a, u32 code, u32 b);
void WFSi_ChildReadyCallback(s32 p0, s32 p1);
void WFSi_ChildEventHandler(u32 a, u32 code, u32 b);
void WFS_InitParent(u32 d, void (*cb)(u32), void *(*heapAlloc)(u32, u32, u32), u32 heapArg, u32 e, u32 f, u32 g);
void WFS_InitChild(u32 d, void (*cb)(u32), void *(*heapAlloc)(u32, u32, u32), u32 heapArg);
void WFS_Start(void);
void WFS_End(void);
s32 WFS_GetStatus(void);
s32 WFS_GetCurrentBitmap(void);
s32 WFS_GetSyncBitmap(void);
s32 WFS_GetBusyBitmap(void);
s32 WFS_GetPacketSize(void);
void WFS_SetPacketSize(s32 p0);
void WFS_EnableSync(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_WFS_WFS_H */
