#ifndef LIBS_DWC_UTIL_UTIL_AOSS_CLIENT_H
#define LIBS_DWC_UTIL_UTIL_AOSS_CLIENT_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkBlock_0207ec08 UnkBlock_0207ec08;
typedef struct UnkObj_0207ec08 UnkObj_0207ec08;
typedef struct UnkStruct_02120284_DWCUtilAossClient_Start UnkStruct_02120284_DWCUtilAossClient_Start;

struct UnkBlock_0207ec08 {
    u8 type;      /* 0x00 */
    u8 pad1;
    u16 len;      /* 0x02 */
    u8 data[0x100]; /* 0x04 */
};

struct UnkObj_0207ec08 {
    u16 h0;                  /* 0x000 */
    UnkBlock_0207ec08 blk;   /* 0x002 */
    s16 v[5];                /* 0x106 */
    u8 f110[0x15c];          /* 0x110 */
};

struct UnkStruct_02120284_DWCUtilAossClient_Start {
    u8 f0;
    u8 pad[3];
    UnkObj_0207ec08 *obj;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_020fd8d4[];
extern UnkStruct_02120284_DWCUtilAossClient_Start sWork_util_aoss_client;
extern u8 data_02120288[];

void DWCUtilAossClient_Start(void);
void DWCUtilAossClient_Finish(s32 p0);
s32 DWCUtilAossClient_Poll(void);
void DWCUtilAossClient_Alloc(s32 p0);
void DWCUtilAossClient_Free(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_AOSS_CLIENT_H */
