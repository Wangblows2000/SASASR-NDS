#ifndef LIBS_NITROSDK_MB_MB_COMMON_H
#define LIBS_NITROSDK_MB_MB_COMMON_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/mb/mb_task.h"
#include "libs/NitroSDK/mb/types.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct MATHCRC16Table MATHCRC16Table;
typedef struct MATHCRC32Table MATHCRC32Table;
typedef struct MATHCRC8Table MATHCRC8Table;
typedef struct MBBlockInfo MBBlockInfo;
typedef struct MBCardMapping MBCardMapping;
typedef struct MBCommPRecvBufs MBCommPRecvBufs;
typedef struct MBFileWork MBFileWork;
typedef struct MBGameInfo MBGameInfo;
typedef struct MBGameInfoBeacon MBGameInfoBeacon;
typedef struct MBGameInfoStatics MBGameInfoStatics;
typedef struct MBModuleImage MBModuleImage;
typedef struct MBPieceWork MBPieceWork;
typedef struct MBSecureAreaRange MBSecureAreaRange;
typedef struct MBSendGameInfoStatus MBSendGameInfoStatus;
typedef struct MBUserInfo MBUserInfo;
typedef struct MBiTaskInfo MBiTaskInfo;
typedef struct MBiTaskWork MBiTaskWork;
typedef struct MIUncompContextLZ MIUncompContextLZ;
typedef struct MIi_GXDmaParams MIi_GXDmaParams;
typedef struct MbBlkInfo_w48 MbBlkInfo_w48;
typedef struct MbFileHdr_w48 MbFileHdr_w48;
typedef struct MbSeg_w48 MbSeg_w48;
typedef struct OSThread OSThread;
typedef struct UnkStruct_020d2640 UnkStruct_020d2640;
typedef struct UnkStruct_020d2690_Out UnkStruct_020d2690_Out;
typedef struct WMCallbackArg WMCallbackArg;

#define MB_MAX_CHILD 15
#define MB_MAX_FILE 16
#define MB_SYSTEM_BUF_SIZE 0xb100         /* what both callers allocate: 1e00 + 7d00 + WM buffer, rounded to 20 */
#define MB_TGID_AUTO 0x10000              /* tgid argument of MB_Init: take WM_GetNextTgid() */
#define MB_ROM_HEADER_SIZE 0x160
#define MB_SIGNATURE_SIZE 0x88
#define MB_SECURE_AREA_START 0x4000
#define MB_SECURE_AREA_END 0x8000
#define MBI_TASK_PRIORITY_HIGH 0x20       /* ours: task thread priority value - 1 (a smaller value runs first) */
#define MBI_TASK_PRIORITY_LOW 0x21        /* + 1 */
#define MBI_TASK_PRIORITY_NORMAL 0x22     /* same; greater values = 1f */
#define MIi_GX_LENGTH_ONCE 0x1d8          /* 118 words for each FIFO interrupt */

typedef enum MBSegmentType {
    MB_SEGMENT_ARM9 = 0,
    MB_SEGMENT_ARM7 = 1,
    MB_SEGMENT_ROM_HEADER = 2
} MBSegmentType;

typedef enum MBCommPState {
    MB_COMM_PSTATE_NONE = 0,
    MB_COMM_PSTATE_INIT_COMPLETE = 1,
    MB_COMM_PSTATE_CONNECTED = 2,
    MB_COMM_PSTATE_DISCONNECTED = 3,
    MB_COMM_PSTATE_KICKED = 4,
    MB_COMM_PSTATE_REQ_ACCEPTED = 5,
    MB_COMM_PSTATE_SEND_PROCEED = 6,
    MB_COMM_PSTATE_SEND_COMPLETE = 7,
    MB_COMM_PSTATE_BOOT_REQUEST = 8,
    MB_COMM_PSTATE_BOOT_STARTABLE = 9,
    MB_COMM_PSTATE_REQUESTED = 10,
    MB_COMM_PSTATE_MEMBER_FULL = 11,
    MB_COMM_PSTATE_END = 12,
    MB_COMM_PSTATE_ERROR = 13,
    MB_COMM_PSTATE_WAIT_TO_SEND = 14
} MBCommPState;

