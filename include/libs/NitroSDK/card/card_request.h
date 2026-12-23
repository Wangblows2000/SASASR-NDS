#ifndef LIBS_NITROSDK_CARD_CARD_REQUEST_H
#define LIBS_NITROSDK_CARD_CARD_REQUEST_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct CARDDmaInterface CARDDmaInterface;
typedef struct CARDiCommandArg CARDiCommandArg;
typedef struct CARDiCommon CARDiCommon;
typedef struct OSThread OSThread;
typedef struct OSThreadQueue OSThreadQueue;

struct CARDDmaInterface {
    /* 000 */ void (*copy)(u32 ch, const void *src, void *dst, u32 len);  /* card DMA start */
    /* 004 */ void (*stop)(u32 ch);
};

typedef s32 CARDiOwner;

struct CARDiCommon {
    /* 000 */ CARDiCommandArg *cmd;
    /* 004 */ volatile u32 flag;  /* CARDStatFlag */
    /* 008 */ u32 priority;  /* 4 */
    /* 00c */ u32 flush_threshold_ic;  /* 400h; 020c9494 names it stackSize because both constants are equal */
    /* 010 */ u32 flush_threshold_dc;  /* 2400h */
    /* 014 */ volatile CARDiOwner lock_owner;
    /* 018 */ volatile s32 lock_ref;
    /* 01c */ OSThreadQueue lock_queue;  /* 8 bytes */
    /* 024 */ s32 lock_target;  /* CARDTargetMode */
    /* 028 */ OSThread thread;  /* c0h */
    /* 0e8 */ u8 stack[0x400];
    /* 4e8 */ void (*task_func)(struct CARDiCommon *);
    /* 4ec */ void (*callback)(void *);
    /* 4f0 */ void *callback_arg;
    /* 4f4 */ OSThreadQueue busy_q;
    /* 4fc */ u32 src;  /* (data_02128dc0+7c) */
    /* 500 */ u32 dst;  /* (data_02128e40+0) */
    /* 504 */ u32 len;
    /* 508 */ u32 dma;  /* 0..3 or -1 */
    /* 50c */ const CARDDmaInterface *dmaIf;
    /* 510 */ s32 req_type;  /* CARDRequest */
    /* 514 */ s32 req_retry;
    /* 518 */ s32 req_mode;  /* CARDRequestMode */
    /* 51c */ OSThread *cur_th;  /* thread that waits for the PXI answer (OSi_ThreadInfo+4); 020c9958 calls it tick */
};

#ifdef __cplusplus
extern "C" {
#endif

void CARDi_OnFifoRecv(s32 p0, s32 p1, s32 p2);
BOOL CARDi_Request(CARDiCommon *ctx, u32 data, s32 retry);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_CARD_CARD_REQUEST_H */
