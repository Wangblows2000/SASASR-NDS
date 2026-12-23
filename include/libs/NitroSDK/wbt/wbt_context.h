#ifndef LIBS_NITROSDK_WBT_WBT_CONTEXT_H
#define LIBS_NITROSDK_WBT_WBT_CONTEXT_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Memory/BlockHeap.h"
#include "libs/NitroSDK/wm/wm_mp.h"

typedef struct BlkPool_w189 BlkPool_w189;
typedef struct BlockInfo BlockInfo;
typedef struct UnkCmdLen_020dc4f4 UnkCmdLen_020dc4f4;
typedef struct UnkCtx_020dc4f4 UnkCtx_020dc4f4;
typedef struct UnkEnt_020dc0a0 UnkEnt_020dc0a0;
typedef struct UnkMsg_020dc0a0 UnkMsg_020dc0a0;
typedef struct UnkPkt_020dc0a0 UnkPkt_020dc0a0;
typedef struct UnkStruct_020dc0a0 UnkStruct_020dc0a0;
typedef struct UnkSub_020dc4f4 UnkSub_020dc4f4;
typedef struct WBTBlockInfo WBTBlockInfo;
typedef struct WBTBlockInfoList WBTBlockInfoList;
typedef struct WBTCommand WBTCommand;
typedef struct WBTCommandInfo WBTCommandInfo;
typedef struct WBTCommandList WBTCommandList;
typedef struct WBTContext WBTContext;
typedef struct WBTPeer WBTPeer;
typedef struct WBTRecvToken WBTRecvToken;
typedef struct WChan_w189_WBT_CancelCommand WChan_w189_WBT_CancelCommand;
typedef struct WChan_w189_WBT_PostCommand WChan_w189_WBT_PostCommand;
typedef struct WChan_w189_WBT_RegisterBlock WChan_w189_WBT_RegisterBlock;
typedef struct WChan_w189_WBT_UnregisterBlock WChan_w189_WBT_UnregisterBlock;
typedef struct WChan_w189_WBTi_CompleteCommand WChan_w189_WBTi_CompleteCommand;
typedef struct WChan_w189_WBTi_StartCommand WChan_w189_WBTi_StartCommand;
typedef struct WCtx_w189_WBT_CancelCommand WCtx_w189_WBT_CancelCommand;
typedef struct WCtx_w189_WBT_PostCommand WCtx_w189_WBT_PostCommand;
typedef struct WCtx_w189_WBT_RegisterBlock WCtx_w189_WBT_RegisterBlock;
typedef struct WCtx_w189_WBT_UnregisterBlock WCtx_w189_WBT_UnregisterBlock;
typedef struct WCtx_w189_WBTi_CompleteCommand WCtx_w189_WBTi_CompleteCommand;
typedef struct WCtx_w189_WBTi_StartCommand WCtx_w189_WBTi_StartCommand;
typedef struct WEnt_w189 WEnt_w189;
typedef struct WFSPeerArg WFSPeerArg;
typedef struct WMKeySet WMKeySet;
typedef struct WMMPParam WMMPParam;
typedef struct WMMPTmpParam WMMPTmpParam;
typedef struct WMMpRecvBuf WMMpRecvBuf;
typedef struct WMMpRecvData WMMpRecvData;
typedef struct WMStartMPReq WMStartMPReq;
typedef struct WMsg_w189 WMsg_w189;
typedef struct WReq_w189 WReq_w189;

typedef enum WBTCommandType {
    WBT_CMD_NONE = 0,
    WBT_CMD_REQ_WAIT = 1,
    WBT_CMD_REQ_SYNC = 2,
    WBT_CMD_RES_SYNC = 3,
    WBT_CMD_REQ_GET_BLOCK = 4,
    WBT_CMD_RES_GET_BLOCK = 5,
    WBT_CMD_REQ_GET_BLOCKINFO = 6,
    WBT_CMD_RES_GET_BLOCKINFO = 7,
    WBT_CMD_REQ_GET_BLOCK_DONE = 8,
    WBT_CMD_RES_GET_BLOCK_DONE = 9,
    WBT_CMD_REQ_USER_DATA = 10,
    WBT_CMD_RES_USER_DATA = 11,
    WBT_CMD_SYSTEM_CALLBACK = 12,
    WBT_CMD_PREPARE_SEND_DATA = 13,
    WBT_CMD_REQ_ERROR = 14,
    WBT_CMD_RES_ERROR = 15,
    WBT_CMD_CANCEL = 16
} WBTCommandType;

