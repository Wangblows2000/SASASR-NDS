#ifndef LIBS_NITROSDK_MB_MB_TASK_H
#define LIBS_NITROSDK_MB_MB_TASK_H

#include <nitro/types.h>
#include "base.h"

typedef struct MBiTaskInfo MBiTaskInfo;
typedef struct UnkMsg_020d45d0 UnkMsg_020d45d0;
typedef struct UnkWorker_020d45d0 UnkWorker_020d45d0;

struct MBiTaskInfo {
    /* 000 */ struct MBiTaskInfo *next;
    /* 004 */ u32 busy : 1;
    /* 004 */ u32 priority : 31;
    /* 008 */ void (*task)(struct MBiTaskInfo *);
    /* 00c */ void (*callback)(struct MBiTaskInfo *);
    /* 010 */ u32 param[4];  /* reload task: MBiCacheInfo *, MBiCacheList */
};

struct UnkMsg_020d45d0 {
    struct UnkMsg_020d45d0 *next;                 /* 0x0 */
    u32 flags;                                    /* 0x4 */
    void (*exec)(struct UnkMsg_020d45d0 *m);      /* 0x8 */
    void (*done)(struct UnkMsg_020d45d0 *m);      /* 0xc */
};

struct UnkWorker_020d45d0 {
    u8 thread[0xc0];
    UnkMsg_020d45d0 *volatile head;   /* 0xc0 */
    UnkMsg_020d45d0 end;              /* 0xc4 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sTaskWork_mb_task[];

void MBi_TaskThread(UnkWorker_020d45d0 *t);
void MBi_InitTaskThread(s32 p0, s32 p1);
s32 MBi_IsTaskAvailable(void);
void MBi_InitTaskInfo(s32 p0);
BOOL MBi_IsTaskBusy(MBiTaskInfo *p);
void MBi_SetTask(MBiTaskInfo *m, void (*exec)(MBiTaskInfo *), void (*done)(MBiTaskInfo *), u32 prio);
void MBi_EndTaskThread(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MB_MB_TASK_H */
