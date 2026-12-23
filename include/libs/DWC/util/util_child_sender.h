#ifndef LIBS_DWC_UTIL_UTIL_CHILD_SENDER_H
#define LIBS_DWC_UTIL_UTIL_CHILD_SENDER_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkDesc_0210da6c UnkDesc_0210da6c;
typedef struct UnkObj_021202b0_DWCUtilChildSender_UpdateTask UnkObj_021202b0_DWCUtilChildSender_UpdateTask;

struct UnkDesc_0210da6c {
    u32 f0;
    void *f4;
    void *f8;
    u32 fc[3];
    u8 f18;
    u8 pad[3];
};

struct UnkObj_021202b0_DWCUtilChildSender_UpdateTask {
    u8 buf[0x1e280];
    u8 info[0x18];  /* 0x1e280 */
    void (*cb)(s32 ev); /* 0x1e298 */
    void *task;    /* 0x1e29c */
    u8 f1e2a0;
    u8 f1e2a1;
    u8 pad[2];
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkDesc_0210da6c kGameInfo_util_child_sender;
extern UnkObj_021202b0_DWCUtilChildSender_UpdateTask *sWork_util_child_sender;

void DWCUtilChildSender_Start(void *owner);
void DWCUtilChildSender_RequestStop(void);
void DWCUtilChildSender_StopTask(s32 p0);
s32 DWCUtilChildSender_IsStopped(void);
void DWCUtilChildSender_SetCallback(s32 p0);
void DWCUtilChildSender_AcceptChild(void);
s32 DWCUtilChildSender_GetChildUser(void);
void DWCUtilChildSender_UpdateTask(void *task);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_CHILD_SENDER_H */
