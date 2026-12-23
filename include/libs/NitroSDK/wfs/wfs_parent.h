#ifndef LIBS_NITROSDK_WFS_WFS_PARENT_H
#define LIBS_NITROSDK_WFS_WFS_PARENT_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/wbt/wbt_context.h"
#include "libs/NitroSDK/wfs/types.h"

typedef struct MIAllocator MIAllocator;
typedef struct UnkCtx_020dce14 UnkCtx_020dce14;
typedef struct UnkMsg_020dce14 UnkMsg_020dce14;
typedef struct UnkNode_020dd104 UnkNode_020dd104;
typedef struct UnkNode_020dd458 UnkNode_020dd458;
typedef struct UnkStruct_020dcdf4 UnkStruct_020dcdf4;
typedef struct UnkStruct_020dd104 UnkStruct_020dd104;
typedef struct UnkStruct_020dd458 UnkStruct_020dd458;
typedef struct WBTBlockInfoList WBTBlockInfoList;
typedef struct WBTWork WBTWork;
typedef struct WFSBlock WFSBlock;
typedef struct WFSMessage WFSMessage;
typedef struct WFSParentContext WFSParentContext;
typedef struct WFSRomReader WFSRomReader;
typedef struct WFSRomRequest WFSRomRequest;
typedef struct WFSSection WFSSection;
typedef struct WFSTable WFSTable;

struct WFSBlock {
    /* 000 */ WBTBlockInfoList list;  /* id = 10001 + index, no data pointer */
    /* 034 */ s32 refCount;  /* children that opened the same range */
    /* 038 */ u32 address;
    /* 03c */ u32 length;
    /* 040 */ u32 pendingPacket;  /* packet asked for last, delivered at the next event d */
};

struct WFSParentContext {
    /* 000 */ void *userData;
    /* 004 */ void (*callback)(struct WFSParentContext *context, u32 event, void *arg);  /* empty function in wfs.c */
    /* 008 */ WFSRomReader *romReader;
    /* 00c */ void (*romHook)(WFSRomReader *reader, WFSRomRequest *request);  /* request NULL: end */
    /* 010 */ u32 blockBitmap;  /* used entries of block[] */
    /* 014 */ WFSBlock block[15];
    /* 410 */ WFSTable table;
    /* 43c */ WBTBlockInfoList tableBlock;  /* id 20000 */
    /* 470 */ MIAllocator *allocator;
    /* 474 */ u32 connectedBitmap;  /* bit 0 set at start */
    /* 478 */ u32 busyBitmap;  /* children with an open range */
    /* 47c */ u32 syncBitmap;  /* children that are answered only together */
    /* 480 */ u32 replyBitmap;  /* children waiting for an acknowledge */
    /* 484 */ struct { WFSMessage message; u8 pad_9[3]; } message[16];  /* last message by aid */
    /* 584 */ u8 pad_584[0x1cc];
    /* 750 */ WBTWork wbt;
    /* e28 */ u32 isReplyPending;  /* one acknowledge is under way */
};

struct WFSRomRequest {
    /* 000 */ u32 address;
    /* 004 */ u32 length;
    /* 008 */ void *buffer;
};

struct UnkStruct_020dd104 {
    u8 pad000[0x10];
    u32 f010;              /* 0x010 */
    u8 pad014[0x474 - 0x14];
    u32 f474;              /* 0x474 */
    u32 f478;              /* 0x478 */
    u32 f47c;              /* 0x47c */
    u32 f480;              /* 0x480 */
    WFSMessage ent[16]; /* 0x484 */
    u8 pad544[0x544 - 0x544];
    u32 f544;              /* 0x544 */
    u32 f548;              /* 0x548 */
    u32 f54c;              /* 0x54c */
    u8 pad550[0x750 - 0x550];
    u8 q[4];               /* 0x750 */
    UnkNode_020dd104 *freeList; /* 0x754 */
    u8 pad758[0xa3c - 0x758];
    u32 fa3c;              /* 0xa3c */
    s16 fa40;              /* 0xa40 */
    s16 fa42;              /* 0xa42 */
    u8 pada44[0xe28 - 0xa44];
    u32 fe28;              /* 0xe28 */
};

