#ifndef LIBS_NITROSDK_WFS_WFS_CHILD_H
#define LIBS_NITROSDK_WFS_WFS_CHILD_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/wbt/wbt_context.h"
#include "libs/NitroSDK/wfs/types.h"
#include "libs/NitroSDK/wm/wm_mp.h"

typedef struct MIAllocator MIAllocator;
typedef struct UnkAlloc_020dd5f4 UnkAlloc_020dd5f4;
typedef struct UnkAlloc_020dd674 UnkAlloc_020dd674;
typedef struct UnkBlk_020dd674 UnkBlk_020dd674;
typedef struct UnkBlk_020dd7e0 UnkBlk_020dd7e0;
typedef struct UnkEnt_020dda5c UnkEnt_020dda5c;
typedef struct UnkInfo_020dd674 UnkInfo_020dd674;
typedef struct UnkMsgHdr_020dd674 UnkMsgHdr_020dd674;
typedef struct UnkNode_020dd104 UnkNode_020dd104;
typedef struct UnkNode_020dd674 UnkNode_020dd674;
typedef struct UnkNode_020dda5c UnkNode_020dda5c;
typedef struct UnkObj_020dd674 UnkObj_020dd674;
typedef struct UnkPayload_020dd674 UnkPayload_020dd674;
typedef struct UnkQ_020dd7e0 UnkQ_020dd7e0;
typedef struct UnkQueue_020dd674 UnkQueue_020dd674;
typedef struct UnkStruct_020dd5f4 UnkStruct_020dd5f4;
typedef struct UnkStruct_020dd7e0 UnkStruct_020dd7e0;
typedef struct UnkStruct_020dda5c UnkStruct_020dda5c;
typedef struct UnkStruct_020ddb4c UnkStruct_020ddb4c;
typedef struct UnkStruct_020ddb68 UnkStruct_020ddb68;
typedef struct WBTBlockInfo WBTBlockInfo;
typedef struct WBTWork WBTWork;
typedef struct WFSChildContext WFSChildContext;
typedef struct WFSPacketArg WFSPacketArg;
typedef struct WFSTable WFSTable;
typedef struct WMMPParam WMMPParam;
typedef struct WMSetMPParameterReq WMSetMPParameterReq;

struct MIAllocator {
    /* 000 */ void *userData;
    /* 004 */ void *(*alloc)(void *userData, u32 length, u32 alignment);
    /* 008 */ void (*free)(void *userData, void *buffer);
};

typedef void (*WFSReadCallback)(WFSChildContext *context, BOOL result, void *arg);

struct WFSChildContext {
    /* 000 */ void *userData;
    /* 004 */ void (*callback)(WFSChildContext *context, u32 event, void *arg);  /* event 1: table loaded */
    /* 008 */ MIAllocator *allocator;
    /* 00c */ u32 isReady : 1;  /* table loaded */
    /* 010 */ WBTWork wbt;
    /* 6e8 */ u8 *recvBuffer[16];  /* only [0], the parent, is used */
    /* 728 */ u32 *recvBitmap[16];
    /* 768 */ WBTBlockInfo *infoPtr[16];  /* 768 -> info[] */
    /* 7a8 */ WBTBlockInfo info[16];
    /* a28 */ void *bitmapBuffer;  /* a28 = recvBitmap[0] */
    /* a2c */ u32 bitmapBlockLength;  /* largest block the bitmap is made for */
    /* a30 */ WFSTable table;
    /* a5c */ u32 openBlockId;
    /* a60 */ u32 readOffset;
    /* a64 */ u32 readLength;
    /* a68 */ void *readBuffer;  /* not NULL while a read is running */
    /* a6c */ WFSReadCallback readCallback;
    /* a70 */ void *readArg;
    /* a74 */ void (*endHook)(WFSChildContext *context);  /* WFSi_DetachRomArchive */
};