typedef enum MBCommResponseRequestType {
    MB_COMM_RESPONSE_REQUEST_KICK = 0,
    MB_COMM_RESPONSE_REQUEST_ACCEPT = 1,
    MB_COMM_RESPONSE_REQUEST_DOWNLOAD = 2,
    MB_COMM_RESPONSE_REQUEST_BOOT = 3
} MBCommResponseRequestType;

typedef enum MBCommUserRequest {
    MB_COMM_USER_REQ_DOWNLOAD = 2,
    MB_COMM_USER_REQ_ACCEPT = 3,
    MB_COMM_USER_REQ_KICK = 4,
    MB_COMM_USER_REQ_BOOT = 5
} MBCommUserRequest;

typedef enum MBCommType {
    MB_COMM_TYPE_DUMMY = 0,
    MB_COMM_TYPE_PARENT_SENDSTART = 1,
    MB_COMM_TYPE_PARENT_KICKREQ = 2,
    MB_COMM_TYPE_PARENT_DL_FILEINFO = 3,
    MB_COMM_TYPE_PARENT_DATA = 4,
    MB_COMM_TYPE_PARENT_BOOTREQ = 5,
    MB_COMM_TYPE_PARENT_MEMBER_FULL = 6,
    MB_COMM_TYPE_CHILD_FILEREQ = 7,
    MB_COMM_TYPE_CHILD_ACCEPT_FILEINFO = 8,
    MB_COMM_TYPE_CHILD_CONTINUE = 9,
    MB_COMM_TYPE_CHILD_STOPREQ = 10
} MBCommType;

typedef enum MBErrCode {
    MB_SUCCESS = 0,
    MB_ERR_INVALID_STATE = 2,
    MB_ERR_WM_FAILURE = 8,
    MB_ERR_FATAL = 9
} MBErrCode;

typedef enum MBCallbackType {
    MB_CALLBACK_CHILD_CONNECTED = 0,
    MB_CALLBACK_CHILD_DISCONNECTED = 1,
    MB_CALLBACK_MP_PARENT_SENT = 2,
    MB_CALLBACK_MP_PARENT_RECV = 3,
    MB_CALLBACK_PARENT_FOUND = 4,
    MB_CALLBACK_PARENT_NOT_FOUND = 5,
    MB_CALLBACK_CONNECTED_TO_PARENT = 6,
    MB_CALLBACK_MP_CHILD_SENT = 8,
    MB_CALLBACK_MP_CHILD_RECV = 9,
    MB_CALLBACK_DISCONNECTED_FROM_PARENT = 10,
    MB_CALLBACK_CONNECT_FAILED = 11,
    MB_CALLBACK_END_COMPLETE = 17,
    MB_CALLBACK_MP_CHILD_SENT_ERR = 18,
    MB_CALLBACK_MP_PARENT_SENT_ERR = 19,
    MB_CALLBACK_INIT_COMPLETE = 21,
    MB_CALLBACK_MP_SEND_ENABLE = 25,
    MB_CALLBACK_BEACON_SENT = 28,
    MB_CALLBACK_IND_10 = 29,
    MB_CALLBACK_IND_11 = 31,
    MB_CALLBACK_IND_12 = 32,
    MB_CALLBACK_IND_13 = 33,
    MB_CALLBACK_MP_CHILD_SENT_TIMEOUT = 41,
    MB_CALLBACK_SEND_QUEUE_FULL_ERR = 42,
    MB_CALLBACK_API_ERROR = 255,
    MB_CALLBACK_ERROR = 256
} MBCallbackType;

typedef enum MBSendVolatTiming {
    MB_SEND_VOLAT_CALLBACK_TIMING_BEFORE = 0,
    MB_SEND_VOLAT_CALLBACK_TIMING_AFTER = 1
} MBSendVolatTiming;

typedef enum MBSendState {
    MB_SEND_STATE_NONE = 0,
    MB_SEND_STATE_READY = 1,
    MB_SEND_STATE_FIXED_START = 2,
    MB_SEND_STATE_FIXED = 3,
    MB_SEND_STATE_VOLAT_START = 4,
    MB_SEND_STATE_VOLAT = 5,
    MB_SEND_STATE_6 = 6
} MBSendState;

