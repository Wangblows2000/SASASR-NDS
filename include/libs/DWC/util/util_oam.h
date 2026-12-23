#ifndef LIBS_DWC_UTIL_UTIL_OAM_H
#define LIBS_DWC_UTIL_UTIL_OAM_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct DWCUtilOamWork DWCUtilOamWork;
typedef struct DWCUtilStack DWCUtilStack;
typedef struct DWCUtilTask DWCUtilTask;
typedef struct GXOamAttr GXOamAttr;
typedef struct UnkStruct_021203c8 UnkStruct_021203c8;

struct DWCUtilOamWork {
    /* 000 */ GXOamAttr oam[2][0x80];  /* by screen; entries 0-3f single, 40-7f for DWCUtilObj */
    /* 800 */ DWCUtilStack *freeEntries[2];
    /* 808 */ struct DWCUtilTask *uploadTask;
};

struct UnkStruct_021203c8 {
    u8 pools[2][0x400];     /* 0x000 */
    void *queues[2];        /* 0x800 */
    void *task;             /* 0x808 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern DWCUtilOamWork *sWork_util_oam;

void DWCUtilOam_Init(void);
void DWCUtilOam_UploadTask(void);
void DWCUtilOam_Shutdown(void);
void DWCUtilOam_Alloc(s32 p0);
void DWCUtilOam_Free(u32 *o);
void *DWCUtilOam_GetEntry(s32 a, s32 b);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_OAM_H */