struct WFSPacketArg {
    /* 000 */ u8 *buffer;
    /* 004 */ u32 length;
    /* 008 */ u32 aidBitmap;
};

struct WMSetMPParameterReq {
    /* 000 */ u16 apiid;
    /* 002 */ u16 unk_2;
    /* 004 */ WMMPParam param;
};

struct UnkNode_020dda5c {
    struct UnkNode_020dda5c *next;
    u8 pad04[0xa4 - 4];
};

struct UnkEnt_020dda5c {
    u8 pad[0x28];
};

struct UnkStruct_020dda5c {
    u32 f000;                           /* 0x000 */
    u32 f004;                           /* 0x004 */
    u32 f008;                           /* 0x008 */
    u32 flags;                          /* 0x00c */
    u8 q[4];                            /* 0x010 */
    UnkNode_020dda5c *freeList;         /* 0x014 */
    u8 pad018[0x5a0 - 0x18];
    UnkNode_020dda5c nodes[2];          /* 0x5a0 */
    u8 pad6e8[0x6e8 - 0x6e8];
    u32 a[16];                          /* 0x6e8 */
    u32 b[16];                          /* 0x728 */
    UnkEnt_020dda5c *ptr[16];           /* 0x768 */
    UnkEnt_020dda5c ent[16];            /* 0x7a8 */
    u32 fa28;                           /* 0xa28 */
    u32 fa2c;                           /* 0xa2c */
    u8 pada30[0xa34 - 0xa30];
    u32 fa34;                           /* 0xa34 */
    u32 fa38;                           /* 0xa38 */
    u8 pada3c[0xa5c - 0xa3c];
    u32 fa5c;                           /* 0xa5c */
    u8 pada60[0xa68 - 0xa60];
    u32 fa68;                           /* 0xa68 */
    u8 pada6c[0xa74 - 0xa6c];
    u32 fa74;                           /* 0xa74 */
};

struct UnkBlk_020dd674 {
    u32 w[16];
};

struct UnkPayload_020dd674 {
    u32 a;
    u32 b;
    UnkBlk_020dd674 c;
    UnkBlk_020dd674 d;
};

struct UnkNode_020dd674 {
    struct UnkNode_020dd674 *next;
    u32 cmd;
    u8 _8[0x10];
    UnkPayload_020dd674 pl;    /* 0x18 */
};

struct UnkQueue_020dd674 {
    u32 _0;
    UnkNode_020dd674 *free;    /* 0x04 */
};

struct UnkInfo_020dd674 {
    u32 _0;
    u32 size;
};

struct UnkAlloc_020dd674 {
    void *ctx;
    void *(*alloc)(void *ctx, u32 size, u32 align);
};

struct UnkObj_020dd674 {
    u32 _0;
    void (*cb)(struct UnkObj_020dd674 *o, u32 a, u32 b);  /* 0x04 */
    UnkAlloc_020dd674 *allocator;                        /* 0x08 */
    u32 flags;                                           /* 0x0c */
    UnkQueue_020dd674 q;                                 /* 0x10 */
    u8 _18[0x6e8 - 0x18];
    UnkBlk_020dd674 blkA;                                /* 0x6e8 */
    UnkBlk_020dd674 blkB;                                /* 0x728 */
    UnkInfo_020dd674 *info[16];                          /* 0x768 */
    u8 _7a8[0xa30 - 0x7a8];
    u32 _a30;
    void *buf;                                           /* 0xa34 */
    u32 bufSize;                                         /* 0xa38 */
};

struct UnkMsgHdr_020dd674 {
    u8 _0[4];
    u32 cmd;
};

struct UnkStruct_020ddb68 {
    u8 pad000[0xc];
    u32 active : 1; /* 0x00c */
    u32 rest : 31;
    u8 pad010[0xa60 - 0x10];
    u32 fa60;       /* 0xa60 */
    u32 fa64;       /* 0xa64 */
    u32 fa68;       /* 0xa68 */
    u32 fa6c;       /* 0xa6c */
    u32 fa70;       /* 0xa70 */
};

