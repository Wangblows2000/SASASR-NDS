#ifndef LIBS_NITROSDK_WFS_TYPES_H
#define LIBS_NITROSDK_WFS_TYPES_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/wbt/wbt_context.h"

typedef struct WBTBlockInfo WBTBlockInfo;
typedef struct WBTCommandList WBTCommandList;
typedef struct WBTContext WBTContext;
typedef struct WBTWork WBTWork;
typedef struct WFSMessage WFSMessage;
typedef struct WFSSection WFSSection;
typedef struct WFSTable WFSTable;

struct WBTWork {
    /* 000 */ WBTContext context;
    /* 310 */ WBTBlockInfo recvInfo[16];
    /* 590 */ WBTCommandList pool[2];
};

struct WFSSection {
    /* 000 */ u32 offset;
    /* 004 */ u32 length;
};

struct WFSTable {
    /* 000 */ u32 origin;  /* ROM offset of the image, added to all file offsets */
    /* 004 */ u8 *buffer;
    /* 008 */ u32 length;
    /* 00c */ WFSSection section[4];  /* in the ROM when built (parent), in buffer when parsed (child) */
};

struct WFSMessage {
    /* 000 */ u32 type : 4;
    /* 000 */ u32 packetLengthHigh : 4;  /* bits 8..11 of the packet length */
    /* 000 */ u32 value : 24;  /* length (0), 1 if arg is not 0 (1, 2, 3) */
    /* 004 */ u32 arg;  /* ROM offset or block id */
    /* 008 */ u8 packetLengthLow;
};

#endif /* LIBS_NITROSDK_WFS_TYPES_H */