struct UnkNode_020dd458 {
    struct UnkNode_020dd458 *next;
    u8 pad04[0xa4 - 4];
};

struct UnkStruct_020dd458 {
    u32 f000;                       /* 0x000 */
    u32 f004;                       /* 0x004 */
    u32 f008;                       /* 0x008 */
    u32 f00c;                       /* 0x00c */
    u32 f010;                       /* 0x010 */
    u8 pad014[0x414 - 0x14];
    u32 f414;                       /* 0x414 */
    u32 f418;                       /* 0x418 */
    u8 pad41c[0x470 - 0x41c];
    u32 f470;                       /* 0x470 */
    u32 f474;                       /* 0x474 */
    u32 f478;                       /* 0x478 */
    u32 f47c;                       /* 0x47c */
    u32 f480;                       /* 0x480 */
    u8 pad484[0x544 - 0x484];
    u32 f544;                       /* 0x544 */
    u32 f548;                       /* 0x548 */
    u32 f54c;                       /* 0x54c */
    u8 pad550[0x750 - 0x550];
    u8 q[4];                        /* 0x750 */
    UnkNode_020dd458 *freeList;     /* 0x754 */
    u8 pad758[0xa3c - 0x758];
    u32 fa3c;                       /* 0xa3c */
    s16 fa40;                       /* 0xa40 */
    s16 fa42;                       /* 0xa42 */
    u8 pada44[0xce0 - 0xa44];
    UnkNode_020dd458 nodes[2];      /* 0xce0 */
    u32 fe28;                       /* 0xe28 */
};

struct UnkMsg_020dce14 {
    s32 kind;
    s32 cmd;
    u16 h8;
    u16 bits;
    u8 padc[8];
    WFSMessage info;
};

struct UnkCtx_020dce14 {
    u8 pad0[0x10];
    s32 used;
    WFSBlock slot[15];
    u8 pad410[0x478 - 0x410];
    u32 f478;
    u8 pad47c[4];
    u32 f480;
    WFSMessage peer[16];
    u32 err;
    u8 pad548[4];
    u32 errmask;
    u8 buf[0x200];
    u8 q[0x2ec];
    s32 sel;
    s16 a;
    s16 b;
    u8 pada44[0xe28 - 0xa44];
    u32 fe28;
    u8 pade2c[0xee8 - 0xe2c];
    u32 fee8;
};

struct UnkStruct_020dcdf4 {
    u32 f0;
    void (*cb)(struct UnkStruct_020dcdf4 *s, u32 a, u32 b); /* 0x04 */
    void *obj;                                             /* 0x08 */
    void (*method)(void *obj, u32 b);                      /* 0x0c */
};

#ifdef __cplusplus
extern "C" {
#endif

void WFSi_ParentRequestRom(UnkStruct_020dcdf4 *s, u32 b);
void WFSi_ParentEventCallback(UnkCtx_020dce14 *c, UnkMsg_020dce14 *m);
void WFS_CallParentConnectHook(void);
void WFS_CallParentDisconnectHook(s32 p0, u8 *p1);
void WFS_CallParentPacketSendHook(UnkStruct_020dd104 *p, WFSSection *a);
void WFS_CallParentPacketRecvHook(s32 p0, u8 *p1);
void WFS_InitParentContext(UnkStruct_020dd458 *p, u32 a, u32 b, u32 c, u32 d);
void WFS_EndParentContext(WFSParentContext *p);
BOOL WFSi_RegisterParentTable(WFSParentContext *p, u32 a, u32 b, u32 c);
s32 WFSi_GetParentPacketSize(s32 p0);
void WFSi_SetParentPacketSize(s32 p0, s32 p1);
void WFSi_SetParentSyncBitmap(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_WFS_WFS_PARENT_H */
