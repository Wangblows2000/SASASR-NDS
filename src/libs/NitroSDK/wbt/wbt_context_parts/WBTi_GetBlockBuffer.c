// bss: 0x0212b71c-0x0212b744
#include <nitro/types.h>
#include "base.h"

typedef struct UnkStruct_020dbc2c_Copy UnkStruct_020dbc2c_Copy;
typedef struct WBTBlockInfo WBTBlockInfo;
typedef struct WBTBlockInfoList WBTBlockInfoList;
typedef struct WBTCommand WBTCommand;
typedef struct WBTCommandList WBTCommandList;
typedef struct WBTContext WBTContext;
typedef struct WBTPeer WBTPeer;
typedef struct WBTRecvToken WBTRecvToken;

struct WBTBlockInfo {
    /* 000 */ u32 id;  /* below 1000 is used as list index by the info request */
    /* 004 */ u32 blockLength;
    /* 008 */ u8 userInfo[32];
};

struct WBTBlockInfoList {
    /* 000 */ WBTBlockInfo info;
    /* 028 */ struct WBTBlockInfoList *next;
    /* 02c */ u8 *data;  /* NULL: data comes by event WBT_CMD_PREPARE_SEND_DATA */
    /* 030 */ u16 permissionBitmap;  /* only set to 0 here */
    /* 032 */ u16 isCallbackBlock;  /* 1 when data == NULL */
};

struct WBTCommand {
    /* 000 */ s32 command;  /* WBTCommandType; 0 free, WBT_CMD_SYSTEM_CALLBACK in WBTContext.notify */
    /* 004 */ s32 event;  /* WBTCommandType given to the callback */
    /* 008 */ u16 targetBitmap;  /* peers that have not answered */
    /* 00a */ u16 peerBitmap;  /* peer of this event */
    /* 00c */ u8 seq;  /* own sequence number, never 0 */
    /* 00d */ u8 peerSeq;
    /* 00e */ s16 result;  /* 0 ok; 3, 6 with WBT_CMD_RES_ERROR. dbd3c declares it u16 */
    /* 010 */ void (*callback)(struct WBTCommand *command);  /* used when the list node has no callback */
    /* 014 */ union { struct { u16 blockCount; s16 ownLength; s16 peerLength; } sync; struct { u8 data[9]; u8 length; } user; struct { u32 blockId; u32 blockLength; u8 *buffer[16]; u32 *bitmap[16]; } get; struct { u32 blockId; s32 packetIndex; u8 *data; s16 length; } prepare; };
};

typedef void (*WBTEventCallback)(void *userData, WBTCommand *command);

struct WBTCommandList {
    /* 000 */ struct WBTCommandList *next;
    /* 004 */ WBTCommand command;
    /* 0a0 */ WBTEventCallback callback;
};

struct WBTRecvToken {
    /* 000 */ u32 blockLength;
    /* 004 */ u8 *buffer;
    /* 008 */ s32 recvCount;  /* packets received */
    /* 00c */ s32 packetTotal;  /* packets of the block */
    /* 010 */ u32 *bitmap;  /* bit n: packet n received */
    /* 014 */ s32 lastPacket;  /* last packet stored; the search for a missing one starts behind it */
};

struct WBTPeer {
    /* 000 */ u8 command;  /* last command received from this peer */
    /* 001 */ u8 seq;  /* its sequence number */
    /* 002 */ u8 reportedSeq;  /* last sequence number given to the callback */
    /* 003 */ u8 pad_3;
    /* 004 */ u32 blockId;  /* 04 of the last request 4, 6 or 8 */
    /* 008 */ s32 packetIndex;
    /* 00c */ WBTRecvToken token;
};

struct WBTContext {
    /* 000 */ WBTCommandList *command;  /* queue, the first one is running */
    /* 004 */ WBTCommandList *commandPool;  /* free nodes */
    /* 008 */ void *userData;  /* first argument of the callbacks */
    /* 00c */ WBTEventCallback callback;
    /* 010 */ WBTCommand notify;  /* argument for events that do not belong to an own command */
    /* 0ac */ WBTPeer peer[16];  /* by aid */
    /* 2ec */ s32 myAid;  /* 0 parent, -1 not started */
    /* 2f0 */ s16 peerPacketLength;  /* payload length of packets this side receives */
    /* 2f2 */ s16 ownPacketLength;  /* payload length of packets this side sends; both are packet size - 14 */
    /* 2f4 */ WBTBlockInfoList *blocks;
    /* 2f8 */ u8 seq;
    /* 2f9 */ u8 pad_2f9[0x3];
    /* 2fc */ s32 lastPeer;  /* round robin, -1 at start */
    /* 300 */ s32 lastBlockId;  /* last packet sent, so that several children do not get the same one again */
    /* 304 */ s32 lastPacketIndex;
    /* 308 */ s32 previousPacketIndex;
    /* 30c */ s32 requestBitmap;  /* peers with an unanswered request */
};

struct UnkStruct_020dbc2c_Copy {
    u32 id;
    u32 f4;
    u8 pad[0x20];
};

UnkStruct_020dbc2c_Copy sBlockInfo_wbt = {0};

#pragma thumb on
u8 *WBTi_GetBlockBuffer(WBTContext *o, u32 id, s32 k)
{
    WBTBlockInfoList *e = o->blocks;
    u8 *r = NULL;
    u32 i = 0;
    if (e != NULL) {
        do {
            if (id < 1000) {
                if (id == i) {
                    sBlockInfo_wbt = *(UnkStruct_020dbc2c_Copy *)e;
                    sBlockInfo_wbt.f4 = *(volatile u32 *)&sBlockInfo_wbt.f4;
                    r = (u8 *)&sBlockInfo_wbt;
                    break;
                }
            } else if (id == e->info.id) {
                r = e->data;
                break;
            }
            e = e->next;
            i++;
        } while (e != NULL);
    }
    if (r != NULL) {
        r += k * o->ownPacketLength;
    }
    return r;
}
#pragma thumb reset
