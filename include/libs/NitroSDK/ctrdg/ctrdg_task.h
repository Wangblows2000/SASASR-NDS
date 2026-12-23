#ifndef LIBS_NITROSDK_CTRDG_CTRDG_TASK_H
#define LIBS_NITROSDK_CTRDG_CTRDG_TASK_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkStruct_020e05a8 UnkStruct_020e05a8;
typedef struct UnkTask_020e05a8 UnkTask_020e05a8;

struct UnkTask_020e05a8 {
    s32 (*func)(UnkTask_020e05a8 *t);
    void (*callback)(UnkTask_020e05a8 *t);
    s32 result;
    u32 pad[6];
};

struct UnkStruct_020e05a8 {
    u8 pad[0xc0];
    UnkTask_020e05a8 * volatile cur;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u32 sTaskWork_ctrdg_task;
extern u8 sTaskInfo_ctrdg_task[];
extern u8 data_0212c4ec[];

void CTRDGi_InitTaskThread(s32 p0);
void CTRDGi_InitTaskInfo(s32 p0);
void CTRDGi_TaskThread(UnkStruct_020e05a8 *p);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_CTRDG_CTRDG_TASK_H */