typedef enum WFSMessageType {
    WFS_MSG_OPEN = 0,
    WFS_MSG_OPEN_ACK = 1,
    WFS_MSG_CLOSE = 2,
    WFS_MSG_CLOSE_ACK = 3
} WFSMessageType;

typedef enum WMErrCode {
    WM_ERRCODE_SUCCESS = 0,
    WM_ERRCODE_FAILED = 1,
    WM_ERRCODE_OPERATING = 2,
    WM_ERRCODE_ILLEGAL_STATE = 3,
    WM_ERRCODE_WM_DISABLE = 4,
    WM_ERRCODE_NO_KEYSET = 5,
    WM_ERRCODE_INVALID_PARAM = 6,
    WM_ERRCODE_NO_CHILD = 7,
    WM_ERRCODE_FIFO_ERROR = 8,
    WM_ERRCODE_TIMEOUT = 9,
    WM_ERRCODE_SEND_QUEUE_FULL = 10,
    WM_ERRCODE_NO_ENTRY = 11,
    WM_ERRCODE_OVER_MAX_ENTRY = 12,
    WM_ERRCODE_INVALID_POLLBITMAP = 13,
    WM_ERRCODE_NO_DATA = 14,
    WM_ERRCODE_SEND_FAILED = 15,
    WM_ERRCODE_FLASH_ERROR = 19
} WMErrCode;

typedef enum WMState {
    WM_STATE_READY = 0,
    WM_STATE_STOP = 1,
    WM_STATE_IDLE = 2,
    WM_STATE_CLASS1 = 3,
    WM_STATE_TESTMODE = 4,
    WM_STATE_SCAN = 5,
    WM_STATE_CONNECT = 6,
    WM_STATE_PARENT = 7,
    WM_STATE_CHILD = 8,
    WM_STATE_MP_PARENT = 9,
    WM_STATE_MP_CHILD = 10,
    WM_STATE_DCF_CHILD = 11
} WMState;

typedef enum WMApiid {
    WM_APIID_INITIALIZE = 0,
    WM_APIID_RESET = 1,
    WM_APIID_END = 2,
    WM_APIID_ENABLE = 3,
    WM_APIID_DISABLE = 4,
    WM_APIID_POWER_ON = 5,
    WM_APIID_POWER_OFF = 6,
    WM_APIID_SET_P_PARAM = 7,
    WM_APIID_START_PARENT = 8,
    WM_APIID_END_PARENT = 9,
    WM_APIID_START_SCAN = 10,
    WM_APIID_END_SCAN = 11,
    WM_APIID_START_CONNECT = 12,
    WM_APIID_DISCONNECT = 13,
    WM_APIID_START_MP = 14,
    WM_APIID_SET_MP_DATA = 15,
    WM_APIID_END_MP = 16,
    WM_APIID_START_DCF = 17,
    WM_APIID_SET_DCF_DATA = 18,
    WM_APIID_END_DCF = 19,
    WM_APIID_SET_WEPKEY = 20,
    WM_APIID_SET_GAMEINFO = 24,
    WM_APIID_SET_BEACON_IND = 25,
    WM_APIID_SET_LIFETIME = 29,
    WM_APIID_MEASURE_CHANNEL = 30,
    WM_APIID_SET_ENTRY = 33,
    WM_APIID_SET_MP_PARAMETER = 35,
    WM_APIID_START_SCAN_EX = 38,
    WM_APIID_SET_WEPKEY_EX = 39,
    WM_APIID_MAX = 44,
    WM_APIID_INDICATION = 128,
    WM_APIID_PORT_SEND = 129,
    WM_APIID_PORT_RECV = 130
} WMApiid;