typedef enum MBCacheState {
    MB_CACHE_STATE_EMPTY = 0,
    MB_CACHE_STATE_BUSY = 1,
    MB_CACHE_STATE_READY = 2,
    MB_CACHE_STATE_LOCKED = 3
} MBCacheState;

struct MATHCRC16Table {
    /* 000 */ u16 table[256];
};

struct MATHCRC32Table {
    /* 000 */ u32 table[256];
};

struct MATHCRC8Table {
    /* 000 */ u8 table[256];
};

struct MBBlockInfo {
    /* 000 */ u32 childAddress;  /* receive address of the block */
    /* 004 */ u32 size;
    /* 008 */ u32 offset;  /* from the start of the first segment */
    /* 00c */ u8 segmentNo;
};

struct MBCardMapping {
    /* 000 */ u32 romHeader;  /* 0 */
    /* 004 */ u32 arm9;  /* ROM address of the ARM9 code */
    /* 008 */ u32 arm7;
    /* 00c */ u32 unk_c;
};

struct MBGameInfoBeacon {
    /* 000 */ u32 ggid;
    /* 004 */ u8 dataAttr : 2;  /* 0 fixed with icon, 1 fixed without icon, 2 changing part */
    /* 004 */ u8 fileNo : 6;
    /* 005 */ u8 seqNoFixed;
    /* 006 */ u8 seqNoVolat;
    /* 007 */ u8 beaconNo;  /* counts every beacon */
    /* 008 */ u16 checksum;  /* MBi_calc_cksum over 08..70 with this field 0 */
    /* 00a */ union { struct { u8 fragmentNo; u8 fragmentCount; u8 length; u8 pad_0d; u8 data[0x62]; } fixed; struct { u8 nowPlayerNum; u8 pad_0b; u16 nowPlayerFlag; u16 changePlayerFlag; MBUserInfo member[4]; u8 userVolatData[8]; } volat; } data;
};

struct MBSendGameInfoStatus {
    /* 000 */ u8 *sendPtr;  /* next fixed data; also written as 0212954c+20 */
    /* 004 */ u8 state;
    /* 005 */ u8 unk_5;  /* only cleared */
    /* 006 */ u8 seqNoVolat;  /* copy of the game info */
    /* 007 */ u8 fragmentNo;
    /* 008 */ u8 fragmentCount;
    /* 009 */ u8 beaconNo;
};

struct MBGameInfoStatics {
    /* 000 */ u8 unk_0[0x10];
    /* 010 */ u32 sendVolatTiming;  /* MBSendVolatTiming */
    /* 014 */ void (*sendVolatCallback)(u32 ggid);
    /* 018 */ MBGameInfo *list;
    /* 01c */ MBGameInfo *current;
    /* 020 */ MBSendGameInfoStatus status;  /* 20 = 0212956c */
};

struct MBModuleImage {
    /* 000 */ u32 base;  /* ROM offset of the ARM9 module */
    /* 004 */ u8 *src;  /* ARM9 load address - base */
    /* 008 */ u8 *dst;  /* buffer - base */
    /* 00c */ u32 size;
};

struct MBPieceWork {
    /* 000 */ u32 unk_0;
    /* 004 */ MBCommPRecvBufs *buffer;
    /* 008 */ u32 pieceSize;  /* child packet size - 2 */
    /* 00c */ s32 pieceCount;  /* 1e / pieceSize (+ see note in notes.md) */
    /* 010 */ u32 requestSize;  /* 1e */
};

struct MBSecureAreaRange {
    /* 000 */ u32 start;
    /* 004 */ u32 length;
};

struct MBiTaskWork {
    /* 000 */ OSThread thread;
    /* 0c0 */ MBiTaskInfo *volatile list;
    /* 0c4 */ MBiTaskInfo finalize;  /* last task, ends the thread */
};