struct UnkNode_020dd104 {
    struct UnkNode_020dd104 *next; /* 0x00 */
    u32 kind;                      /* 0x04 */
    u8 pad08[0x10];
    u8 data[9];                    /* 0x18 */
    u8 size;                       /* 0x21 */
};

struct UnkBlk_020dd7e0 {
    u32 w[16];
};

struct UnkQ_020dd7e0 {
    u8 pad000[4];
    UnkNode_020dd104 *freeList; /* 0x004 */
    u8 pad008[0x2ec - 0x8];
    u32 f2ec;                   /* 0x2ec */
    s16 f2f0;                   /* 0x2f0 */
    s16 f2f2;                   /* 0x2f2 */
};

struct UnkStruct_020dd7e0 {
    u8 pad000[0x10];
    UnkQ_020dd7e0 q;            /* 0x010 */
    u8 pad304[0x6e8 - 0x304];
    UnkBlk_020dd7e0 blk6e8;     /* 0x6e8 */
    UnkBlk_020dd7e0 blk728;     /* 0x728 */
    u8 pad768[0xa30 - 0x768];
    u32 fa30;                   /* 0xa30 */
    u8 pada34[0xa5c - 0xa34];
    u32 fa5c;                   /* 0xa5c */
    u32 fa60;                   /* 0xa60 */
    u32 fa64;                   /* 0xa64 */
    u32 fa68;                   /* 0xa68 */
    void (*cb)(struct UnkStruct_020dd7e0 *, u32, u32); /* 0xa6c */
    u32 fa70;                   /* 0xa70 */
};

struct UnkAlloc_020dd5f4 {
    void *ctx;
    void *(*alloc)(void *ctx, u32 size, u32 align);
    void (*free)(void *ctx, void *ptr);
};

struct UnkStruct_020dd5f4 {
    u8 pad000[8];
    UnkAlloc_020dd5f4 *allocator;       /* 0x008 */
    u8 pad00c[0x2fc - 0xc];
    u32 f2fc;                           /* 0x2fc */
    s16 f300;                           /* 0x300 */
    s16 f302;                           /* 0x302 */
    u8 pad304[0x728 - 0x304];
    void *f728;                         /* 0x728 */
    u8 pad72c[0xa28 - 0x72c];
    void *buf;                          /* 0xa28 */
    u32 size;                           /* 0xa2c */
};

struct UnkStruct_020ddb4c {
    u8 pad000[0x2fc];
    u32 f2fc;   /* 0x2fc */
    s16 f300;   /* 0x300 */
    s16 f302;   /* 0x302 */
};

#ifdef __cplusplus
extern "C" {
#endif

void WFSi_ReallocBitmap(UnkStruct_020dd5f4 *p, s32 n);
void WFSi_LoadTableSequence(UnkObj_020dd674 *o, UnkMsgHdr_020dd674 *m);
void WFSi_ReadSequence(UnkStruct_020dd7e0 *p, WMSetMPParameterReq *n);
void WFSi_ChildEventCallback(s32 p0, u8 *p1);
void WFS_CallChildConnectHook(void);
void WFS_CallChildDisconnectHook(void);
void WFS_CallChildPacketSendHook(s32 p0, u8 *p1);
void WFS_CallChildPacketRecvHook(u8 *p, WFSPacketArg *a);
void WFS_InitChildContext(UnkStruct_020dda5c *p, u32 a, u32 b, u32 c);
void WFS_EndChildContext(WFSChildContext *p);
void WFSi_StartChildContext(UnkStruct_020ddb4c *p, const u32 *a);
void WFSi_ReadRomAsync(UnkStruct_020ddb68 *p, u32 a, u32 b, u32 c, u32 d, u32 e);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_WFS_WFS_CHILD_H */