typedef enum WMStateCode {
    WM_STATECODE_PARENT_START = 0,
    WM_STATECODE_BEACON_SENT = 2,
    WM_STATECODE_CONNECTED = 7,
    WM_STATECODE_DISCONNECTED = 9,
    WM_STATECODE_MPEND_IND = 11,
    WM_STATECODE_MP_IND = 12,
    WM_STATECODE_PORT_RECV = 21,
    WM_STATECODE_FIFO_ERROR = 22,
    WM_STATECODE_PORT_INIT = 25,
    WM_STATECODE_DISCONNECTED_FROM_MYSELF = 26
} WMStateCode;

typedef enum WMDataSharingState {
    WM_DS_STATE_READY = 0,
    WM_DS_STATE_START = 1,
    WM_DS_STATE_RETRY_SEND = 4,
    WM_DS_STATE_ERROR = 5
} WMDataSharingState;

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

struct WBTCommandInfo {
    /* 000 */ u8 command;  /* index of the entry */
    /* 001 */ u8 pairedCommand;  /* request <-> response, 0 none */
    /* 002 */ u16 pad_2;
    /* 004 */ u32 minLength;  /* shortest valid packet */
    /* 008 */ u32 isRequest : 1;  /* bit 0 */
    /* 008 */ u32 isResponse : 1;  /* bit 1 */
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

struct WFSPeerArg {
    /* 000 */ u32 aid;
    /* 004 */ u8 macAddress[6];
};

struct WMKeySet {
    /* 000 */ u16 seqNum;
    /* 002 */ u16 key[16];
};

struct WMMPTmpParam {
    /* 000 */ u8 raw[0x10];  /* the first 10 bytes of WMMPParam */
};

struct WMMpRecvData {
    /* 000 */ u8 unk_0[4];
    /* 004 */ u16 aid;
};

struct WMMpRecvBuf {
    /* 000 */ u8 unk_0[4];
    /* 004 */ u16 count;
    /* 006 */ u16 length;  /* 6 bytes per entry */
    /* 008 */ u8 unk_8[2];
    /* 00a */ WMMpRecvData data[1];
};

struct WMStartMPReq {
    /* 000 */ u16 apiid;
    /* 002 */ u16 unk_2;
    /* 004 */ void *recvBuf;
    /* 008 */ u32 recvBufSize;  /* half of the double buffer */
    /* 00c */ void *sendBuf;
    /* 010 */ u32 sendBufSize;
    /* 014 */ WMMPParam param;  /* cleared */
    /* 030 */ WMMPTmpParam tmpParam;
};

struct UnkSub_020dc4f4 {
    u16 f0;
    s16 f2;
    s16 f4;
    u8 pad6[3];
    u8 f9;
};

struct UnkCtx_020dc4f4 {
    u8 *req;
    u8 pad4[0x24 - 4];
    union {
        u32 id;
        UnkSub_020dc4f4 s;
    } u24;
    u8 pad30[0xac - 0x30];
    WBTPeer info[16];
    u8 pad2ec_[0x2ec - 0xac - 16 * 0x24];
    s32 f2ec;
    s16 f2f0;
    s16 f2f2;
    u8 pad2f4[0x30c - 0x2f4];
    u32 mask;
};

struct UnkCmdLen_020dc4f4 {
    u32 len;
    u32 flags;
    u32 f8;
};

struct BlkPool_w189 {
    u32 total;   /* 0x00 */
    u8 *base;    /* 0x04 */
    s32 used;    /* 0x08 */
    s32 count;   /* 0x0c */
    u32 *bits;   /* 0x10 */
    s32 last;    /* 0x14 */
};

struct WChan_w189_WBT_CancelCommand {
    u8 f0;           /* 0x00 */
    u8 seq;          /* 0x01 */
    u8 ack;          /* 0x02 */
    u8 f3;           /* 0x03 */
    u32 f4;          /* 0x04 */
    u32 f8;          /* 0x08 */
    BlkPool_w189 pool; /* 0x0c */
};

/* registered entry (linked from WCtx.head) */
struct WEnt_w189 {
    u32 id;                  /* 0x00 */
    u32 f4;                  /* 0x04 */
    u8 info[0x20];           /* 0x08 */
    struct WEnt_w189 *next;  /* 0x28 */
    u8 *data;                /* 0x2c */
    u16 f30;                 /* 0x30 */
    u16 f32;                 /* 0x32 */
};

struct WCtx_w189_WBT_CancelCommand {
    WBTCommandList *req;              /* 0x000 */
    WBTCommandList *free;             /* 0x004 */
    void *arg;                   /* 0x008 */
    void (*cb)(void *arg, WBTCommand *m); /* 0x00c */
    WBTCommand notify;            /* 0x010 */
    WChan_w189_WBT_CancelCommand ch[16];           /* 0x0ac */
    s32 f2ec;                    /* 0x2ec */
    s16 blk;                     /* 0x2f0 */
    s16 stride;                  /* 0x2f2 */
    WEnt_w189 *head;             /* 0x2f4 */
    u8 seq;                      /* 0x2f8 */
    s32 f2fc;                    /* 0x2fc */
    s32 f300;                    /* 0x300 */
    s32 f304;                    /* 0x304 */
    s32 f308;                    /* 0x308 */
    s32 f30c;                    /* 0x30c */
};

/* request/notification message (0x9c bytes) */
struct WMsg_w189 {
    s32 type;        /* 0x00 */
    s32 cmd;         /* 0x04 */
    u16 mask;        /* 0x08 */
    u16 bit;         /* 0x0a */
    u8 seq;          /* 0x0c */
    u8 ack;          /* 0x0d */
    u16 val;         /* 0x0e */
    void (*cb)(struct WMsg_w189 *m); /* 0x10 */
    u32 f14;         /* 0x14 */
    u32 total;       /* 0x18 */
    u8 *base[16];    /* 0x1c */
    u32 *bits[16];   /* 0x5c */
};

/* queued request node (0xa4 bytes) */
struct WReq_w189 {
    struct WReq_w189 *next;  /* 0x00 */
    WMsg_w189 msg;           /* 0x04 */
    void (*cb)(void *arg, WMsg_w189 *m); /* 0xa0 */
};

struct WChan_w189_WBT_PostCommand {
    u8 f0;           /* 0x00 */
    u8 seq;          /* 0x01 */
    u8 ack;          /* 0x02 */
    u8 f3;           /* 0x03 */
    u32 f4;          /* 0x04 */
    u32 f8;          /* 0x08 */
    BlkPool_w189 pool; /* 0x0c */
};

struct WCtx_w189_WBT_PostCommand {
    WReq_w189 *req;              /* 0x000 */
    WReq_w189 *free;             /* 0x004 */
    void *arg;                   /* 0x008 */
    void (*cb)(void *arg, WMsg_w189 *m); /* 0x00c */
    WMsg_w189 notify;            /* 0x010 */
    WChan_w189_WBT_PostCommand ch[16];           /* 0x0ac */
    s32 f2ec;                    /* 0x2ec */
    s16 blk;                     /* 0x2f0 */
    s16 stride;                  /* 0x2f2 */
    WEnt_w189 *head;             /* 0x2f4 */
    u8 seq;                      /* 0x2f8 */
    s32 f2fc;                    /* 0x2fc */
    s32 f300;                    /* 0x300 */
    s32 f304;                    /* 0x304 */
    s32 f308;                    /* 0x308 */
    s32 f30c;                    /* 0x30c */
};

struct WChan_w189_WBT_RegisterBlock {
    u8 f0;           /* 0x00 */
    u8 seq;          /* 0x01 */
    u8 ack;          /* 0x02 */
    u8 f3;           /* 0x03 */
    u32 f4;          /* 0x04 */
    u32 f8;          /* 0x08 */
    BlkPool_w189 pool; /* 0x0c */
};

struct WCtx_w189_WBT_RegisterBlock {
    WReq_w189 *req;              /* 0x000 */
    WReq_w189 *free;             /* 0x004 */
    void *arg;                   /* 0x008 */
    void (*cb)(void *arg, WMsg_w189 *m); /* 0x00c */
    WMsg_w189 notify;            /* 0x010 */
    WChan_w189_WBT_RegisterBlock ch[16];           /* 0x0ac */
    s32 f2ec;                    /* 0x2ec */
    s16 blk;                     /* 0x2f0 */
    s16 stride;                  /* 0x2f2 */
    WBTBlockInfoList *head;             /* 0x2f4 */
    u8 seq;                      /* 0x2f8 */
    s32 f2fc;                    /* 0x2fc */
    s32 f300;                    /* 0x300 */
    s32 f304;                    /* 0x304 */
    s32 f308;                    /* 0x308 */
    s32 f30c;                    /* 0x30c */
};

struct WChan_w189_WBT_UnregisterBlock {
    u8 f0;           /* 0x00 */
    u8 seq;          /* 0x01 */
    u8 ack;          /* 0x02 */
    u8 f3;           /* 0x03 */
    u32 f4;          /* 0x04 */
    u32 f8;          /* 0x08 */
    BlkPool_w189 pool; /* 0x0c */
};

struct WCtx_w189_WBT_UnregisterBlock {
    WReq_w189 *req;              /* 0x000 */
    WReq_w189 *free;             /* 0x004 */
    void *arg;                   /* 0x008 */
    void (*cb)(void *arg, WMsg_w189 *m); /* 0x00c */
    WMsg_w189 notify;            /* 0x010 */
    WChan_w189_WBT_UnregisterBlock ch[16];           /* 0x0ac */
    s32 f2ec;                    /* 0x2ec */
    s16 blk;                     /* 0x2f0 */
    s16 stride;                  /* 0x2f2 */
    WBTBlockInfoList *head;             /* 0x2f4 */
    u8 seq;                      /* 0x2f8 */
    s32 f2fc;                    /* 0x2fc */
    s32 f300;                    /* 0x300 */
    s32 f304;                    /* 0x304 */
    s32 f308;                    /* 0x308 */
    s32 f30c;                    /* 0x30c */
};

struct WChan_w189_WBTi_CompleteCommand {
    u8 f0;           /* 0x00 */
    u8 seq;          /* 0x01 */
    u8 ack;          /* 0x02 */
    u8 f3;           /* 0x03 */
    u32 f4;          /* 0x04 */
    u32 f8;          /* 0x08 */
    BlkPool_w189 pool; /* 0x0c */
};

struct WCtx_w189_WBTi_CompleteCommand {
    WBTCommandList *req;              /* 0x000 */
    WBTCommandList *free;             /* 0x004 */
    void *arg;                   /* 0x008 */
    void (*cb)(void *arg, WBTCommand *m); /* 0x00c */
    WBTCommand notify;            /* 0x010 */
    WChan_w189_WBTi_CompleteCommand ch[16];           /* 0x0ac */
    s32 f2ec;                    /* 0x2ec */
    s16 blk;                     /* 0x2f0 */
    s16 stride;                  /* 0x2f2 */
    WEnt_w189 *head;             /* 0x2f4 */
    u8 seq;                      /* 0x2f8 */
    s32 f2fc;                    /* 0x2fc */
    s32 f300;                    /* 0x300 */
    s32 f304;                    /* 0x304 */
    s32 f308;                    /* 0x308 */
    s32 f30c;                    /* 0x30c */
};

struct UnkEnt_020dc0a0 {
    u8 _0[0x24];
};

struct UnkMsg_020dc0a0 {
    u32 type;
    u8 pad4[4];
    u16 f8;
    u8 padA[2];
    u8 fc;
    u8 padD[7];
    u32 f14;
    u8 f18[5];
    u8 f1d;
};

struct UnkPkt_020dc0a0 {
    u8 pad0[4];
    UnkMsg_020dc0a0 msg;
};

struct UnkStruct_020dc0a0 {
    UnkPkt_020dc0a0 *pkt;
    u8 pad4[0xb4];
    UnkEnt_020dc0a0 ent[16];
};

struct WChan_w189_WBTi_StartCommand {
    u8 f0;           /* 0x00 */
    u8 seq;          /* 0x01 */
    u8 ack;          /* 0x02 */
    u8 f3;           /* 0x03 */
    u32 f4;          /* 0x04 */
    u32 f8;          /* 0x08 */
    WBTRecvToken pool; /* 0x0c */
};

struct WCtx_w189_WBTi_StartCommand {
    WReq_w189 *req;              /* 0x000 */
    WReq_w189 *free;             /* 0x004 */
    void *arg;                   /* 0x008 */
    void (*cb)(void *arg, WMsg_w189 *m); /* 0x00c */
    WMsg_w189 notify;            /* 0x010 */
    WChan_w189_WBTi_StartCommand ch[16];           /* 0x0ac */
    s32 f2ec;                    /* 0x2ec */
    s16 blk;                     /* 0x2f0 */
    s16 stride;                  /* 0x2f2 */
    WEnt_w189 *head;             /* 0x2f4 */
    u8 seq;                      /* 0x2f8 */
    s32 f2fc;                    /* 0x2fc */
    s32 f300;                    /* 0x300 */
    s32 f304;                    /* 0x304 */
    s32 f308;                    /* 0x308 */
    s32 f30c;                    /* 0x30c */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u32 kResponseOrder_wbt[];
extern WBTCommandInfo kCommandInfo_wbt[];
extern UnkCmdLen_020dc4f4 data_02102c94[];
extern BlockInfo sBlockInfo_wbt;

void WBTi_InitRecvToken(void *a, WBTRecvToken *p, u32 total, u32 *bits, u8 *base, s32 blk);
BOOL WBTi_StoreRecvPacket(WBTRecvToken *p, s32 idx, u32 size, void *dst);
s32 WBTi_FindMissingPacket(BlkPool_w189 *p);
u8 *WBTi_GetBlockBuffer(WBTContext *o, u32 id, s32 k);
void WBTi_StartCommand(WCtx_w189_WBTi_StartCommand *c);
void WBTi_NotifyPeerEvent(WBTContext *c, s32 type, s32 ch, u16 val);
s32 WBTi_MakeResponse(WBTContext *c, s32 aid, u8 *buf, s32 unused, s32 type, BOOL force);
s32 WBTi_MakeRequest(UnkStruct_020dc0a0 *o, u8 *buf);
BOOL WBTi_MakeBlockResponse(WBTContext *o, u32 a, u32 b);
s32 WBT_CallPacketSendHook(WBTContext *o, u8 *out, s32 size, BOOL flag);
void WBTi_CompleteCommand(WCtx_w189_WBTi_CompleteCommand *c, s32 cmd, s32 ch);
void WBT_CallPacketRecvHook(UnkCtx_020dc4f4 *ctx, u32 aid, const u8 *buf, u32 len);
void WBT_InitContext(WBTContext *c, void *arg, void (*cb)(void *, WBTCommand *));
void WBT_ResetContext(WBTContext *c, void (*cb)(void *, WBTCommand *));
void WBT_PostCommand(WCtx_w189_WBT_PostCommand *c, WReq_w189 *r, u16 mask, void (*cb)(void *, WMsg_w189 *));
s32 WBT_CancelCommand(WCtx_w189_WBT_CancelCommand *c, s32 mask);
s32 WBT_CalcBitmapLength(s32 p0, s32 p1);
s32 WBT_SetPacketLength(WBTContext *c, s32 a, s32 b);
BOOL WBT_RegisterBlock(WCtx_w189_WBT_RegisterBlock *c, WBTBlockInfoList *e, u32 id, const void *info, u8 *data, u32 f4);
WBTBlockInfoList *WBT_UnregisterBlock(WCtx_w189_WBT_UnregisterBlock *c, u32 id);
s32 WBTi_GetRegisteredCount(WBTContext *c);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_WBT_WBT_CONTEXT_H */