struct MIUncompContextLZ {
    /* 000 */ u8 *destp;
    /* 004 */ s32 destCount;  /* bytes missing = header >> 8 */
    /* 008 */ s32 length;  /* length field being read */
    /* 00c */ u16 destTmp;  /* halfword being built (16-bit version) */
    /* 00e */ u8 destTmpCnt;  /* bits in destTmp */
    /* 00f */ u8 flags;  /* flag byte */
    /* 010 */ u8 flagIndex;  /* flags left */
    /* 011 */ u8 lengthFlg;  /* length bytes left, starts at 3 */
    /* 012 */ u8 exFormat;  /* 1 when header & f is not 0 (lengths up to 10110h) */
};

typedef void (*MIDmaCallback)(void *arg);

struct MIi_GXDmaParams {
    /* 000 */ volatile BOOL isBusy;
    /* 004 */ u32 dmaNo;
    /* 008 */ u32 src;
    /* 00c */ u32 length;  /* bytes left */
    /* 010 */ MIDmaCallback callback;
    /* 014 */ void *arg;
    /* 018 */ u32 fifoCond;  /* saved bits 30, 31 of GXSTAT */
    /* 01c */ void (*fifoFunc)(void);  /* saved FIFO interrupt function */
};

struct WMCallbackArg {
    /* 000 */ u16 apiid;
    /* 002 */ u16 errcode;
    /* 004 */ u16 stateOrInd;  /* state code for MP and indications */
    /* 006 */ u16 unk_6;
    /* 008 */ u16 state;  /* state code for start parent, connect, scan */
    /* 00a */ u16 aidOrMask;  /* own aid (connect), child mask (disconnect) */
    /* 00c */ u16 reason;
    /* 00e */ u16 count;  /* found parents */
    /* 010 */ u32 data;  /* aid (parent), WMBssDesc *[16] (scan), then linkLevel[16] at 50 */
};

typedef u8 MATHCRC8Context;

typedef u16 MATHCRC16Context;

typedef u32 MATHCRC32Context;

struct UnkStruct_020d2640 {
    u32 entry9;
    u32 entry7;
    u32 pad8;
    u8 seg[3][0x10];
};

struct UnkStruct_020d2690_Out { u32 a; u32 b; u32 size; u32 flags; };

struct MbSeg_w48 {
    u32 addr;
    u32 load;
    u32 size;
    u32 flags;
};

struct MbFileHdr_w48 {
    u32 entry9;
    u32 entry7;
    u32 pad8;
    MbSeg_w48 seg[3];
};

struct MbBlkInfo_w48 {
    u32 ofs[3];
    u16 blk[4];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u32 sSegmentType_mb_common[3];
extern MBSecureAreaRange sSecureAreaRangesNtr_mb_common[];
extern MBSecureAreaRange sSecureAreaRangesTwl_mb_common[];
extern MBSecureAreaRange *sSecureAreaRanges_mb_common;
extern u8 data_02113c54[];
extern u8 sFileCount_mb_common;

void MB_ReadMultiBootParentBssDesc(u8 *p, u16 a, u16 b, BOOL c, BOOL d);
u32 MB_GetSegmentLength(void *file);
BOOL MB_ReadSegment(void *file, u8 *buf, u32 len);
void MBi_CopySecureAreaRange(MBModuleImage *s, u32 start, u32 end, BOOL clear);
BOOL MB_RegisterFile(u8 *file, u8 *buf);
void MBi_MakeDownloadFileInfo(UnkStruct_020d2640 *dst, const u8 *hdr);
void MBi_MakeSegmentInfo(const u8 *obj, const u32 *type, UnkStruct_020d2690_Out *out, u32 *pos);
BOOL MBi_get_blockinfotable(MbBlkInfo_w48 *info, MBFileWork *hdr);
BOOL MBi_get_blockinfo(MBBlockInfo *out, MbBlkInfo_w48 *info, u32 blk, MbFileHdr_w48 *hdr);
BOOL MBi_IsAbleToRecv(s32 seg, u32 addr, u32 len);
BOOL IsAbleToLoad(s32 seg, u32 addr, u32 len);
void MBi_FlushAndSendMP(s32 p0, s32 p1, s32 p2);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MB_MB_COMMON_H */
